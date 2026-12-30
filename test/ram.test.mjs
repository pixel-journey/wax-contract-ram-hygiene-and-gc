import test from "node:test";
import assert from "node:assert/strict";
import { gcBatch } from "../src/ram.mjs";

test("gcbatch erases only expired rows in expiry order and respects maxRows", () => {
  const rows = [
    { id: 1, expiresSec: 100 },
    { id: 2, expiresSec: 500 },
    { id: 3, expiresSec: 200 },
    { id: 4, expiresSec: 150 },
  ];
  const r1 = gcBatch(rows, 250, 2);
  assert.equal(r1.erased, 2);
  assert.deepEqual(r1.remaining.map(r => r.id), [2, 3]);

  const r2 = gcBatch(r1.remaining, 250, 10);
  assert.equal(r2.erased, 1);
  assert.deepEqual(r2.remaining.map(r => r.id), [2]);
});
