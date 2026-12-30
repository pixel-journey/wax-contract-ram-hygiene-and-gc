# wax-contract-ram-hygiene-and-gc

**Trust:** `educational-reference`. Not deployed. Not audited. C++ is uncompiled in this tree.

Educational WAX/Antelope patterns for contracts that store rows without leaking RAM onto the contract account:

- The **user** who benefits pays RAM (`ram_payer` on `emplace`)
- Rows carry an **expiry** and a secondary index so garbage collection does not scan the whole table
- GC is **paginated**: a hard cap on rows touched per action so CPU stays bounded
- `close` / erase refunds RAM to the original payer when the row is empty

## Honesty gates

- No WASM is produced here. No account is created. No broadcast.
- RAM payer, bill-to-self, and secondary-index costs must be re-checked against the live CDT and chain.
- A secondary index does not make an unbounded loop safe. The page cap is the safety bound.
- This skeleton does not measure real CPU. Hosts must profile on a testnet before raising the cap.

## Layout

| Path | Role |
| --- | --- |
| `contracts/include/expiry.hpp` | Pure expiry helpers (no `eosio` headers) |
| `contracts/src/ramhygiene.cpp` | Educational contract skeleton |
| `docs/RAM-PAYER.md` | Who pays, who is refunded |
| `docs/GC-BOUNDS.md` | Why GC must be paged |

A `gc` request of `0` is rewritten to the hard cap `50`. The expiry second is still live. `npm test` mirrors `expiry.hpp`. [docs/ZERO-IS-THE-CAP.md](docs/ZERO-IS-THE-CAP.md). The C++ is still uncompiled.

## Related

- [wax-contract-testing-patterns](https://github.com/pixel-journey/wax-contract-testing-patterns)
- [px-cpu-eosio-powerup-sponsor-pool](https://github.com/pixel-journey/px-cpu-eosio-powerup-sponsor-pool) — PowerUp / RAM are different resources

## What this repo will not claim

- A production-ready, deployed, or audited contract.
- That `ram_payer` on one `emplace` covers every later index or notification.
- A broadcast from this repository.
