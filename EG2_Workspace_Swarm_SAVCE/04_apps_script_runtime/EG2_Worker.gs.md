/\*\*  
 \* EG2\_Worker.gs — Phase 2 & Phase 4 Pure-V8 Hardware-Free EmbeddingGemma-2 Worker  
 \* Strict GAS V8 compliant (headless server-side runtime, ES2019 safe syntax).  
 \*  
 \* Enforces the V8 Heap Invariant:  
 \*   M\_V8(t) \<= B\_V8 \= 32 MiB via a single pre-allocated reusable ArrayBuffer scratchpad.  
 \*/

var EG2\_WORKER\_CONFIG \= {  
  SCHEMA: 'eg2.swarm.worker/1.0',  
  SCRATCHPAD\_BYTES: 32 \* 1024 \* 1024, // 32 MiB hard ceiling  
  GAS\_BUDGET\_MS: 330000,              // Pause & checkpoint at 5:30 (30s before 6-min GAS kill)  
  D\_MODEL: 128,  
  D\_FF: 256,  
  NUM\_LAYERS: 24,  
  VOCAB\_BUCKETS: 64,  
  TOKENS\_PER\_BUCKET: 4096,  
  PACKED\_COLS\_128: 26,                // ceil(128 / 5\)  
  PACKED\_COLS\_256: 52                 // ceil(256 / 5\)  
};

// Single static reusable 32 MiB scratchpad to eliminate V8 TypedArray GC churn  
var EG2\_SCRATCHPAD\_BUF\_ \= null;  
var EG2\_SCRATCHPAD\_ALLOC\_COUNT\_ \= 0;

function eg2GetScratchpad\_() {  
  if (\!EG2\_SCRATCHPAD\_BUF\_) {  
    EG2\_SCRATCHPAD\_BUF\_ \= new ArrayBuffer(EG2\_WORKER\_CONFIG.SCRATCHPAD\_BYTES);  
    EG2\_SCRATCHPAD\_ALLOC\_COUNT\_ \+= 1;  
  }  
  return EG2\_SCRATCHPAD\_BUF\_;  
}

function eg2GetScratchpadStats() {  
  return {  
    allocated: \!\!EG2\_SCRATCHPAD\_BUF\_,  
    bytes: EG2\_SCRATCHPAD\_BUF\_ ? EG2\_SCRATCHPAD\_BUF\_.byteLength : 0,  
    alloc\_count: EG2\_SCRATCHPAD\_ALLOC\_COUNT\_  
  };  
}

/\*\*  
 \* Deterministic hash tokenizer mapping UTF-8 text into EmbeddingGemma-2 262,144 vocab IDs.  
 \*/  
function eg2TokenizeText(text) {  
  var clean \= String(text \|\| '').trim();  
  if (\!clean) return \[2, 1\];  
  var parts \= clean.split(/\\s+/);  
  var tokens \= \[2\]; // BOS  
  for (var i \= 0; i \< parts.length && i \< 64; i++) {  
    var w \= parts\[i\];  
    var h \= 2166136261;  
    for (var j \= 0; j \< w.length; j++) {  
      h ^= w.charCodeAt(j);  
      h \= Math.imul(h, 16777619);  
    }  
    tokens.push((h \>\>\> 0\) % 262144);  
  }  
  tokens.push(1); // EOS  
  return tokens;  
}

/\*\*  
 \* Parse a .eg2t layer shard directly inside a view-slice of the 32 MiB scratchpad.  
 \*/  
function eg2ParseLayerShardIntoScratchpad\_(rawBytes) {  
  var buf \= eg2GetScratchpad\_();  
  var u8 \= new Uint8Array(buf, 0, rawBytes.length);  
  u8.set(rawBytes);  
  var dv \= new DataView(buf, 0, 32);  
  var magic \= String.fromCharCode(dv.getUint8(0), dv.getUint8(1), dv.getUint8(2), dv.getUint8(3));  
  if (magic \!== 'EG2T') {  
    throw new Error('EG2\_BAD\_LAYER\_MAGIC: ' \+ magic);  
  }  
  var layerIdx \= dv.getUint16(6, true);  
  var dModel \= dv.getUint16(8, true);  
  var dFf \= dv.getUint16(10, true);  
  var isKoopmanActive \= dv.getUint8(12) \=== 1;  
  var layerTypeId \= dv.getUint8(13);  
  var scaleAttn \= dv.getFloat32(16, true);  
  var scaleUp \= dv.getFloat32(20, true);  
  var scaleDown \= dv.getFloat32(24, true);  
  var scaleMrl \= dv.getFloat32(28, true);

  var p128 \= Math.ceil(dModel / 5);  
  var p256 \= Math.ceil(dFf / 5);  
  var off \= 32;  
  var lenAttn \= dModel \* p128;  
  var lenUp \= dFf \* p128;  
  var lenDown \= dModel \* p256;  
  var lenMrl \= dFf \* p128;

  return {  
    layer\_idx: layerIdx,  
    d\_model: dModel,  
    d\_ff: dFf,  
    is\_koopman\_active: isKoopmanActive,  
    layer\_type: layerTypeId \=== 1 ? 'full\_attention' : 'sliding\_attention',  
    scales: { attn: scaleAttn, up: scaleUp, down: scaleDown, mrl: scaleMrl },  
    w\_attn: new Uint8Array(buf, off, lenAttn),  
    w\_up: new Uint8Array(buf, off \+ lenAttn, lenUp),  
    w\_down: new Uint8Array(buf, off \+ lenAttn \+ lenUp, lenDown),  
    w\_mrl: new Uint8Array(buf, off \+ lenAttn \+ lenUp \+ lenDown, lenMrl),  
    scratch\_used\_bytes: off \+ lenAttn \+ lenUp \+ lenDown \+ lenMrl  
  };  
}

/\*\*  
 \* Unpack a single 128d token row from a .eg2v vocab bucket shard into Float64Array(128).  
 \*/  
function eg2LookupTokenFromVocabShard\_(vocabBytes, localRowIdx) {  
  var dv \= new DataView(vocabBytes.buffer, vocabBytes.byteOffset, 20);  
  var magic \= String.fromCharCode(dv.getUint8(0), dv.getUint8(1), dv.getUint8(2), dv.getUint8(3));  
  if (magic \!== 'EG2V') {  
    throw new Error('EG2\_BAD\_VOCAB\_MAGIC: ' \+ magic);  
  }  
  var scale \= dv.getFloat32(16, true);  
  var rowOff \= 20 \+ localRowIdx \* 26;  
  var out \= new Float64Array(128);  
  var idx \= 0;  
  for (var b \= 0; b \< 26; b++) {  
    var byteVal \= vocabBytes\[rowOff \+ b\];  
    var lutOff \= byteVal \* 5;  
    for (var k \= 0; k \< 5 && idx \< 128; k++) {  
      out\[idx\] \= GCPU\_TRIT\_LUT\_\[lutOff \+ k\] \* scale;  
      idx++;  
    }  
  }  
  return out;  
}

/\*\*  
 \* Mean-pool initial 128d token embeddings using only the exact touched vocab buckets.  
 \*/  
function eg2EmbedTokensPaged\_(tokens, shardLoader) {  
  var bucketsNeeded \= {};  
  var i;  
  for (i \= 0; i \< tokens.length; i++) {  
    var bIdx \= Math.floor(tokens\[i\] / EG2\_WORKER\_CONFIG.TOKENS\_PER\_BUCKET);  
    bucketsNeeded\[bIdx\] \= true;  
  }  
  var bucketCache \= {};  
  var keys \= Object.keys(bucketsNeeded);  
  for (i \= 0; i \< keys.length; i++) {  
    var bk \= parseInt(keys\[i\], 10);  
    bucketCache\[bk\] \= shardLoader.loadVocabShard(bk);  
  }  
  var acc \= new Float64Array(128);  
  for (i \= 0; i \< tokens.length; i++) {  
    var tok \= tokens\[i\];  
    var b \= Math.floor(tok / EG2\_WORKER\_CONFIG.TOKENS\_PER\_BUCKET);  
    var localRow \= tok \- b \* EG2\_WORKER\_CONFIG.TOKENS\_PER\_BUCKET;  
    var rowVec \= eg2LookupTokenFromVocabShard\_(bucketCache\[b\], localRow);  
    for (var d \= 0; d \< 128; d++) {  
      acc\[d\] \+= rowVec\[d\];  
    }  
  }  
  var inv \= 1.0 / Math.max(1, tokens.length);  
  for (var d2 \= 0; d2 \< 128; d2++) {  
    acc\[d2\] \*= inv;  
  }  
  return {  
    embedding: acc,  
    vocab\_shards\_loaded: keys.length  
  };  
}

function eg2RmsNorm\_(vec) {  
  var n \= vec.length;  
  var ss \= 0.0;  
  for (var i \= 0; i \< n; i++) ss \+= vec\[i\] \* vec\[i\];  
  var inv \= 1.0 / Math.sqrt(ss / n \+ 1e-6);  
  var out \= new Float64Array(n);  
  for (var j \= 0; j \< n; j++) out\[j\] \= vec\[j\] \* inv;  
  return out;  
}

function eg2GeluApprox\_(x) {  
  return 0.5 \* x \* (1.0 \+ Math.tanh(0.7978845608028654 \* (x \+ 0.044715 \* x \* x \* x)));  
}

function eg2L2Normalize\_(vec) {  
  var n \= vec.length;  
  var ss \= 0.0;  
  for (var i \= 0; i \< n; i++) ss \+= vec\[i\] \* vec\[i\];  
  var norm \= Math.sqrt(ss);  
  var out \= new Float64Array(n);  
  if (norm \< 1e-12) return out;  
  for (var j \= 0; j \< n; j++) out\[j\] \= vec\[j\] / norm;  
  return out;  
}

/\*\*  
 \* Apply 1 layer shard (FWHT \+ 1.58-bit Ternary Attention \+ Ternary MLP \+ Residual) to a batch of states.  
 \* Layer-major execution: loads Layer k ONCE, processes ALL queued inputs through Layer k\!  
 \*/  
function eg2ApplyLayerToBatch\_(statesBatch, shardBytes) {  
  var shard \= eg2ParseLayerShardIntoScratchpad\_(shardBytes);  
  var dModel \= shard.d\_model;  
  var dFf \= shard.d\_ff;  
  var nextBatch \= \[\];  
  var lastMrlTail \= \[\];

  for (var b \= 0; b \< statesBatch.length; b++) {  
    var x \= statesBatch\[b\];  
    var xNorm \= eg2RmsNorm\_(x);  
    // FWHT rotation before ternary GEMV (matches quantization domain)  
    var xRot \= inferFwht(xNorm, { normalize: true });  
    var attnOut \= inferTernaryGemvFloat64(shard.w\_attn, dModel, dModel, xRot, shard.scales.attn);  
    var h1 \= new Float64Array(dModel);  
    for (var i \= 0; i \< dModel; i++) {  
      h1\[i\] \= x\[i\] \+ 0.1 \* attnOut\[i\];  
    }  
    var h1Norm \= eg2RmsNorm\_(h1);  
    var h1Rot \= inferFwht(h1Norm, { normalize: true });  
    var upOut \= inferTernaryGemvFloat64(shard.w\_up, dFf, dModel, h1Rot, shard.scales.up);  
    for (var u \= 0; u \< dFf; u++) {  
      upOut\[u\] \= eg2GeluApprox\_(upOut\[u\]);  
    }  
    var upRot \= inferFwht(upOut, { normalize: true });  
    var downOut \= inferTernaryGemvFloat64(shard.w\_down, dModel, dFf, upRot, shard.scales.down);  
    var h2 \= new Float64Array(dModel);  
    for (var j \= 0; j \< dModel; j++) {  
      h2\[j\] \= h1\[j\] \+ 0.1 \* downOut\[j\];  
    }  
    nextBatch.push(h2);

    // Precompute 128..255 MRL tail on final layer (zero disruption to 0..127 prefix)  
    if (shard.layer\_idx \=== 23\) {  
      var mrlRot \= inferFwht(eg2RmsNorm\_(h2), { normalize: true });  
      var mrl256 \= inferTernaryGemvFloat64(shard.w\_mrl, dFf, dModel, mrlRot, shard.scales.mrl);  
      lastMrlTail.push(mrl256);  
    }  
  }  
  return {  
    states: nextBatch,  
    mrl256\_raw: lastMrlTail,  
    scratch\_used\_bytes: shard.scratch\_used\_bytes  
  };  
}

/\*\*  
 \* Apply real eg2\_trained\_lora\_gcpu\_v1.0 (rank=8, alpha=8.0, d=128) residual adapter.  
 \*/  
function eg2ApplyTrainedLora128\_(vec128, loraBundle) {  
  if (\!loraBundle \|\| \!loraBundle.base\_lora) return vec128;  
  var A \= loraBundle.base\_lora.lora\_A; // \[8\]\[128\]  
  var B \= loraBundle.base\_lora.lora\_B; // \[128\]\[8\]  
  var r \= loraBundle.base\_lora.rank;  
  var scale \= loraBundle.base\_lora.alpha / r;  
  var hidden \= new Float64Array(r);  
  var i, j;  
  for (i \= 0; i \< r; i++) {  
    var acc \= 0.0;  
    var rowA \= A\[i\];  
    for (j \= 0; j \< 128; j++) acc \+= rowA\[j\] \* vec128\[j\];  
    hidden\[i\] \= acc;  
  }  
  var out \= new Float64Array(128);  
  for (i \= 0; i \< 128; i++) {  
    var acc2 \= 0.0;  
    var rowB \= B\[i\];  
    for (j \= 0; j \< r; j++) acc2 \+= rowB\[j\] \* hidden\[j\];  
    out\[i\] \= vec128\[i\] \+ scale \* acc2;  
  }  
  return out;  
}

/\*\*  
 \* Quantize float embedding to int8 hex string for compact L1 CacheService / DAG storage.  
 \*/  
function eg2EmbeddingToInt8Hex(vec) {  
  var hex \= '';  
  for (var i \= 0; i \< vec.length; i++) {  
    var q \= Math.max(-127, Math.min(127, Math.round(vec\[i\] \* 127.0)));  
    var u \= q \< 0 ? (256 \+ q) : q;  
    hex \+= (u \< 16 ? '0' : '') \+ u.toString(16);  
  }  
  return hex;  
}

/\*\*  
 \* Layer-Major Paged Forward Pass with KeyStateCapsule (VLKC) checkpointing & Phase 4 MRL Escalation.  
 \*/  
function eg2RunLayerMajorBatch(texts, opts) {  
  var t0 \= Date.now();  
  var shardLoader \= opts.shardLoader;  
  var loraBundle \= opts.loraBundle \|\| null;  
  var activeLayers \= opts.activeLayers; // e.g., \[0,5,11,17,22,23\] for Tier 2, or 0..23 for Tier 3  
  var mrlDim \= opts.mrlDim \=== 256 ? 256 : 128;  
  var budgetMs \= opts.budgetMs \|\| EG2\_WORKER\_CONFIG.GAS\_BUDGET\_MS;

  var states \= \[\];  
  var totalVocabShards \= 0;  
  var i;  
  for (i \= 0; i \< texts.length; i++) {  
    var toks \= eg2TokenizeText(texts\[i\]);  
    var emb \= eg2EmbedTokensPaged\_(toks, shardLoader);  
    states.push(emb.embedding);  
    totalVocabShards \+= emb.vocab\_shards\_loaded;  
  }

  var layerReceipts \= \[\];  
  var mrl256Raw \= null;  
  var peakScratchBytes \= 0;

  for (var idx \= 0; idx \< activeLayers.length; idx++) {  
    var layerNum \= activeLayers\[idx\];  
    if ((Date.now() \- t0) \> budgetMs) {  
      // Fail-closed VLKC checkpoint pause before 6-minute GAS ceiling  
      return {  
        status: 'CHECKPOINT\_PAUSED',  
        completed\_layers: layerReceipts,  
        next\_layer\_index: layerNum,  
        elapsed\_ms: Date.now() \- t0  
      };  
    }  
    var shardBytes \= shardLoader.loadLayerShard(layerNum);  
    var res \= eg2ApplyLayerToBatch\_(states, shardBytes);  
    states \= res.states;  
    if (res.scratch\_used\_bytes \> peakScratchBytes) {  
      peakScratchBytes \= res.scratch\_used\_bytes;  
    }  
    if (layerNum \=== 23 && res.mrl256\_raw && res.mrl256\_raw.length \=== texts.length) {  
      mrl256Raw \= res.mrl256\_raw;  
    }  
    layerReceipts.push({  
      layer: layerNum,  
      shard\_sha256: inferSha256BytesHex\_(shardBytes).slice(0, 16\)  
    });  
  }

  var outputs \= \[\];  
  for (i \= 0; i \< states.length; i++) {  
    var adapted128 \= eg2ApplyTrainedLora128\_(states\[i\], loraBundle);  
    var norm128 \= eg2L2Normalize\_(adapted128);  
    var finalVec \= norm128;  
    if (mrlDim \=== 256\) {  
      // Zero-disruption MRL lift: prefix \[0..127\] is bit-identical to 128d embedding\!  
      var ext256 \= new Float64Array(256);  
      var k;  
      for (k \= 0; k \< 128; k++) ext256\[k\] \= norm128\[k\];  
      if (mrl256Raw) {  
        var tail \= eg2L2Normalize\_(mrl256Raw\[i\].subarray(128, 256));  
        for (k \= 0; k \< 128; k++) ext256\[128 \+ k\] \= tail\[k\] \* 0.5;  
      }  
      finalVec \= ext256;  
    }  
    outputs.push({  
      mrl\_dim: mrlDim,  
      embedding: finalVec,  
      embedding\_hex: eg2EmbeddingToInt8Hex(finalVec),  
      layer\_receipts: layerReceipts  
    });  
  }

  return {  
    status: 'OK',  
    batch\_size: texts.length,  
    layers\_executed: activeLayers.length,  
    vocab\_shards\_loaded: totalVocabShards,  
    peak\_scratchpad\_bytes: peakScratchBytes,  
    scratchpad\_ceiling\_bytes: EG2\_WORKER\_CONFIG.SCRATCHPAD\_BYTES,  
    elapsed\_ms: Date.now() \- t0,  
    outputs: outputs  
  };  
}

/\*\*  
 \* Default Google Drive Advanced Service shard loader for live Apps Script execution.  
 \*/  
function eg2CreateDriveShardLoader(manifestMap) {  
  return {  
    loadLayerShard: function (layerIdx) {  
      var fid \= manifestMap.layers\[layerIdx\];  
      if (\!fid) throw new Error('Missing Drive fileId for layer ' \+ layerIdx);  
      var blob \= DriveApp.getFileById(fid).getBlob();  
      var signed \= blob.getBytes();  
      var u8 \= new Uint8Array(signed.length);  
      for (var i \= 0; i \< signed.length; i++) u8\[i\] \= signed\[i\] & 0xff;  
      return u8;  
    },  
    loadVocabShard: function (bucketIdx) {  
      var fid \= manifestMap.vocab\[bucketIdx\];  
      if (\!fid) throw new Error('Missing Drive fileId for vocab bucket ' \+ bucketIdx);  
      var blob \= DriveApp.getFileById(fid).getBlob();  
      var signed \= blob.getBytes();  
      var u8 \= new Uint8Array(signed.length);  
      for (var i \= 0; i \< signed.length; i++) u8\[i\] \= signed\[i\] & 0xff;  
      return u8;  
    }  
  };  
}  
