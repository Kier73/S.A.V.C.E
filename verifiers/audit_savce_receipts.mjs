#!/usr/bin/env node
// Zero-import standalone SAVCE receipt & MANIFEST.json auditor (Node.js built-ins only).
// Enforces SAVCE Theorem T-06 raw-token float guard (defeating Number.isInteger(0.0)).

import crypto from "crypto";
import fs from "fs";
import path from "path";
import { fileURLToPath } from "url";

export function rawJsonHasFloatToken(rawText) {
  let inStr = false;
  let esc = false;
  for (let i = 0; i < rawText.length; i++) {
    const ch = rawText[i];
    if (inStr) {
      if (esc) { esc = false; continue; }
      if (ch === "\\") { esc = true; continue; }
      if (ch === '"') inStr = false;
      continue;
    }
    if (ch === '"') { inStr = true; continue; }
    if (ch === "-" || (ch >= "0" && ch <= "9")) {
      let j = i;
      while (j < rawText.length && /[0-9eE.+\-]/.test(rawText[j])) j++;
      const tok = rawText.slice(i, j);
      if (tok.includes(".") || tok.includes("e") || tok.includes("E")) {
        return true;
      }
      i = j - 1;
    }
  }
  return false;
}

function jsonStringAscii(str) {
  return JSON.stringify(str).replace(/[\u0080-\uffff]/g, ch =>
    "\\u" + ch.charCodeAt(0).toString(16).padStart(4, "0")
  );
}

export function canonicalJson(obj) {
  if (typeof obj === "string") return jsonStringAscii(obj);
  if (obj === null || typeof obj !== "object") return JSON.stringify(obj);
  if (Array.isArray(obj)) return "[" + obj.map(canonicalJson).join(",") + "]";
  const keys = Object.keys(obj).sort();
  return "{" + keys.map(k => jsonStringAscii(k) + ":" + canonicalJson(obj[k])).join(",") + "}";
}

function walkFiles(dir, out = []) {
  for (const ent of fs.readdirSync(dir, { withFileTypes: true })) {
    if (ent.name === ".git" || ent.name === "__pycache__") continue;
    const full = path.join(dir, ent.name);
    if (ent.isDirectory()) walkFiles(full, out);
    else out.push(full);
  }
  return out;
}

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), "..");
const allFiles = walkFiles(root).sort();
const externalDependencyDirs = new Set(["I_star", "VLD Genomic-Algebra"]);
function isExternalDependency(file) {
  return path.relative(root, file).split(path.sep).some(part => externalDependencyDirs.has(part));
}
const targets = allFiles.filter(
  f => !isExternalDependency(f) &&
    (f.endsWith("final_audit_certification.json") || f.endsWith("_receipt.json"))
);

if (targets.length === 0) {
  console.error("FAIL: no SAVCE certification or stage receipts found");
  process.exit(1);
}

for (const f of targets) {
  const raw = fs.readFileSync(f, "utf8");
  if (rawJsonHasFloatToken(raw)) {
    console.error(`FAIL: MALFORMED_FLOAT_RECEIPT_EXCEPTION in ${path.relative(root, f)}`);
    process.exit(1);
  }
  const obj = JSON.parse(raw);
  if ("contains_float" in obj && obj.contains_float !== false) {
    console.error(`FAIL: contains_float !== false in ${path.relative(root, f)}`);
    process.exit(1);
  }
}

// Self-test negative float-token traps (T-06)
if (!rawJsonHasFloatToken('{"a":0.0}') || !rawJsonHasFloatToken('{"a":1e3}') || rawJsonHasFloatToken('{"a":0,"s":"0.0"}')) {
  console.error("FAIL: T-06 raw-token float guard self-test failed");
  process.exit(1);
}

console.log(`[NODE AUDIT PASS] ${targets.length}/${targets.length} SAVCE certification & stage receipts strictly zero-float (T-06).`);

const mfPath = path.join(root, "MANIFEST.json");
if (fs.existsSync(mfPath)) {
  const rawMf = fs.readFileSync(mfPath, "utf8");
  if (rawJsonHasFloatToken(rawMf)) {
    console.error("FAIL: float token in MANIFEST.json");
    process.exit(1);
  }
  const data = JSON.parse(rawMf);
  if (data.contains_float !== false) {
    console.error("FAIL: MANIFEST.json contains_float !== false");
    process.exit(1);
  }
  const claimed = data.manifest_sha256;
  const core = { ...data };
  delete core.manifest_sha256;
  const h = crypto.createHash("sha256");
  h.update(Buffer.from(data.schema, "ascii"));
  h.update(Buffer.from([0]));
  h.update(Buffer.from(canonicalJson(core), "ascii"));
  const actual = h.digest("hex");
  if (actual !== claimed) {
    console.error(`FAIL: MANIFEST.json digest mismatch ${actual} !== ${claimed}`);
    process.exit(1);
  }
  console.log(`[NODE AUDIT PASS] MANIFEST.json verified (${data.file_count} files, SHA-256=${actual.slice(0, 16)}...).`);
}
