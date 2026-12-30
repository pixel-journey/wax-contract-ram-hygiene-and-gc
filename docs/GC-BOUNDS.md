# Bounded garbage collection

> **Trust:** `educational-reference`. `contracts/src/ramhygiene.cpp` is not compiled.

An unbounded loop over a table fails the transaction when CPU runs out, and it fails for **everyone** still in that transaction.

| Rule | Why |
| --- | --- |
| Secondary index on `expiry` | Stop at the first row that is still live when sorted by expiry |
| Hard cap (`GC_HARD_CAP`, here 50) | One action cannot walk the whole table |
| `clamp_page` | A caller asking for "all" still gets the cap |
| Permissionless `gc` | Anyone can pay the CPU to clean expired rows |
| Equal-to-now is **not** expired | `is_expired` is strict `>` |

Call `gc` again on the next transaction if the return count equals the cap. Do not raise the cap until a testnet trace shows headroom under the chain CPU limit.

Pure helpers live in `contracts/include/expiry.hpp`. `npm test` mirrors them. A request of `0` becomes the hard cap, not an empty sweep. See [ZERO-IS-THE-CAP.md](ZERO-IS-THE-CAP.md).

## What this page will not claim

- That 50 rows is safe on mainnet. Measure it.
- That a secondary index replaces the page cap.
- A broadcast from this repository.
