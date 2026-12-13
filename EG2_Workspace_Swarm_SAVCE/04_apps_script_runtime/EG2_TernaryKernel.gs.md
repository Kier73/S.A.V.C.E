/\*\*  
 \* G-CPU Zero-UI Apps Script V8 1.58-bit Ternary \+ Hadamard \+ LoRA Inference Kernel (v1.0)  
 \* File: /G-CPU/04\_runtime/gcpu\_ternary\_v8\_inference\_v1.0.js  
 \*  
 \* Invention 8: GPU-free inference primitives engineered strictly for Google Apps Script V8  
 \* and Node.js with zero human-UI dependencies.  
 \*  
 \* Capabilities:  
 \*   1\. Pure-JS Uint8Array / Int32Array 1.58-bit ternary codec (base-3, 5 trits/byte,  
 \*      1.60 bits/weight) and zero-multiply Add/Sub GEMV (Int32 fixed-point & Float64).  
 \*   2\. Pure-JS Fast Walsh-Hadamard Transform (FWHT) for outlier-resilient quantization  
 \*      (in-place radix-2 butterfly, orthonormal involutory scaling, block-diagonal mode).  
 \*   3\. Pure-JS BF16 .safetensors LoRA loader \+ fused residual adapter:  
 \*        y \= x \+ (alpha / r) \* B(A(x))  
 \*      tested directly on EmbeddingGemma-2 LoRA binaries (eg2\_trained\_lora\_gcpu\_v1.0.safetensors).  
 \*   4\. Clean registration on the G-CPU kernel port/dispatch namespace:  
 \*        infer.ternary\_gemv, infer.fwht, infer.load\_lora\_bf16, infer.apply\_lora, infer.self\_test  
 \*      Stage-0 new Function(...) concatenation compatible with gcpu\_zero\_ui\_port\_kernel\_v1.2.js  
 \*      in BOTH load orders (\[kernel, infer\] and \[infer, kernel\]).  
 \*  
 \* Strict Apps Script V8 parser & runtime discipline:  
 \*   \- ZERO browser/UI APIs, ZERO BigInt suffix literals, ZERO optional chaining,  
 \*     ZERO nullish coalescing.  
 \*/

var GCPU\_TERNARY\_INFER\_CONFIG \= {  
  VERSION: 'gcpu\_ternary\_v8\_inference\_v1.0',  
  SCHEMA\_INFER\_RESULT: 'gcpu.ternary-v8-infer/1.0',  
  SCHEMA\_LORA\_LOADED: 'gcpu.lora-bf16-loaded/1.0',  
  SCHEMA\_SELFTEST: 'gcpu.ternary-v8-selftest/1.0',  
  TRITS\_PER\_BYTE: 5,  
  BASE3\_STATES: 243,  
  BITS\_PER\_WEIGHT\_THEORETICAL: 1.584962500721156,  
  BITS\_PER\_WEIGHT\_PACKED: 1.6,  
  DEFAULT\_LORA\_ALPHA: 8.0,  
  DEFAULT\_LORA\_RANK: 8,  
  V8\_SAFE\_WORKING\_SET\_BYTES: 50 \* 1024 \* 1024,  
  V8\_EXECUTION\_BUDGET\_MS: 360000  
};

// Ensure Stage-0 export bag exists regardless of module load order  
var \_\_GCPU\_KERNEL\_EXPORTS\_\_ \= (typeof \_\_GCPU\_KERNEL\_EXPORTS\_\_ \!== 'undefined' && \_\_GCPU\_KERNEL\_EXPORTS\_\_)  
  ? \_\_GCPU\_KERNEL\_EXPORTS\_\_  
  : {};

// \=============================================================================  
// 1\. Precomputed 243-state Base-3 LUT (5 trits/byte: digit d \= trit \+ 1 in {0,1,2})  
// \=============================================================================

var GCPU\_TRIT\_LUT\_ \= (function () {  
  var lut \= new Int8Array(243 \* 5);  
  var b, rem, off;  
  for (b \= 0; b \< 243; b++) {  
    rem \= b;  
    off \= b \* 5;  
    lut\[off\]     \= (rem % 3\) \- 1; rem \= (rem / 3\) \| 0;  
    lut\[off \+ 1\] \= (rem % 3\) \- 1; rem \= (rem / 3\) \| 0;  
    lut\[off \+ 2\] \= (rem % 3\) \- 1; rem \= (rem / 3\) \| 0;  
    lut\[off \+ 3\] \= (rem % 3\) \- 1; rem \= (rem / 3\) \| 0;  
    lut\[off \+ 4\] \= (rem % 3\) \- 1;  
  }  
  return lut;  
})();

// Shared IEEE-754 bit-reinterpretation scratch buffers (no per-element allocations)  
var GCPU\_BF16\_BUF\_ \= new ArrayBuffer(4);  
var GCPU\_BF16\_U32\_ \= new Uint32Array(GCPU\_BF16\_BUF\_);  
var GCPU\_BF16\_F32\_ \= new Float32Array(GCPU\_BF16\_BUF\_);

// In-memory registry of loaded BF16 LoRA adapters  
var GCPU\_LORA\_REGISTRY\_ \= {};

// \=============================================================================  
// 2\. Pure-JS Utilities: Base64, UTF-8, SHA-256, BF16 Decode  
// \=============================================================================

var GCPU\_B64\_CHARS\_ \= 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/';  
var GCPU\_B64\_REV\_ \= (function () {  
  var rev \= new Int16Array(128);  
  var i;  
  for (i \= 0; i \< 128; i++) rev\[i\] \= \-1;  
  for (i \= 0; i \< 64; i++) rev\[GCPU\_B64\_CHARS\_.charCodeAt(i)\] \= i;  
  return rev;  
})();

function inferBase64ToBytes\_(b64) {  
  var clean \= String(b64).replace(/\[\\r\\n\\s\]+/g, '');  
  var len \= clean.length;  
  if (len \=== 0\) return new Uint8Array(0);  
  if ((len & 3\) \!== 0\) {  
    throw new Error('InferKernel: invalid base64 length ' \+ len);  
  }  
  var pad \= 0;  
  if (clean.charCodeAt(len \- 1\) \=== 61\) pad++;  
  if (len \>= 2 && clean.charCodeAt(len \- 2\) \=== 61\) pad++;  
  var outLen \= ((len \>\> 2\) \* 3\) \- pad;  
  var out \= new Uint8Array(outLen);  
  var p \= 0;  
  var i, c0, c1, c2, c3, v0, v1, v2, v3;  
  for (i \= 0; i \< len; i \+= 4\) {  
    c0 \= clean.charCodeAt(i);  
    c1 \= clean.charCodeAt(i \+ 1);  
    c2 \= clean.charCodeAt(i \+ 2);  
    c3 \= clean.charCodeAt(i \+ 3);  
    v0 \= c0 \< 128 ? GCPU\_B64\_REV\_\[c0\] : \-1;  
    v1 \= c1 \< 128 ? GCPU\_B64\_REV\_\[c1\] : \-1;  
    v2 \= c2 \=== 61 ? 0 : (c2 \< 128 ? GCPU\_B64\_REV\_\[c2\] : \-1);  
    v3 \= c3 \=== 61 ? 0 : (c3 \< 128 ? GCPU\_B64\_REV\_\[c3\] : \-1);  
    if (v0 \< 0 \|\| v1 \< 0 \|\| v2 \< 0 \|\| v3 \< 0\) {  
      throw new Error('InferKernel: invalid base64 character at index ' \+ i);  
    }  
    var triple \= (v0 \<\< 18\) \| (v1 \<\< 12\) \| (v2 \<\< 6\) \| v3;  
    if (p \< outLen) out\[p++\] \= (triple \>\>\> 16\) & 255;  
    if (p \< outLen) out\[p++\] \= (triple \>\>\> 8\) & 255;  
    if (p \< outLen) out\[p++\] \= triple & 255;  
  }  
  return out;  
}

function inferBytesToBase64\_(bytes) {  
  var u8 \= inferCoerceUint8Array\_(bytes);  
  var len \= u8.length;  
  var parts \= \[\];  
  var i, b0, b1, b2;  
  for (i \= 0; i \< len; i \+= 3\) {  
    b0 \= u8\[i\];  
    b1 \= (i \+ 1 \< len) ? u8\[i \+ 1\] : 0;  
    b2 \= (i \+ 2 \< len) ? u8\[i \+ 2\] : 0;  
    parts.push(  
      GCPU\_B64\_CHARS\_.charAt(b0 \>\>\> 2\) \+  
      GCPU\_B64\_CHARS\_.charAt(((b0 & 3\) \<\< 4\) \| (b1 \>\>\> 4)) \+  
      ((i \+ 1 \< len) ? GCPU\_B64\_CHARS\_.charAt(((b1 & 15\) \<\< 2\) \| (b2 \>\>\> 6)) : '=') \+  
      ((i \+ 2 \< len) ? GCPU\_B64\_CHARS\_.charAt(b2 & 63\) : '=')  
    );  
  }  
  return parts.join('');  
}

function inferCoerceUint8Array\_(input) {  
  if (input instanceof Uint8Array) return input;  
  if (typeof ArrayBuffer \!== 'undefined' && input instanceof ArrayBuffer) {  
    return new Uint8Array(input);  
  }  
  if (typeof ArrayBuffer \!== 'undefined' && ArrayBuffer.isView && ArrayBuffer.isView(input)) {  
    return new Uint8Array(input.buffer, input.byteOffset, input.byteLength);  
  }  
  if (typeof input \=== 'string') {  
    return inferBase64ToBytes\_(input);  
  }  
  if (Array.isArray(input)) {  
    var out \= new Uint8Array(input.length);  
    for (var i \= 0; i \< input.length; i++) {  
      out\[i\] \= input\[i\] & 255;  
    }  
    return out;  
  }  
  throw new Error('InferKernel: expected Uint8Array, ArrayBuffer, byte array, or base64 string');  
}

function inferDecodeUtf8\_(u8, start, end) {  
  if (typeof TextDecoder \!== 'undefined') {  
    try {  
      return new TextDecoder('utf-8').decode(u8.subarray(start, end));  
    } catch (e) {  
      // Fallback to pure-JS decoder  
    }  
  }  
  var chars \= \[\];  
  var i \= start;  
  var b0, b1, b2, b3, cp;  
  while (i \< end) {  
    b0 \= u8\[i++\];  
    if (b0 \< 128\) {  
      chars.push(String.fromCharCode(b0));  
    } else if ((b0 & 224\) \=== 192\) {  
      b1 \= u8\[i++\];  
      cp \= ((b0 & 31\) \<\< 6\) \| (b1 & 63);  
      chars.push(String.fromCharCode(cp));  
    } else if ((b0 & 240\) \=== 224\) {  
      b1 \= u8\[i++\];  
      b2 \= u8\[i++\];  
      cp \= ((b0 & 15\) \<\< 12\) \| ((b1 & 63\) \<\< 6\) \| (b2 & 63);  
      chars.push(String.fromCharCode(cp));  
    } else {  
      b1 \= u8\[i++\];  
      b2 \= u8\[i++\];  
      b3 \= u8\[i++\];  
      cp \= (((b0 & 7\) \<\< 18\) \| ((b1 & 63\) \<\< 12\) \| ((b2 & 63\) \<\< 6\) \| (b3 & 63)) \- 0x10000;  
      chars.push(String.fromCharCode(0xD800 \+ (cp \>\> 10), 0xDC00 \+ (cp & 0x3FF)));  
    }  
  }  
  return chars.join('');  
}

function inferSha256BytesHex\_(u8) {  
  var K \= \[  
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,  
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,  
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,  
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,  
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,  
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,  
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,  
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2  
  \];  
  var H0 \= 0x6a09e667, H1 \= 0xbb67ae85, H2 \= 0x3c6ef372, H3 \= 0xa54ff53a;  
  var H4 \= 0x510e527f, H5 \= 0x9b05688c, H6 \= 0x1f83d9ab, H7 \= 0x5be0cd19;

  var len \= u8.length;  
  var bitLenHi \= Math.floor((len \* 8\) / 4294967296);  
  var bitLenLo \= (len \* 8\) \>\>\> 0;  
  var padLen \= ((len \+ 9 \+ 63\) & \~63);  
  var msg \= new Uint8Array(padLen);  
  msg.set(u8, 0);  
  msg\[len\] \= 0x80;  
  msg\[padLen \- 8\] \= (bitLenHi \>\>\> 24\) & 255;  
  msg\[padLen \- 7\] \= (bitLenHi \>\>\> 16\) & 255;  
  msg\[padLen \- 6\] \= (bitLenHi \>\>\> 8\) & 255;  
  msg\[padLen \- 5\] \= bitLenHi & 255;  
  msg\[padLen \- 4\] \= (bitLenLo \>\>\> 24\) & 255;  
  msg\[padLen \- 3\] \= (bitLenLo \>\>\> 16\) & 255;  
  msg\[padLen \- 2\] \= (bitLenLo \>\>\> 8\) & 255;  
  msg\[padLen \- 1\] \= bitLenLo & 255;

  var W \= new Int32Array(64);  
  var off, i, a, b, c, d, e, f, g, h, s0, s1, S0, S1, ch, maj, temp1, temp2;  
  for (off \= 0; off \< padLen; off \+= 64\) {  
    for (i \= 0; i \< 16; i++) {  
      W\[i\] \= (msg\[off \+ i \* 4\] \<\< 24\) \|  
             (msg\[off \+ i \* 4 \+ 1\] \<\< 16\) \|  
             (msg\[off \+ i \* 4 \+ 2\] \<\< 8\) \|  
             (msg\[off \+ i \* 4 \+ 3\]);  
    }  
    for (i \= 16; i \< 64; i++) {  
      s0 \= ((W\[i \- 15\] \>\>\> 7\) \| (W\[i \- 15\] \<\< 25)) ^  
           ((W\[i \- 15\] \>\>\> 18\) \| (W\[i \- 15\] \<\< 14)) ^  
           (W\[i \- 15\] \>\>\> 3);  
      s1 \= ((W\[i \- 2\] \>\>\> 17\) \| (W\[i \- 2\] \<\< 15)) ^  
           ((W\[i \- 2\] \>\>\> 19\) \| (W\[i \- 2\] \<\< 13)) ^  
           (W\[i \- 2\] \>\>\> 10);  
      W\[i\] \= (W\[i \- 16\] \+ s0 \+ W\[i \- 7\] \+ s1) \| 0;  
    }  
    a \= H0; b \= H1; c \= H2; d \= H3;  
    e \= H4; f \= H5; g \= H6; h \= H7;  
    for (i \= 0; i \< 64; i++) {  
      S1 \= ((e \>\>\> 6\) \| (e \<\< 26)) ^ ((e \>\>\> 11\) \| (e \<\< 21)) ^ ((e \>\>\> 25\) \| (e \<\< 7));  
      ch \= (e & f) ^ ((\~e) & g);  
      temp1 \= (h \+ S1 \+ ch \+ K\[i\] \+ W\[i\]) \| 0;  
      S0 \= ((a \>\>\> 2\) \| (a \<\< 30)) ^ ((a \>\>\> 13\) \| (a \<\< 19)) ^ ((a \>\>\> 22\) \| (a \<\< 10));  
      maj \= (a & b) ^ (a & c) ^ (b & c);  
      temp2 \= (S0 \+ maj) \| 0;  
      h \= g; g \= f; f \= e; e \= (d \+ temp1) \| 0;  
      d \= c; c \= b; b \= a; a \= (temp1 \+ temp2) \| 0;  
    }  
    H0 \= (H0 \+ a) \| 0; H1 \= (H1 \+ b) \| 0; H2 \= (H2 \+ c) \| 0; H3 \= (H3 \+ d) \| 0;  
    H4 \= (H4 \+ e) \| 0; H5 \= (H5 \+ f) \| 0; H6 \= (H6 \+ g) \| 0; H7 \= (H7 \+ h) \| 0;  
  }  
  var hs \= \[H0, H1, H2, H3, H4, H5, H6, H7\];  
  var hex \= '';  
  for (i \= 0; i \< 8; i++) {  
    hex \+= ('00000000' \+ (hs\[i\] \>\>\> 0).toString(16)).slice(-8);  
  }  
  return hex;  
}

function inferDecodeBf16Bytes(bytes, byteOffset, count) {  
  var u8 \= inferCoerceUint8Array\_(bytes);  
  var start \= (typeof byteOffset \=== 'number' && byteOffset \>= 0\) ? byteOffset : 0;  
  var n \= (typeof count \=== 'number' && count \>= 0\) ? count : ((u8.length \- start) \>\> 1);  
  if (start \+ n \* 2 \> u8.length) {  
    throw new Error('InferKernel: BF16 slice out of bounds');  
  }  
  var out \= new Float32Array(n);  
  var i, lo, hi, u16;  
  for (i \= 0; i \< n; i++) {  
    lo \= u8\[start \+ (i \<\< 1)\];  
    hi \= u8\[start \+ (i \<\< 1\) \+ 1\];  
    u16 \= lo \| (hi \<\< 8);  
    GCPU\_BF16\_U32\_\[0\] \= (u16 \<\< 16\) \>\>\> 0;  
    out\[i\] \= GCPU\_BF16\_F32\_\[0\];  
  }  
  return out;  
}

function inferEncodeFloat32ToBf16Bytes(values) {  
  var n \= values.length;  
  var out \= new Uint8Array(n \* 2);  
  var i, bits, roundingBias, bf16;  
  for (i \= 0; i \< n; i++) {  
    GCPU\_BF16\_F32\_\[0\] \= values\[i\];  
    bits \= GCPU\_BF16\_U32\_\[0\];  
    // Round-to-nearest-even to BF16  
    if ((bits & 0x7FFFFFFF) \> 0x7F800000) {  
      bf16 \= ((bits \>\>\> 16\) \| 0x0040) & 0xFFFF;  
    } else {  
      roundingBias \= 0x7FFF \+ ((bits \>\>\> 16\) & 1);  
      bf16 \= ((bits \+ roundingBias) \>\>\> 16\) & 0xFFFF;  
    }  
    out\[i \<\< 1\] \= bf16 & 255;  
    out\[(i \<\< 1\) \+ 1\] \= (bf16 \>\>\> 8\) & 255;  
  }  
  return out;  
}

// \=============================================================================  
// 3\. 1.58-bit Ternary Codec (5 trits/byte) & Zero-Multiply Add/Sub GEMV  
// \=============================================================================

function inferPackTernaryRow\_(trits, srcOffset, cols, dst, dstOffset) {  
  var j \= 0;  
  var bIdx \= dstOffset;  
  var d0, d1, d2, d3, d4;  
  while (j \+ 4 \< cols) {  
    d0 \= trits\[srcOffset \+ j\] \+ 1;  
    d1 \= trits\[srcOffset \+ j \+ 1\] \+ 1;  
    d2 \= trits\[srcOffset \+ j \+ 2\] \+ 1;  
    d3 \= trits\[srcOffset \+ j \+ 3\] \+ 1;  
    d4 \= trits\[srcOffset \+ j \+ 4\] \+ 1;  
    dst\[bIdx++\] \= d0 \+ 3 \* d1 \+ 9 \* d2 \+ 27 \* d3 \+ 81 \* d4;  
    j \+= 5;  
  }  
  if (j \< cols) {  
    var acc \= 0;  
    var pow3 \= 1;  
    while (j \< cols) {  
      acc \+= (trits\[srcOffset \+ j\] \+ 1\) \* pow3;  
      pow3 \*= 3;  
      j++;  
    }  
    // Remaining unused trits in partial tail byte default to trit=0 (digit=1)  
    while (pow3 \< 243\) {  
      acc \+= pow3;  
      pow3 \*= 3;  
    }  
    dst\[bIdx++\] \= acc;  
  }  
  return bIdx;  
}

function inferPackTernary(trits, rows, cols) {  
  var r \= (typeof rows \=== 'number' && rows \> 0\) ? rows : 1;  
  var c \= (typeof cols \=== 'number' && cols \> 0\) ? cols : trits.length;  
  if (trits.length \< r \* c) {  
    throw new Error('InferKernel: packTernary input length ' \+ trits.length \+ ' \< ' \+ (r \* c));  
  }  
  var rowBytes \= Math.ceil(c / 5);  
  var packed \= new Uint8Array(r \* rowBytes);  
  var i, j, t;  
  // Validate trits in {-1, 0, 1}  
  for (i \= 0; i \< r \* c; i++) {  
    t \= trits\[i\];  
    if (t \!== \-1 && t \!== 0 && t \!== 1\) {  
      throw new Error('InferKernel: invalid trit value ' \+ t \+ ' at index ' \+ i);  
    }  
  }  
  for (i \= 0; i \< r; i++) {  
    inferPackTernaryRow\_(trits, i \* c, c, packed, i \* rowBytes);  
  }  
  return {  
    packed: packed,  
    rows: r,  
    cols: c,  
    row\_bytes: rowBytes,  
    packed\_bytes: packed.length  
  };  
}

function inferUnpackTernary(packedInput, rows, cols) {  
  var packed \= inferCoerceUint8Array\_(packedInput);  
  var r \= (typeof rows \=== 'number' && rows \> 0\) ? rows : 1;  
  var c \= (typeof cols \=== 'number' && cols \> 0\) ? cols : (packed.length \* 5);  
  var rowBytes \= Math.ceil(c / 5);  
  if (packed.length \< r \* rowBytes) {  
    throw new Error('InferKernel: packed buffer too small: ' \+ packed.length \+ ' \< ' \+ (r \* rowBytes));  
  }  
  var out \= new Int8Array(r \* c);  
  var lut \= GCPU\_TRIT\_LUT\_;  
  var i, j, bIdx, byteVal, lutOff, rowOff, rem, k;  
  for (i \= 0; i \< r; i++) {  
    rowOff \= i \* c;  
    bIdx \= i \* rowBytes;  
    j \= 0;  
    while (j \+ 4 \< c) {  
      byteVal \= packed\[bIdx++\];  
      if (byteVal \>= 243\) {  
        throw new Error('InferKernel: invalid packed ternary byte ' \+ byteVal);  
      }  
      lutOff \= byteVal \* 5;  
      out\[rowOff \+ j\]     \= lut\[lutOff\];  
      out\[rowOff \+ j \+ 1\] \= lut\[lutOff \+ 1\];  
      out\[rowOff \+ j \+ 2\] \= lut\[lutOff \+ 2\];  
      out\[rowOff \+ j \+ 3\] \= lut\[lutOff \+ 3\];  
      out\[rowOff \+ j \+ 4\] \= lut\[lutOff \+ 4\];  
      j \+= 5;  
    }  
    if (j \< c) {  
      byteVal \= packed\[bIdx++\];  
      if (byteVal \>= 243\) {  
        throw new Error('InferKernel: invalid packed ternary byte ' \+ byteVal);  
      }  
      lutOff \= byteVal \* 5;  
      rem \= c \- j;  
      for (k \= 0; k \< rem; k++) {  
        out\[rowOff \+ j \+ k\] \= lut\[lutOff \+ k\];  
      }  
    }  
  }  
  return out;  
}

function inferQuantizeAbsmeanTernary(weights, rows, cols) {  
  var r \= (typeof rows \=== 'number' && rows \> 0\) ? rows : 1;  
  var c \= (typeof cols \=== 'number' && cols \> 0\) ? cols : weights.length;  
  var n \= r \* c;  
  if (weights.length \< n) {  
    throw new Error('InferKernel: quantize input too small');  
  }  
  var absSum \= 0.0;  
  var i;  
  for (i \= 0; i \< n; i++) {  
    absSum \+= Math.abs(weights\[i\]);  
  }  
  var gamma \= n \> 0 ? (absSum / n) : 0.0;  
  var trits \= new Int8Array(n);  
  var nnz \= 0;  
  if (gamma \> 1e-12) {  
    var invGamma \= 1.0 / gamma;  
    var scaled, q;  
    for (i \= 0; i \< n; i++) {  
      scaled \= weights\[i\] \* invGamma;  
      q \= Math.round(scaled);  
      if (q \> 1\) q \= 1;  
      else if (q \< \-1) q \= \-1;  
      trits\[i\] \= q;  
      if (q \!== 0\) nnz++;  
    }  
  }  
  var packRes \= inferPackTernary(trits, r, c);  
  return {  
    packed: packRes.packed,  
    trits: trits,  
    rows: r,  
    cols: c,  
    row\_bytes: packRes.row\_bytes,  
    packed\_bytes: packRes.packed\_bytes,  
    scale: gamma,  
    nnz: nnz,  
    sparsity: n \> 0 ? (1.0 \- (nnz / n)) : 1.0  
  };  
}

/\*\*  
 \* Zero-multiply Add/Sub 1.58-bit Ternary GEMV (Int32 fixed-point mode).  
 \* Computes y\_int\[i\] \= sum\_j W\[i,j\] \* x\_int\[j\] with ZERO multiplications in inner loop.  
 \* If scale \!== 1.0, also returns float64 scaled output.  
 \*/  
function inferTernaryGemvInt32(packedInput, rows, cols, xInt32) {  
  var packed \= inferCoerceUint8Array\_(packedInput);  
  var x \= (xInt32 instanceof Int32Array) ? xInt32 : Int32Array.from(xInt32);  
  if (x.length \< cols) {  
    throw new Error('InferKernel: x length ' \+ x.length \+ ' \< cols ' \+ cols);  
  }  
  var rowBytes \= Math.ceil(cols / 5);  
  if (packed.length \< rows \* rowBytes) {  
    throw new Error('InferKernel: packed weight bytes ' \+ packed.length \+ ' \< ' \+ (rows \* rowBytes));  
  }  
  var out \= new Int32Array(rows);  
  var lut \= GCPU\_TRIT\_LUT\_;  
  var fullGroups \= (cols / 5\) \| 0;  
  var tailCols \= cols \- fullGroups \* 5;  
  var i, g, bIdx, lutOff, acc, j, t0, t1, t2, t3, t4, k, tk;

  for (i \= 0; i \< rows; i++) {  
    bIdx \= i \* rowBytes;  
    acc \= 0;  
    j \= 0;  
    for (g \= 0; g \< fullGroups; g++) {  
      lutOff \= packed\[bIdx++\] \* 5;  
      t0 \= lut\[lutOff\];  
      t1 \= lut\[lutOff \+ 1\];  
      t2 \= lut\[lutOff \+ 2\];  
      t3 \= lut\[lutOff \+ 3\];  
      t4 \= lut\[lutOff \+ 4\];  
      if (t0 \=== 1\) acc \= (acc \+ x\[j\]) \| 0;  
      else if (t0 \=== \-1) acc \= (acc \- x\[j\]) \| 0;  
      if (t1 \=== 1\) acc \= (acc \+ x\[j \+ 1\]) \| 0;  
      else if (t1 \=== \-1) acc \= (acc \- x\[j \+ 1\]) \| 0;  
      if (t2 \=== 1\) acc \= (acc \+ x\[j \+ 2\]) \| 0;  
      else if (t2 \=== \-1) acc \= (acc \- x\[j \+ 2\]) \| 0;  
      if (t3 \=== 1\) acc \= (acc \+ x\[j \+ 3\]) \| 0;  
      else if (t3 \=== \-1) acc \= (acc \- x\[j \+ 3\]) \| 0;  
      if (t4 \=== 1\) acc \= (acc \+ x\[j \+ 4\]) \| 0;  
      else if (t4 \=== \-1) acc \= (acc \- x\[j \+ 4\]) \| 0;  
      j \+= 5;  
    }  
    if (tailCols \> 0\) {  
      lutOff \= packed\[bIdx\] \* 5;  
      for (k \= 0; k \< tailCols; k++) {  
        tk \= lut\[lutOff \+ k\];  
        if (tk \=== 1\) acc \= (acc \+ x\[j \+ k\]) \| 0;  
        else if (tk \=== \-1) acc \= (acc \- x\[j \+ k\]) \| 0;  
      }  
    }  
    out\[i\] \= acc;  
  }  
  return out;  
}

/\*\*  
 \* Zero-multiply Add/Sub 1.58-bit Ternary GEMV (Float64 accumulation mode).  
 \* Computes y\[i\] \= scale \* sum\_j W\[i,j\] \* x\[j\] with ZERO weight multiplications in inner loop.  
 \*/  
function inferTernaryGemvFloat64(packedInput, rows, cols, xVec, scale) {  
  var packed \= inferCoerceUint8Array\_(packedInput);  
  var x \= (xVec instanceof Float64Array) ? xVec : Float64Array.from(xVec);  
  if (x.length \< cols) {  
    throw new Error('InferKernel: x length ' \+ x.length \+ ' \< cols ' \+ cols);  
  }  
  var rowBytes \= Math.ceil(cols / 5);  
  if (packed.length \< rows \* rowBytes) {  
    throw new Error('InferKernel: packed weight bytes ' \+ packed.length \+ ' \< ' \+ (rows \* rowBytes));  
  }  
  var sc \= (typeof scale \=== 'number') ? scale : 1.0;  
  var out \= new Float64Array(rows);  
  var lut \= GCPU\_TRIT\_LUT\_;  
  var fullGroups \= (cols / 5\) \| 0;  
  var tailCols \= cols \- fullGroups \* 5;  
  var i, g, bIdx, lutOff, acc, j, t0, t1, t2, t3, t4, k, tk;

  for (i \= 0; i \< rows; i++) {  
    bIdx \= i \* rowBytes;  
    acc \= 0.0;  
    j \= 0;  
    for (g \= 0; g \< fullGroups; g++) {  
      lutOff \= packed\[bIdx++\] \* 5;  
      t0 \= lut\[lutOff\];  
      t1 \= lut\[lutOff \+ 1\];  
      t2 \= lut\[lutOff \+ 2\];  
      t3 \= lut\[lutOff \+ 3\];  
      t4 \= lut\[lutOff \+ 4\];  
      if (t0 \=== 1\) acc \+= x\[j\];  
      else if (t0 \=== \-1) acc \-= x\[j\];  
      if (t1 \=== 1\) acc \+= x\[j \+ 1\];  
      else if (t1 \=== \-1) acc \-= x\[j \+ 1\];  
      if (t2 \=== 1\) acc \+= x\[j \+ 2\];  
      else if (t2 \=== \-1) acc \-= x\[j \+ 2\];  
      if (t3 \=== 1\) acc \+= x\[j \+ 3\];  
      else if (t3 \=== \-1) acc \-= x\[j \+ 3\];  
      if (t4 \=== 1\) acc \+= x\[j \+ 4\];  
      else if (t4 \=== \-1) acc \-= x\[j \+ 4\];  
      j \+= 5;  
    }  
    if (tailCols \> 0\) {  
      lutOff \= packed\[bIdx\] \* 5;  
      for (k \= 0; k \< tailCols; k++) {  
        tk \= lut\[lutOff \+ k\];  
        if (tk \=== 1\) acc \+= x\[j \+ k\];  
        else if (tk \=== \-1) acc \-= x\[j \+ k\];  
      }  
    }  
    out\[i\] \= (sc \=== 1.0) ? acc : (acc \* sc);  
  }  
  return out;  
}

// \=============================================================================  
// 4\. Fast Walsh-Hadamard Transform (FWHT) for Outlier-Resilient Quantization  
// \=============================================================================

function inferIsPowerOfTwo\_(n) {  
  return n \> 0 && ((n & (n \- 1)) \=== 0);  
}

function inferFwhtBlockInPlace\_(arr, offset, len, normalize) {  
  var h, i, j, u, v;  
  for (h \= 1; h \< len; h \<\<= 1\) {  
    var step \= h \<\< 1;  
    for (i \= offset; i \< offset \+ len; i \+= step) {  
      for (j \= i; j \< i \+ h; j++) {  
        u \= arr\[j\];  
        v \= arr\[j \+ h\];  
        arr\[j\] \= u \+ v;  
        arr\[j \+ h\] \= u \- v;  
      }  
    }  
  }  
  if (normalize) {  
    var invSqrt \= 1.0 / Math.sqrt(len);  
    for (i \= offset; i \< offset \+ len; i++) {  
      arr\[i\] \*= invSqrt;  
    }  
  }  
}

function inferFwht(vec, opts) {  
  var options \= opts \|\| {};  
  var normalize \= (typeof options.normalize \=== 'boolean') ? options.normalize : true;  
  var n \= vec.length;  
  var blockSize \= (typeof options.block\_size \=== 'number' && options.block\_size \> 0\) ? options.block\_size : n;  
  if (\!inferIsPowerOfTwo\_(blockSize)) {  
    throw new Error('InferKernel: FWHT block\_size must be a power of 2, got ' \+ blockSize);  
  }  
  if (n \=== 0 \|\| (n % blockSize) \!== 0\) {  
    throw new Error('InferKernel: FWHT vector length ' \+ n \+ ' must be a positive multiple of block\_size ' \+ blockSize);  
  }  
  var out \= new Float64Array(n);  
  var i;  
  for (i \= 0; i \< n; i++) out\[i\] \= vec\[i\];  
  for (i \= 0; i \< n; i \+= blockSize) {  
    inferFwhtBlockInPlace\_(out, i, blockSize, normalize);  
  }  
  return out;  
}

function inferComputeKurtosis\_(vec) {  
  var n \= vec.length;  
  if (n \=== 0\) return 0.0;  
  var mean \= 0.0;  
  var i, d, d2;  
  for (i \= 0; i \< n; i++) mean \+= vec\[i\];  
  mean /= n;  
  var m2 \= 0.0;  
  var m4 \= 0.0;  
  for (i \= 0; i \< n; i++) {  
    d \= vec\[i\] \- mean;  
    d2 \= d \* d;  
    m2 \+= d2;  
    m4 \+= d2 \* d2;  
  }  
  m2 /= n;  
  m4 /= n;  
  if (m2 \<= 1e-24) return 0.0;  
  return m4 / (m2 \* m2);  
}

// \=============================================================================  
// 5\. Pure-JS BF16 .safetensors LoRA Loader & Fused Residual Adapter  
// \=============================================================================

function inferParseSafetensorsBf16(rawInput) {  
  var u8 \= inferCoerceUint8Array\_(rawInput);  
  if (u8.length \< 8\) {  
    throw new Error('InferKernel: safetensors buffer too small (\< 8 bytes)');  
  }  
  var lo \= (u8\[0\] \| (u8\[1\] \<\< 8\) \| (u8\[2\] \<\< 16\) \| (u8\[3\] \<\< 24)) \>\>\> 0;  
  var hi \= (u8\[4\] \| (u8\[5\] \<\< 8\) \| (u8\[6\] \<\< 16\) \| (u8\[7\] \<\< 24)) \>\>\> 0;  
  var headerLen \= lo \+ hi \* 4294967296;  
  if (headerLen \<= 0 \|\| 8 \+ headerLen \> u8.length) {  
    throw new Error('InferKernel: invalid safetensors header\_len=' \+ headerLen \+ ' for size=' \+ u8.length);  
  }  
  var headerStr \= inferDecodeUtf8\_(u8, 8, 8 \+ headerLen);  
  var headerObj \= JSON.parse(headerStr);  
  var dataBase \= 8 \+ headerLen;  
  var metadata \= headerObj.\_\_metadata\_\_ \|\| {};  
  var tensors \= {};  
  var keys \= Object.keys(headerObj);  
  var i, k, entry, offsets, start, end, dtype, shape, numel, values;

  for (i \= 0; i \< keys.length; i++) {  
    k \= keys\[i\];  
    if (k \=== '\_\_metadata\_\_') continue;  
    entry \= headerObj\[k\];  
    if (\!entry \|\| \!entry.data\_offsets \|\| entry.data\_offsets.length \!== 2\) {  
      throw new Error('InferKernel: malformed tensor descriptor for "' \+ k \+ '"');  
    }  
    offsets \= entry.data\_offsets;  
    start \= dataBase \+ offsets\[0\];  
    end \= dataBase \+ offsets\[1\];  
    if (start \< dataBase \|\| end \> u8.length \|\| end \< start) {  
      throw new Error('InferKernel: tensor "' \+ k \+ '" offsets out of bounds');  
    }  
    dtype \= String(entry.dtype \|\| 'BF16').toUpperCase();  
    shape \= entry.shape \|\| \[\];  
    numel \= 1;  
    for (var s \= 0; s \< shape.length; s++) numel \*= shape\[s\];

    if (dtype \=== 'BF16') {  
      if ((end \- start) \!== numel \* 2\) {  
        throw new Error('InferKernel: BF16 byte size mismatch for "' \+ k \+ '"');  
      }  
      values \= inferDecodeBf16Bytes(u8, start, numel);  
    } else if (dtype \=== 'F32') {  
      if ((end \- start) \!== numel \* 4\) {  
        throw new Error('InferKernel: F32 byte size mismatch for "' \+ k \+ '"');  
      }  
      values \= new Float32Array(numel);  
      var dv \= new DataView(u8.buffer, u8.byteOffset \+ start, numel \* 4);  
      for (var fi \= 0; fi \< numel; fi++) {  
        values\[fi\] \= dv.getFloat32(fi \* 4, true);  
      }  
    } else {  
      throw new Error('InferKernel: unsupported safetensors dtype "' \+ dtype \+ '" for "' \+ k \+ '"');  
    }

    tensors\[k\] \= {  
      name: k,  
      dtype: dtype,  
      shape: shape,  
      numel: numel,  
      data\_offsets: offsets,  
      values: values  
    };  
  }

  return {  
    byte\_length: u8.length,  
    header\_length: headerLen,  
    sha256: inferSha256BytesHex\_(u8),  
    metadata: metadata,  
    tensors: tensors  
  };  
}

function inferLoadLoraBf16(args) {  
  var a \= args \|\| {};  
  var raw \= a.bytes \|\| a.buffer \|\| a.base64 \|\| a.data;  
  if (\!raw) {  
    throw new Error('InferKernel: load\_lora\_bf16 requires bytes, buffer, base64, or data');  
  }  
  var parsed \= inferParseSafetensorsBf16(raw);  
  var aKey \= a.lora\_a\_key \|\| 'lora\_A';  
  var bKey \= a.lora\_b\_key \|\| 'lora\_B';  
  var tA \= parsed.tensors\[aKey\];  
  var tB \= parsed.tensors\[bKey\];  
  if (\!tA \|\| \!tB) {  
    throw new Error('InferKernel: safetensors missing LoRA tensors "' \+ aKey \+ '" / "' \+ bKey \+ '"');  
  }  
  if (tA.shape.length \!== 2 \|\| tB.shape.length \!== 2\) {  
    throw new Error('InferKernel: LoRA tensors must be rank-2 matrices');  
  }  
  var rank \= tA.shape\[0\];  
  var inDim \= tA.shape\[1\];  
  var outDim \= tB.shape\[0\];  
  if (tB.shape\[1\] \!== rank) {  
    throw new Error('InferKernel: LoRA rank mismatch A=' \+ JSON.stringify(tA.shape) \+ ' B=' \+ JSON.stringify(tB.shape));  
  }  
  var metaAlpha \= (parsed.metadata && typeof parsed.metadata.lora\_alpha \!== 'undefined')  
    ? parseFloat(parsed.metadata.lora\_alpha)  
    : NaN;  
  var alpha \= (typeof a.alpha \=== 'number')  
    ? a.alpha  
    : (isFinite(metaAlpha) ? metaAlpha : GCPU\_TERNARY\_INFER\_CONFIG.DEFAULT\_LORA\_ALPHA);  
  var scale \= alpha / rank;  
  var adapterId \= a.adapter\_id \|\| ('lora\_' \+ parsed.sha256.slice(0, 12));

  var entry \= {  
    adapter\_id: adapterId,  
    sha256: parsed.sha256,  
    byte\_length: parsed.byte\_length,  
    header\_length: parsed.header\_length,  
    metadata: parsed.metadata,  
    rank: rank,  
    in\_dim: inDim,  
    out\_dim: outDim,  
    alpha: alpha,  
    scale: scale,  
    lora\_A: tA.values,  
    lora\_B: tB.values,  
    lora\_A\_shape: tA.shape,  
    lora\_B\_shape: tB.shape,  
    trainable\_params: tA.numel \+ tB.numel  
  };  
  GCPU\_LORA\_REGISTRY\_\[adapterId\] \= entry;

  return {  
    schema: GCPU\_TERNARY\_INFER\_CONFIG.SCHEMA\_LORA\_LOADED,  
    adapter\_id: adapterId,  
    sha256: entry.sha256,  
    byte\_length: entry.byte\_length,  
    header\_length: entry.header\_length,  
    rank: rank,  
    in\_dim: inDim,  
    out\_dim: outDim,  
    alpha: alpha,  
    scale: scale,  
    trainable\_params: entry.trainable\_params,  
    metadata: entry.metadata,  
    lora\_A\_preview: Array.prototype.slice.call(entry.lora\_A, 0, Math.min(8, entry.lora\_A.length)),  
    lora\_B\_preview: Array.prototype.slice.call(entry.lora\_B, 0, Math.min(8, entry.lora\_B.length))  
  };  
}

/\*\*  
 \* Fused Residual LoRA Adapter: y \= x \+ (alpha / r) \* B(A(x))  
 \* Operates with Float64 accumulation for bit-reproducible cross-runtime parity.  
 \*/  
function inferApplyLora(args) {  
  var a \= args \|\| {};  
  var adapter \= null;  
  if (a.adapter\_id && GCPU\_LORA\_REGISTRY\_\[a.adapter\_id\]) {  
    adapter \= GCPU\_LORA\_REGISTRY\_\[a.adapter\_id\];  
  } else if (a.lora\_A && a.lora\_B) {  
    var rInline \= a.rank \|\| GCPU\_TERNARY\_INFER\_CONFIG.DEFAULT\_LORA\_RANK;  
    var alphaInline \= (typeof a.alpha \=== 'number') ? a.alpha : rInline;  
    adapter \= {  
      adapter\_id: 'inline',  
      rank: rInline,  
      in\_dim: a.in\_dim \|\| (a.x ? a.x.length : 0),  
      out\_dim: a.out\_dim \|\| (a.x ? a.x.length : 0),  
      alpha: alphaInline,  
      scale: (typeof a.scale \=== 'number') ? a.scale : (alphaInline / rInline),  
      lora\_A: a.lora\_A,  
      lora\_B: a.lora\_B  
    };  
  } else {  
    throw new Error('InferKernel: apply\_lora requires registered adapter\_id or inline lora\_A/lora\_B');  
  }

  var x \= a.x \|\| a.input;  
  if (\!x \|\| x.length \!== adapter.in\_dim) {  
    throw new Error('InferKernel: apply\_lora input length mismatch: expected ' \+ adapter.in\_dim);  
  }  
  var r \= adapter.rank;  
  var dIn \= adapter.in\_dim;  
  var dOut \= adapter.out\_dim;  
  var scale \= (typeof a.scale \=== 'number') ? a.scale : adapter.scale;  
  var A \= adapter.lora\_A;  
  var B \= adapter.lora\_B;

  // Step 1: h \= A \* x  (length r)  
  var h \= new Float64Array(r);  
  var k, j, i, acc, rowOff;  
  for (k \= 0; k \< r; k++) {  
    rowOff \= k \* dIn;  
    acc \= 0.0;  
    for (j \= 0; j \< dIn; j++) {  
      acc \+= A\[rowOff \+ j\] \* x\[j\];  
    }  
    h\[k\] \= acc;  
  }

  // Step 2: y \= x \+ scale \* (B \* h)  (fused residual)  
  var y \= new Float64Array(dOut);  
  var residual \= (typeof a.residual \=== 'boolean') ? a.residual : (dOut \=== dIn);  
  var deltaSq \= 0.0;  
  var ySq \= 0.0;  
  for (i \= 0; i \< dOut; i++) {  
    rowOff \= i \* r;  
    acc \= 0.0;  
    for (k \= 0; k \< r; k++) {  
      acc \+= B\[rowOff \+ k\] \* h\[k\];  
    }  
    var delta \= scale \* acc;  
    deltaSq \+= delta \* delta;  
    var val \= residual ? (x\[i\] \+ delta) : delta;  
    y\[i\] \= val;  
    ySq \+= val \* val;  
  }

  if (a.normalize \=== true && ySq \> 1e-24) {  
    var invNorm \= 1.0 / Math.sqrt(ySq);  
    for (i \= 0; i \< dOut; i++) y\[i\] \*= invNorm;  
    ySq \= 1.0;  
  }

  return {  
    schema: GCPU\_TERNARY\_INFER\_CONFIG.SCHEMA\_INFER\_RESULT,  
    op: 'infer.apply\_lora',  
    adapter\_id: adapter.adapter\_id,  
    rank: r,  
    in\_dim: dIn,  
    out\_dim: dOut,  
    scale: scale,  
    residual: residual,  
    l2\_norm: Math.sqrt(ySq),  
    delta\_l2\_norm: Math.sqrt(deltaSq),  
    y: Array.prototype.slice.call(y),  
    hidden\_h: Array.prototype.slice.call(h)  
  };  
}

// \=============================================================================  
// 6\. Syscall Dispatcher (infer.\*)  
// \=============================================================================

function inferHandleSyscall(op, args, ctx) {  
  var a \= args \|\| {};  
  if (op \=== 'infer.ternary\_gemv') {  
    var rows \= a.rows;  
    var cols \= a.cols;  
    var packed \= a.packed;  
    if (\!packed && a.trits) {  
      packed \= inferPackTernary(a.trits, rows, cols).packed;  
    }  
    if (a.mode \=== 'int32') {  
      var yInt \= inferTernaryGemvInt32(packed, rows, cols, a.x);  
      return {  
        schema: GCPU\_TERNARY\_INFER\_CONFIG.SCHEMA\_INFER\_RESULT,  
        op: op,  
        mode: 'int32',  
        rows: rows,  
        cols: cols,  
        y: Array.prototype.slice.call(yInt)  
      };  
    }  
    var scale \= (typeof a.scale \=== 'number') ? a.scale : 1.0;  
    var yF64 \= inferTernaryGemvFloat64(packed, rows, cols, a.x, scale);  
    return {  
      schema: GCPU\_TERNARY\_INFER\_CONFIG.SCHEMA\_INFER\_RESULT,  
      op: op,  
      mode: 'float64',  
      rows: rows,  
      cols: cols,  
      scale: scale,  
      y: Array.prototype.slice.call(yF64)  
    };  
  }  
  if (op \=== 'infer.fwht') {  
    var yFwht \= inferFwht(a.x, {  
      normalize: (typeof a.normalize \=== 'boolean') ? a.normalize : true,  
      block\_size: a.block\_size  
    });  
    return {  
      schema: GCPU\_TERNARY\_INFER\_CONFIG.SCHEMA\_INFER\_RESULT,  
      op: op,  
      length: yFwht.length,  
      kurtosis\_in: inferComputeKurtosis\_(a.x),  
      kurtosis\_out: inferComputeKurtosis\_(yFwht),  
      y: Array.prototype.slice.call(yFwht)  
    };  
  }  
  if (op \=== 'infer.load\_lora\_bf16') {  
    return inferLoadLoraBf16(a);  
  }  
  if (op \=== 'infer.apply\_lora') {  
    return inferApplyLora(a);  
  }  
  if (op \=== 'infer.pack\_ternary') {  
    var pk \= inferPackTernary(a.trits, a.rows, a.cols);  
    return {  
      rows: pk.rows,  
      cols: pk.cols,  
      row\_bytes: pk.row\_bytes,  
      packed\_bytes: pk.packed\_bytes,  
      packed\_base64: inferBytesToBase64\_(pk.packed)  
    };  
  }  
  if (op \=== 'infer.unpack\_ternary') {  
    var up \= inferUnpackTernary(a.packed, a.rows, a.cols);  
    return {  
      rows: a.rows,  
      cols: a.cols,  
      trits: Array.prototype.slice.call(up)  
    };  
  }  
  if (op \=== 'infer.quantize\_ternary') {  
    var q \= inferQuantizeAbsmeanTernary(a.weights, a.rows, a.cols);  
    return {  
      rows: q.rows,  
      cols: q.cols,  
      row\_bytes: q.row\_bytes,  
      packed\_bytes: q.packed\_bytes,  
      scale: q.scale,  
      nnz: q.nnz,  
      sparsity: q.sparsity,  
      packed\_base64: inferBytesToBase64\_(q.packed)  
    };  
  }  
  if (op \=== 'infer.list\_loras') {  
    return {  
      adapters: Object.keys(GCPU\_LORA\_REGISTRY\_)  
    };  
  }  
  if (op \=== 'infer.self\_test') {  
    return runTernaryInferSelfTests(a);  
  }  
  throw new Error('ENOSYS: unsupported infer syscall op "' \+ op \+ '"');  
}

// \=============================================================================  
// 7\. Built-in Self-Test Suite (9 deterministic tests)  
// \=============================================================================

function runTernaryInferSelfTests(opts) {  
  var results \= \[\];  
  function record(id, name, ok, detail) {  
    results.push({ id: id, name: name, ok: \!\!ok, detail: detail \|\| '' });  
  }

  // T1: Exhaustive 243-state base-3 5-trit/byte pack/unpack \+ tail lengths  
  (function () {  
    var trits \= new Int8Array(243 \* 5);  
    var b, rem, k;  
    for (b \= 0; b \< 243; b++) {  
      rem \= b;  
      for (k \= 0; k \< 5; k++) {  
        trits\[b \* 5 \+ k\] \= (rem % 3\) \- 1;  
        rem \= (rem / 3\) \| 0;  
      }  
    }  
    var pk \= inferPackTernary(trits, 1, 243 \* 5);  
    var okBytes \= (pk.packed.length \=== 243);  
    for (b \= 0; b \< 243; b++) {  
      if (pk.packed\[b\] \!== b) okBytes \= false;  
    }  
    var up \= inferUnpackTernary(pk.packed, 1, 243 \* 5);  
    var okRound \= true;  
    for (b \= 0; b \< trits.length; b++) {  
      if (up\[b\] \!== trits\[b\]) okRound \= false;  
    }  
    // Non-multiple-of-5 length (7 cols x 3 rows)  
    var t2 \= new Int8Array(\[1, \-1, 0, 1, 1, \-1, 0,  0, 1, \-1, 0, 0, 1, \-1,  \-1, \-1, 1, 0, 1, 0, 1\]);  
    var pk2 \= inferPackTernary(t2, 3, 7);  
    var up2 \= inferUnpackTernary(pk2.packed, 3, 7);  
    var okTail \= (pk2.row\_bytes \=== 2 && pk2.packed\_bytes \=== 6);  
    for (b \= 0; b \< t2.length; b++) {  
      if (up2\[b\] \!== t2\[b\]) okTail \= false;  
    }  
    record('T1', '5-trit/byte exhaustive 243-state \+ tail pack/unpack', okBytes && okRound && okTail, 'states=243,tail\_cols=7');  
  })();

  // T2: Zero-multiply Int32 ternary GEMV exactness  
  (function () {  
    var rows \= 4, cols \= 13;  
    var W \= new Int8Array(rows \* cols);  
    var x \= new Int32Array(cols);  
    var i, j;  
    for (j \= 0; j \< cols; j++) x\[j\] \= ((j \* 7\) % 19\) \- 9;  
    for (i \= 0; i \< rows; i++) {  
      for (j \= 0; j \< cols; j++) {  
        W\[i \* cols \+ j\] \= ((i \* 5 \+ j \* 3\) % 3\) \- 1;  
      }  
    }  
    var pk \= inferPackTernary(W, rows, cols);  
    var y \= inferTernaryGemvInt32(pk.packed, rows, cols, x);  
    var ok \= true;  
    for (i \= 0; i \< rows; i++) {  
      var ref \= 0;  
      for (j \= 0; j \< cols; j++) ref \+= W\[i \* cols \+ j\] \* x\[j\];  
      if (y\[i\] \!== ref) ok \= false;  
    }  
    record('T2', 'Zero-multiply Int32 ternary GEMV exactness', ok, 'shape=4x13');  
  })();

  // T3: Zero-multiply Float64 ternary GEMV with scale factor  
  (function () {  
    var rows \= 6, cols \= 17;  
    var W \= new Int8Array(rows \* cols);  
    var x \= new Float64Array(cols);  
    var i, j;  
    for (j \= 0; j \< cols; j++) x\[j\] \= Math.sin(j \+ 1\) \* 0.5;  
    for (i \= 0; i \< rows; i++) {  
      for (j \= 0; j \< cols; j++) W\[i \* cols \+ j\] \= ((i \* 11 \+ j \* 7\) % 3\) \- 1;  
    }  
    var scale \= 0.375;  
    var pk \= inferPackTernary(W, rows, cols);  
    var y \= inferTernaryGemvFloat64(pk.packed, rows, cols, x, scale);  
    var maxErr \= 0.0;  
    for (i \= 0; i \< rows; i++) {  
      var ref \= 0.0;  
      for (j \= 0; j \< cols; j++) ref \+= W\[i \* cols \+ j\] \* x\[j\];  
      ref \*= scale;  
      var err \= Math.abs(y\[i\] \- ref);  
      if (err \> maxErr) maxErr \= err;  
    }  
    record('T3', 'Zero-multiply Float64 ternary GEMV scaled', maxErr \< 1e-14, 'max\_err=' \+ maxErr.toExponential(2));  
  })();

  // T4: AbsMean ternary quantization  
  (function () {  
    var w \= new Float64Array(\[1.2, \-0.9, 0.05, \-0.02, 0.85, \-1.1, 0.0, 0.7\]);  
    var q \= inferQuantizeAbsmeanTernary(w, 2, 4);  
    var ok \= (q.scale \> 0.5 && q.scale \< 0.7 && q.packed\_bytes \=== 2 && q.trits\[0\] \=== 1 && q.trits\[1\] \=== \-1 && q.trits\[2\] \=== 0 && q.trits\[3\] \=== 0);  
    record('T4', 'AbsMean 1.58-bit quantization', ok, 'gamma=' \+ q.scale.toFixed(4) \+ ',sparsity=' \+ q.sparsity.toFixed(2));  
  })();

  // T5: FWHT involution, Parseval norm preservation, outlier kurtosis suppression  
  (function () {  
    var n \= 64;  
    var x \= new Float64Array(n);  
    var i;  
    for (i \= 0; i \< n; i++) x\[i\] \= ((i % 7\) \- 3\) \* 0.1;  
    x\[5\] \= 18.5; // massive activation outlier  
    var h1 \= inferFwht(x, { normalize: true });  
    var h2 \= inferFwht(h1, { normalize: true });  
    var invErr \= 0.0, normX \= 0.0, normH \= 0.0;  
    for (i \= 0; i \< n; i++) {  
      var e \= Math.abs(h2\[i\] \- x\[i\]);  
      if (e \> invErr) invErr \= e;  
      normX \+= x\[i\] \* x\[i\];  
      normH \+= h1\[i\] \* h1\[i\];  
    }  
    var kIn \= inferComputeKurtosis\_(x);  
    var kOut \= inferComputeKurtosis\_(h1);  
    var ok \= (invErr \< 1e-13 && Math.abs(normX \- normH) \< 1e-11 && kOut \< kIn \* 0.2);  
    record('T5', 'FWHT involution \+ Parseval \+ outlier suppression', ok,  
      'inv\_err=' \+ invErr.toExponential(2) \+ ',kurt=' \+ kIn.toFixed(1) \+ '-\>' \+ kOut.toFixed(2));  
  })();

  // T6: BF16 bit-exact encode/decode roundtrip  
  (function () {  
    var vals \= \[0.0, \-0.0, 1.0, \-2.5, 0.125, 3.140625, \-1024.0, 0.0078125\];  
    var b \= inferEncodeFloat32ToBf16Bytes(vals);  
    var dec \= inferDecodeBf16Bytes(b, 0, vals.length);  
    var maxErr \= 0.0;  
    for (var i \= 0; i \< vals.length; i++) {  
      var e \= Math.abs(dec\[i\] \- vals\[i\]);  
      if (e \> maxErr) maxErr \= e;  
    }  
    record('T6', 'BF16 encode/decode bit-exactness', maxErr \=== 0.0, 'max\_err=' \+ maxErr);  
  })();

  // T7: Synthetic BF16 .safetensors LoRA parse \+ fused residual adapter  
  (function () {  
    var r \= 2, d \= 4;  
    var A \= new Float32Array(\[0.5, 0.0, \-0.5, 0.25,  0.0, 1.0, 0.5, \-0.25\]);  
    var B \= new Float32Array(\[1.0, 0.0,  0.0, 1.0,  \-0.5, 0.5,  0.25, \-0.25\]);  
    var aBytes \= inferEncodeFloat32ToBf16Bytes(A);  
    var bBytes \= inferEncodeFloat32ToBf16Bytes(B);  
    var hdrJson \= JSON.stringify({  
      \_\_metadata\_\_: { lora\_alpha: '4.0', lora\_rank: '2' },  
      lora\_A: { dtype: 'BF16', shape: \[r, d\], data\_offsets: \[0, aBytes.length\] },  
      lora\_B: { dtype: 'BF16', shape: \[d, r\], data\_offsets: \[aBytes.length, aBytes.length \+ bBytes.length\] }  
    });  
    var hdrBytes \= new Uint8Array(hdrJson.length);  
    for (var i \= 0; i \< hdrJson.length; i++) hdrBytes\[i\] \= hdrJson.charCodeAt(i);  
    var buf \= new Uint8Array(8 \+ hdrBytes.length \+ aBytes.length \+ bBytes.length);  
    buf\[0\] \= hdrBytes.length & 255;  
    buf\[1\] \= (hdrBytes.length \>\>\> 8\) & 255;  
    buf\[2\] \= (hdrBytes.length \>\>\> 16\) & 255;  
    buf\[3\] \= (hdrBytes.length \>\>\> 24\) & 255;  
    buf.set(hdrBytes, 8);  
    buf.set(aBytes, 8 \+ hdrBytes.length);  
    buf.set(bBytes, 8 \+ hdrBytes.length \+ aBytes.length);

    var loaded \= inferHandleSyscall('infer.load\_lora\_bf16', { adapter\_id: '\_\_selftest\_lora\_\_', bytes: buf });  
    var x \= \[1.0, 2.0, \-1.0, 4.0\];  
    // h \= A\*x \= \[0.5\*1 \- 0.5\*(-1) \+ 0.25\*4, 1.0\*2 \+ 0.5\*(-1) \- 0.25\*4\] \= \[2.0, 0.5\]  
    // scale \= 4/2 \= 2.0  
    // B\*h \= \[2.0, 0.5, \-0.75, 0.375\] \-\> scale\*B\*h \= \[4.0, 1.0, \-1.5, 0.75\]  
    // y \= x \+ scale\*B\*h \= \[5.0, 3.0, \-2.5, 4.75\]  
    var res \= inferHandleSyscall('infer.apply\_lora', { adapter\_id: '\_\_selftest\_lora\_\_', x: x });  
    var expected \= \[5.0, 3.0, \-2.5, 4.75\];  
    var maxErr \= 0.0;  
    for (i \= 0; i \< d; i++) {  
      var e \= Math.abs(res.y\[i\] \- expected\[i\]);  
      if (e \> maxErr) maxErr \= e;  
    }  
    delete GCPU\_LORA\_REGISTRY\_\['\_\_selftest\_lora\_\_'\];  
    record('T7', 'BF16 .safetensors load \+ fused residual LoRA', loaded.rank \=== 2 && loaded.scale \=== 2.0 && maxErr \< 1e-6, 'max\_err=' \+ maxErr);  
  })();

  // T8: Syscall router dispatch \+ error handling  
  (function () {  
    var fwRes \= inferHandleSyscall('infer.fwht', { x: \[1, 1, 1, 1\], normalize: false });  
    var gemvRes \= inferHandleSyscall('infer.ternary\_gemv', { trits: \[1, \-1, 1, \-1\], rows: 1, cols: 4, x: \[10, 3, 2, 1\], mode: 'int32' });  
    var threw \= false;  
    try {  
      inferHandleSyscall('infer.nonexistent\_op', {});  
    } catch (err) {  
      threw \= true;  
    }  
    var ok \= (fwRes.y\[0\] \=== 4 && fwRes.y\[1\] \=== 0 && gemvRes.y\[0\] \=== 8 && threw);  
    record('T8', 'Syscall router dispatch \+ ENOSYS guard', ok, 'fwht\[0\]=' \+ fwRes.y\[0\] \+ ',gemv\[0\]=' \+ gemvRes.y\[0\]);  
  })();

  // T9: Export bag & namespace registration verification  
  (function () {  
    var ok \= (  
      \_\_GCPU\_KERNEL\_EXPORTS\_\_ &&  
      typeof \_\_GCPU\_KERNEL\_EXPORTS\_\_.inferHandleSyscall \=== 'function' &&  
      typeof \_\_GCPU\_KERNEL\_EXPORTS\_\_.runTernaryInferSelfTests \=== 'function' &&  
      \_\_GCPU\_KERNEL\_EXPORTS\_\_.infer &&  
      typeof \_\_GCPU\_KERNEL\_EXPORTS\_\_.infer.ternary\_gemv \=== 'function' &&  
      typeof \_\_GCPU\_KERNEL\_EXPORTS\_\_.infer.fwht \=== 'function' &&  
      typeof \_\_GCPU\_KERNEL\_EXPORTS\_\_.infer.load\_lora\_bf16 \=== 'function' &&  
      typeof \_\_GCPU\_KERNEL\_EXPORTS\_\_.infer.apply\_lora \=== 'function' &&  
      typeof \_\_GCPU\_KERNEL\_EXPORTS\_\_.infer.self\_test \=== 'function'  
    );  
    record('T9', 'G-CPU kernel port/dispatch namespace registration', ok, 'ops=5');  
  })();

  var passed \= 0;  
  for (var i \= 0; i \< results.length; i++) {  
    if (results\[i\].ok) passed++;  
  }  
  return {  
    schema: GCPU\_TERNARY\_INFER\_CONFIG.SCHEMA\_SELFTEST,  
    version: GCPU\_TERNARY\_INFER\_CONFIG.VERSION,  
    passed: passed,  
    total: results.length,  
    all\_passed: passed \=== results.length,  
    results: results  
  };  
}

// \=============================================================================  
// 8\. G-CPU Kernel Port / Dispatch Namespace Registration & Bidirectional Chaining  
// \=============================================================================

var GCPU\_INFER\_NAMESPACE\_ \= {  
  ternary\_gemv: function (args, ctx) { return inferHandleSyscall('infer.ternary\_gemv', args, ctx); },  
  fwht: function (args, ctx) { return inferHandleSyscall('infer.fwht', args, ctx); },  
  load\_lora\_bf16: function (args, ctx) { return inferHandleSyscall('infer.load\_lora\_bf16', args, ctx); },  
  apply\_lora: function (args, ctx) { return inferHandleSyscall('infer.apply\_lora', args, ctx); },  
  self\_test: function (args, ctx) { return inferHandleSyscall('infer.self\_test', args, ctx); },  
  pack\_ternary: inferPackTernary,  
  unpack\_ternary: inferUnpackTernary,  
  quantize\_ternary: inferQuantizeAbsmeanTernary,  
  ternary\_gemv\_int32: inferTernaryGemvInt32,  
  ternary\_gemv\_float64: inferTernaryGemvFloat64,  
  fwht\_raw: inferFwht,  
  decode\_bf16\_bytes: inferDecodeBf16Bytes,  
  encode\_bf16\_bytes: inferEncodeFloat32ToBf16Bytes,  
  parse\_safetensors: inferParseSafetensorsBf16,  
  handleSyscall: inferHandleSyscall  
};

\_\_GCPU\_KERNEL\_EXPORTS\_\_.GCPU\_TERNARY\_INFER\_CONFIG \= GCPU\_TERNARY\_INFER\_CONFIG;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferHandleSyscall \= inferHandleSyscall;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.runTernaryInferSelfTests \= runTernaryInferSelfTests;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.infer \= GCPU\_INFER\_NAMESPACE\_;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferPackTernary \= inferPackTernary;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferUnpackTernary \= inferUnpackTernary;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferQuantizeAbsmeanTernary \= inferQuantizeAbsmeanTernary;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferTernaryGemvInt32 \= inferTernaryGemvInt32;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferTernaryGemvFloat64 \= inferTernaryGemvFloat64;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferFwht \= inferFwht;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferDecodeBf16Bytes \= inferDecodeBf16Bytes;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferEncodeFloat32ToBf16Bytes \= inferEncodeFloat32ToBf16Bytes;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferParseSafetensorsBf16 \= inferParseSafetensorsBf16;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferLoadLoraBf16 \= inferLoadLoraBf16;  
\_\_GCPU\_KERNEL\_EXPORTS\_\_.inferApplyLora \= inferApplyLora;

// Chain into kernel handleSyscall cleanly in BOTH Stage-0 new Function(...) load orders:  
//   Order A (\[kernel, infer\]): \_\_GCPU\_KERNEL\_EXPORTS\_\_.handleSyscall is already set by kernel.  
//   Order B (\[infer, kernel\]): function handleSyscall from kernel is hoisted into the shared  
//     new Function(...) lexical scope; wrapping and reassigning it here ensures that when kernel  
//     later executes \`\_\_GCPU\_KERNEL\_EXPORTS\_\_.handleSyscall \= handleSyscall\`, it preserves the chain\!  
(function () {  
  var prevExported \= (typeof \_\_GCPU\_KERNEL\_EXPORTS\_\_.handleSyscall \=== 'function')  
    ? \_\_GCPU\_KERNEL\_EXPORTS\_\_.handleSyscall  
    : null;  
  var prevLexical \= (typeof handleSyscall \=== 'function') ? handleSyscall : null;  
  var prevFn \= prevExported \|\| prevLexical;

  if (\!prevFn \|\| \!prevFn.\_\_gcpuInferWrapped) {  
    var chainedHandleSyscall \= function (op, args, ctx) {  
      if (typeof op \=== 'string' && op.indexOf('infer.') \=== 0\) {  
        return inferHandleSyscall(op, args, ctx);  
      }  
      if (prevFn) {  
        return prevFn(op, args, ctx);  
      }  
      throw new Error('ENOSYS: unsupported syscall op "' \+ op \+ '"');  
    };  
    chainedHandleSyscall.\_\_gcpuInferWrapped \= true;  
    \_\_GCPU\_KERNEL\_EXPORTS\_\_.handleSyscall \= chainedHandleSyscall;  
    if (prevLexical && \!prevLexical.\_\_gcpuInferWrapped) {  
      try {  
        handleSyscall \= chainedHandleSyscall;  
      } catch (e) {  
        // Ignore if handleSyscall is read-only in host environment  
      }  
    }  
  }  
})();

if (typeof globalThis \!== 'undefined' && globalThis) {  
  if (\!globalThis.\_\_GCPU\_KERNEL\_EXPORTS\_\_) {  
    globalThis.\_\_GCPU\_KERNEL\_EXPORTS\_\_ \= \_\_GCPU\_KERNEL\_EXPORTS\_\_;  
  }  
}

if (typeof module \!== 'undefined' && module.exports) {  
  module.exports \= {  
    GCPU\_TERNARY\_INFER\_CONFIG: GCPU\_TERNARY\_INFER\_CONFIG,  
    infer: GCPU\_INFER\_NAMESPACE\_,  
    inferHandleSyscall: inferHandleSyscall,  
    runTernaryInferSelfTests: runTernaryInferSelfTests,  
    inferPackTernary: inferPackTernary,  
    inferUnpackTernary: inferUnpackTernary,  
    inferQuantizeAbsmeanTernary: inferQuantizeAbsmeanTernary,  
    inferTernaryGemvInt32: inferTernaryGemvInt32,  
    inferTernaryGemvFloat64: inferTernaryGemvFloat64,  
    inferFwht: inferFwht,  
    inferDecodeBf16Bytes: inferDecodeBf16Bytes,  
    inferEncodeFloat32ToBf16Bytes: inferEncodeFloat32ToBf16Bytes,  
    inferParseSafetensorsBf16: inferParseSafetensorsBf16,  
    inferLoadLoraBf16: inferLoadLoraBf16,  
    inferApplyLora: inferApplyLora,  
    \_\_GCPU\_KERNEL\_EXPORTS\_\_: \_\_GCPU\_KERNEL\_EXPORTS\_\_  
  };  
}  
