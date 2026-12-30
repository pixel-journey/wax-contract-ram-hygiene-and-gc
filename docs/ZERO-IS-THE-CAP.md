# A page request of 0 is the hard cap, not an empty sweep

`clamp_page` in `contracts/include/expiry.hpp`:

| Requested | Hard cap | Returned |
| --- | --- | --- |
| 0 | 50 | `50` |
| 1 | 50 | `1` |
| 50 | 50 | `50` |
| 51 | 50 | `50` |
| 0 | 0 | `0` |

`gc` then refuses a cap of `0`. A caller who passes `max_rows = 0` does not get a no-op. The helper rewrites it to `50`, and the action erases up to 50 expired rows. Asking for one row is the only way to touch one row.

Expiry is the other boundary. `is_expired` is `now > expiry`. At the expiry second the row is still live. It becomes due on the next second.

`open` stores `expiry = now + ttl` in a `uint32_t`. `365 * 24 * 60 * 60` is `31536000`. That is the integer in the check, not a calendar year: `366` days is `31622400`, which the check refuses. Near the top of `uint32`, `4294967295 + 1` wraps to `0`. A row whose expiry wrapped to `0` is already expired at the second it was written, because `now > 0`.

This page does not measure CPU and does not buy RAM.
