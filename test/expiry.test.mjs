import { describe, it } from "node:test";
import assert from "node:assert/strict";
import { GC_HARD_CAP, TTL_MAX, addUint32, clampPage, isExpired } from "../src/expiry.mjs";

describe("zero is the cap, and the expiry second is still live", () => {
  it("treats a request of 0 as the hard cap", () => {
    assert.equal(GC_HARD_CAP, 50);
    assert.equal(clampPage(0, 50), 50);
    assert.equal(clampPage(1, 50), 1);
    assert.equal(clampPage(50, 50), 50);
    assert.equal(clampPage(51, 50), 50);
    assert.equal(clampPage(0, 0), 0);
  });

  it("keeps a row live on the expiry second", () => {
    assert.equal(isExpired(100, 100), false);
    assert.equal(isExpired(101, 100), true);
  });

  it("wraps uint32 now + ttl onto 0, which is already expired", () => {
    assert.equal(TTL_MAX, 31_536_000);
    assert.equal(366 * 24 * 60 * 60, 31_622_400);
    const wrapped = addUint32(0xffff_ffff, 1);
    assert.equal(wrapped, 0);
    assert.equal(isExpired(0xffff_ffff, wrapped), true);
  });
});
