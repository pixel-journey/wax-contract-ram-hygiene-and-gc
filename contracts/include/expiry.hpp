#pragma once

/**
 * Pure expiry helpers. No <eosio/...> headers so a host C++17 compiler
 * can unit-test them without CDT. Not compiled in this repository.
 */

#include <cstdint>

namespace ramhygiene {

/** A row is due when now is strictly greater than expiry. Equal is still live. */
inline bool is_expired(uint32_t now_sec, uint32_t expiry_sec) {
  return now_sec > expiry_sec;
}

/**
 * Clamp a requested page size into [1, hard_cap].
 * hard_cap is the CPU bound. Callers must not loop past the returned value.
 */
inline uint32_t clamp_page(uint32_t requested, uint32_t hard_cap) {
  if (hard_cap == 0) return 0;
  if (requested == 0 || requested > hard_cap) return hard_cap;
  return requested;
}

}  // namespace ramhygiene
