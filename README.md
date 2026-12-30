# WAX / Antelope RAM Hygiene & Paginated Garbage Collection

An educational WAX / Antelope C++17 smart contract demonstrating **user-paid RAM**, immediate `closerow` reclamation, and **bounded-CPU paginated garbage collection** (`gcbatch`) via an expiry secondary index.

- **Status**: Educational example — **not deployed on WAX mainnet and not audited**.

## What This Teaches

1. **User-Paid RAM (`emplace(owner, ...)`)**: Every row is billed to `owner`'s RAM quota with a strict 128-byte payload cap so spam cannot drain the contract's own RAM.
2. **Sorted Expiry Secondary Index (`byexpiry`)**: Ordering rows by `expires_sec` makes `gcbatch` `O(k)` for `k` expired rows instead of scanning the entire table.
3. **Bounded CPU (`max_rows <= 50`)**: Erasing in small batches stays safely under Antelope's ~30ms transaction CPU deadline and refunds RAM directly to the original `ram_payer`.

## Running Tests & Compilation

```bash
npm test
```

## Read More

- [WAX Developer Docs — RAM & Resources](https://docs.wax.io/build/dapp-development/smart-contract-quickstart/)
- [Antelope Multi-Index Secondary Indexes](https://docs.antelope.io/)

MIT — Pixel Journey
