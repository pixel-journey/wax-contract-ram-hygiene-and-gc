# Who pays RAM

> **Trust:** `educational-reference`. Not a compiled contract.

| Action | Payer |
| --- | --- |
| `open` / `emplace` | The **user** passed as `ram_payer` |
| Later `modify` that grows the row | Must name a payer again, or the contract pays |
| `erase` / `close` | RAM is refunded to the account that paid, if it still exists |

**Gates**

- Defaulting `ram_payer` to `get_self()` bills the contract. That is how contracts run out of RAM.
- A secondary index is extra RAM. The first `emplace` payer covers the row as stored at insert time; confirm growth on modify against your CDT version.
- Notifying another contract can bill the notifier if that contract stores a row.

RAM is not CPU and not NET. See PowerUp / delegatebw in [px-cpu-eosio-powerup-sponsor-pool](https://github.com/pixel-journey/px-cpu-eosio-powerup-sponsor-pool).

## What this page will not claim

- Exact byte costs without a chain measurement.
- That erase always refunds if the original payer account was deleted.
- A broadcast from this repository.
