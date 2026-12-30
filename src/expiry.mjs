/**
 * Host mirror of contracts/include/expiry.hpp.
 * Not compiled with CDT. Not a RAM measurement.
 */

export const TTL_MAX = 365 * 24 * 60 * 60;
export const GC_HARD_CAP = 50;

export function isExpired(nowSec, expirySec) {
  return nowSec > expirySec;
}

/** requested 0 is the hard cap, not "erase nothing". */
export function clampPage(requested, hardCap) {
  if (hardCap === 0) return 0;
  if (requested === 0 || requested > hardCap) return hardCap;
  return requested;
}

/** uint32 addition, the width of expiry = now + ttl in the skeleton. */
export function addUint32(nowSec, ttlSec) {
  return (nowSec + ttlSec) >>> 0;
}
