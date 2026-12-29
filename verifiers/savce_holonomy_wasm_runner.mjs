// SAVCE x I_star Zero-Import WASM Runner for `savce_holonomy_transforms.wasm`
// Strictly verifies WebAssembly.Module.imports(mod).length === 0 and zero-float JSON output.

import fs from "fs";
import path from "path";
import { fileURLToPath } from "url";

const __dirname = path.dirname(fileURLToPath(import.meta.url));
export const DEFAULT_WASM_PATH = path.resolve(
  __dirname,
  "..",
  "libsavce_core",
  "wasm",
  "savce_holonomy_transforms.wasm"
);

function u32Hex(v) {
  return (v >>> 0).toString(16).padStart(8, "0");
}

export async function runHolonomyPacketWasm(packetBuf, wasmPath = DEFAULT_WASM_PATH) {
  const wasmBytes = fs.readFileSync(wasmPath);
  const mod = await WebAssembly.compile(wasmBytes);
  const imports = WebAssembly.Module.imports(mod);
  if (imports.length !== 0) {
    throw new Error(`ZERO_IMPORT_VIOLATION: imports=${imports.length}`);
  }
  const inst = await WebAssembly.instantiate(mod, {});
  const ex = inst.exports;
  const mem = new Uint8Array(ex.memory.buffer);
  const dv = new DataView(ex.memory.buffer);

  const inPtr = ex.savce_ht_in_buf_ptr() >>> 0;
  mem.set(packetBuf, inPtr);

  const rc = ex.savce_ht_exec_packet(packetBuf.length >>> 0) >>> 0;
  const resPtr = ex.savce_ht_result_ptr() >>> 0;
  const outPtr = ex.savce_ht_out_vec_ptr() >>> 0;

  const status = dv.getUint32(resPtr + 0, true);
  const vecLen = dv.getUint32(resPtr + 4, true);
  const stepCount = dv.getUint32(resPtr + 8, true);
  const trapCode = dv.getUint32(resPtr + 12, true);
  const holLo = dv.getUint32(resPtr + 16, true);
  const holHi = dv.getUint32(resPtr + 20, true);
  const defLo = dv.getUint32(resPtr + 24, true);
  const defHi = dv.getUint32(resPtr + 28, true);
  const einLo = dv.getUint32(resPtr + 32, true);
  const einHi = dv.getUint32(resPtr + 36, true);
  const eoutLo = dv.getUint32(resPtr + 40, true);
  const eoutHi = dv.getUint32(resPtr + 44, true);
  const rollbackExact = dv.getUint32(resPtr + 48, true) !== 0;
  const adjNonAb = dv.getUint32(resPtr + 52, true);
  const shaBytes = mem.slice(resPtr + 64, resPtr + 96);
  const chainSha256 = Array.from(shaBytes)
    .map((b) => b.toString(16).padStart(2, "0"))
    .join("");

  const outputVec = [];
  for (let i = 0; i < vecLen; i++) {
    outputVec.push(dv.getInt32(outPtr + i * 4, true));
  }

  return {
    adjacent_non_abelian: adjNonAb,
    backend: "wasm32_zero_import",
    chain_sha256: chainSha256,
    contains_float: false,
    defect_hex: u32Hex(defHi) + u32Hex(defLo),
    energy_in_folded: { hi32: einHi, lo32: einLo },
    energy_out_folded: { hi32: eoutHi, lo32: eoutLo },
    holonomy_hex: u32Hex(holHi) + u32Hex(holLo),
    output_head4: outputVec.slice(0, 4),
    output_vec: outputVec,
    rollback_exact: rollbackExact,
    status: rc !== status ? rc : status,
    step_count: stepCount,
    trap_code: trapCode,
    vec_len: vecLen,
    wasm_bytes: wasmBytes.length,
    wasm_import_count: imports.length,
  };
}

async function main() {
  const chunks = [];
  for await (const ch of process.stdin) chunks.push(ch);
  const pkt = Buffer.concat(chunks);
  const wasmPath = process.argv[2] || DEFAULT_WASM_PATH;
  const res = await runHolonomyPacketWasm(pkt, wasmPath);
  process.stdout.write(JSON.stringify(res) + "\n");
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  main().catch((err) => {
    console.error(String(err));
    process.exit(1);
  });
}
