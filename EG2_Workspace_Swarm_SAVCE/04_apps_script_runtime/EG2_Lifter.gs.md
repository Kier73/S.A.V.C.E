/\*\*  
 \* EG2\_Lifter.gs — Phase 3: 5-Tier Fail-Closed VirtualLayerModelLifter & OnlineObserver  
 \* Strict GAS V8 compliant.  
 \*/

var EG2\_LIFTER\_TIERS \= {  
  TIER0: 'TIER0\_CAS\_RESULT\_PIN',  
  TIER1: 'TIER1\_FIBER\_QUOTIENT',  
  TIER2: 'TIER2\_HANKEL\_KOOPMAN',  
  TIER3: 'TIER3\_SUBSPACE\_TERNARY\_V8',  
  TIER4: 'TIER4\_HONEST\_REFUSAL\_QUEUE'  
};

function eg2Sha256String\_(str) {  
  var bytes \= \[\];  
  for (var i \= 0; i \< str.length; i++) {  
    var c \= str.charCodeAt(i);  
    if (c \< 128\) bytes.push(c);  
    else if (c \< 2048\) { bytes.push((c \>\> 6\) \| 192); bytes.push((c & 63\) \| 128); }  
    else { bytes.push((c \>\> 12\) \| 224); bytes.push(((c \>\> 6\) & 63\) \| 128); bytes.push((c & 63\) \| 128); }  
  }  
  return inferSha256BytesHex\_(new Uint8Array(bytes));  
}

function eg2CanonicalizeFiber\_(text, fiberSpec) {  
  var s \= String(text \|\| '');  
  s \= s.replace(/^(Re:\|Fwd:\|FW:)\\s\*/gi, '');  
  s \= s.replace(/\\b20\\d{2}-\\d{2}-\\d{2}\\b/g, '\<DATE\>');  
  s \= s.replace(/\\b\[0-9a-f\]{8}-\[0-9a-f\]{4}-\[0-9a-f\]{4}-\[0-9a-f\]{4}-\[0-9a-f\]{12}\\b/gi, '\<UUID\>');  
  s \= s.replace(/\\b\[A-Z\]{2,6}-\\d{3,6}\\b/g, '\<TICKET\>');  
  s \= s.replace(/\\s+/g, ' ').trim().toLowerCase();

  var cls \= 'FC\_GENERAL';  
  if (fiberSpec && fiberSpec.fiber\_classes) {  
    for (var i \= 0; i \< fiberSpec.fiber\_classes.length; i++) {  
      var fc \= fiberSpec.fiber\_classes\[i\];  
      for (var k \= 0; k \< fc.keywords.length; k++) {  
        if (s.indexOf(fc.keywords\[k\]) \!== \-1) {  
          cls \= fc.class\_id;  
          break;  
        }  
      }  
      if (cls \!== 'FC\_GENERAL') break;  
    }  
  }  
  return {  
    canonical\_text: s,  
    fiber\_class: cls,  
    fiber\_digest: eg2Sha256String\_(cls \+ '\|' \+ s)  
  };  
}

/\*\*  
 \* OnlineObserver: computes surprise residual against the 8-mode Koopman/Hankel subspace.  
 \* Low surprise (\<= 0.35) \-\> Tier 2 Koopman depth-skip (6/24 active layers).  
 \* High surprise (\> 0.55) \-\> Phase 4 MRL 128d \-\> 256d escalation.  
 \*/  
function eg2OnlineObserverSurprise\_(vec128, koopmanTable) {  
  var basis \= koopmanTable.koopman\_basis\_8x128; // 8 x 128  
  var eigs \= koopmanTable.koopman\_eigenvalues;  
  var normVec \= eg2L2Normalize\_(vec128);  
  var recon \= new Float64Array(128);  
  var r, d;  
  for (r \= 0; r \< basis.length; r++) {  
    var row \= basis\[r\];  
    var dot \= 0.0;  
    for (d \= 0; d \< 128; d++) dot \+= row\[d\] \* normVec\[d\];  
    var w \= dot \* eigs\[r\];  
    for (d \= 0; d \< 128; d++) recon\[d\] \+= w \* row\[d\];  
  }  
  var diffSq \= 0.0;  
  for (d \= 0; d \< 128; d++) {  
    var df \= normVec\[d\] \- recon\[d\];  
    diffSq \+= df \* df;  
  }  
  // Normalized residual in \[0, 1\]  
  return Math.min(1.0, Math.sqrt(diffSq) \* 0.55);  
}

/\*\*  
 \* Create a 5-Tier Fail-Closed VirtualLayerModelLifter bound to CAS cache \+ warm lift tables.  
 \*/  
function eg2CreateLifter(deps) {  
  var casStore \= deps.casStore;          // { get(key), put(key, val) } (CacheService or in-mem)  
  var fiberSpec \= deps.fiberSpec;  
  var koopmanTable \= deps.koopmanTable;  
  var loraBundle \= deps.loraBundle;  
  var shardLoader \= deps.shardLoader;  
  var allLayers24 \= \[\];  
  for (var l \= 0; l \< 24; l++) allLayers24.push(l);

  return {  
    inferDocument: function (docId, text, intentionId, extraOpts) {  
      var t0 \= Date.now();  
      var intent \= intentionId \|\| 'embed.mrl.v1';  
      var inputDigest \= eg2Sha256String\_(intent \+ '\|' \+ String(text \|\| ''));  
      var casKey \= 'CAS:' \+ inputDigest.slice(0, 32);

      // Fail-closed nonlinear / malformed guard (Tier 4\)  
      if (extraOpts && extraOpts.forceNonlinearRefusal) {  
        return {  
          doc\_id: docId,  
          input\_digest: inputDigest,  
          lift\_tier: EG2\_LIFTER\_TIERS.TIER4,  
          lifted: false,  
          refusal\_reason: 'LIFT\_REFUSED\_NONLINEAR\_SUBSPACE',  
          mrl\_dim: 0,  
          embedding\_hex: '',  
          surprise: 1.0,  
          elapsed\_ms: Date.now() \- t0  
        };  
      }

      // TIER 0: Exact CAS Pin  
      var cached \= casStore.get(casKey);  
      if (cached) {  
        var parsed0 \= typeof cached \=== 'string' ? JSON.parse(cached) : cached;  
        return {  
          doc\_id: docId,  
          input\_digest: inputDigest,  
          lift\_tier: EG2\_LIFTER\_TIERS.TIER0,  
          lifted: true,  
          mrl\_dim: parsed0.mrl\_dim,  
          embedding\_hex: parsed0.embedding\_hex,  
          surprise: parsed0.surprise,  
          elapsed\_ms: Date.now() \- t0  
        };  
      }

      // TIER 1: Fiber Quotient canonicalization  
      var fiber \= eg2CanonicalizeFiber\_(text, fiberSpec);  
      var fiberKey \= 'FQ:' \+ fiber.fiber\_digest.slice(0, 32);  
      var fCached \= casStore.get(fiberKey);  
      if (fCached) {  
        var parsed1 \= typeof fCached \=== 'string' ? JSON.parse(fCached) : fCached;  
        // Promote to Tier 0 CAS for O(1) future lookup  
        casStore.put(casKey, JSON.stringify(parsed1));  
        return {  
          doc\_id: docId,  
          input\_digest: inputDigest,  
          fiber\_class: fiber.fiber\_class,  
          lift\_tier: EG2\_LIFTER\_TIERS.TIER1,  
          lifted: true,  
          mrl\_dim: parsed1.mrl\_dim,  
          embedding\_hex: parsed1.embedding\_hex,  
          surprise: parsed1.surprise,  
          elapsed\_ms: Date.now() \- t0  
        };  
      }

      // Compute token embedding & OnlineObserver surprise residual  
      var toks \= eg2TokenizeText(text);  
      var initEmb \= eg2EmbedTokensPaged\_(toks, shardLoader);  
      var surprise \= eg2OnlineObserverSurprise\_(initEmb.embedding, koopmanTable);  
      if (extraOpts && typeof extraOpts.surpriseOverride \=== 'number') {  
        surprise \= extraOpts.surpriseOverride;  
      }

      // TIER 2: Hankel/Koopman Depth-Skip (6/24 active layers) when surprise \<= threshold  
      var useTier2 \= surprise \<= koopmanTable.surprise\_threshold\_l2;  
      var activeLayers \= useTier2 ? koopmanTable.active\_layers : allLayers24;  
      var mrlDim \= surprise \> koopmanTable.mrl\_escalation\_threshold\_surprise ? 256 : 128;

      var run \= eg2RunLayerMajorBatch(\[text\], {  
        shardLoader: shardLoader,  
        loraBundle: loraBundle,  
        activeLayers: activeLayers,  
        mrlDim: mrlDim,  
        budgetMs: (extraOpts && extraOpts.budgetMs) ? extraOpts.budgetMs : EG2\_WORKER\_CONFIG.GAS\_BUDGET\_MS  
      });

      if (run.status \!== 'OK') {  
        return {  
          doc\_id: docId,  
          input\_digest: inputDigest,  
          lift\_tier: EG2\_LIFTER\_TIERS.TIER4,  
          lifted: false,  
          refusal\_reason: 'GAS\_BUDGET\_CHECKPOINT\_PAUSED',  
          mrl\_dim: 0,  
          embedding\_hex: '',  
          surprise: surprise,  
          elapsed\_ms: Date.now() \- t0  
        };  
      }

      var out0 \= run.outputs\[0\];  
      var record \= {  
        mrl\_dim: out0.mrl\_dim,  
        embedding\_hex: out0.embedding\_hex,  
        surprise: Math.round(surprise \* 10000\) / 10000  
      };  
      casStore.put(casKey, JSON.stringify(record));  
      casStore.put(fiberKey, JSON.stringify(record));

      return {  
        doc\_id: docId,  
        input\_digest: inputDigest,  
        fiber\_class: fiber.fiber\_class,  
        lift\_tier: useTier2 ? EG2\_LIFTER\_TIERS.TIER2 : EG2\_LIFTER\_TIERS.TIER3,  
        lifted: useTier2,  
        mrl\_dim: out0.mrl\_dim,  
        embedding\_hex: out0.embedding\_hex,  
        layer\_receipts: out0.layer\_receipts,  
        surprise: record.surprise,  
        peak\_scratchpad\_bytes: run.peak\_scratchpad\_bytes,  
        elapsed\_ms: Date.now() \- t0  
      };  
    }  
  };  
}  
