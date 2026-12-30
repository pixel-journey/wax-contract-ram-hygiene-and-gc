/**
 * Educational RAM hygiene skeleton.
 * Not compiled. Not deployed. Not audited.
 *
 * Patterns shown:
 *   - emplace with an explicit ram_payer (the user, not the contract)
 *   - secondary index on expiry so GC does not scan unrelated rows
 *   - gc() stops after a hard page cap
 *   - erase returns RAM to the payer recorded on the row
 *
 * Re-check multi_index payer rules against the CDT version you compile with.
 */

#include <eosio/eosio.hpp>
#include "../include/expiry.hpp"

using namespace eosio;

CONTRACT ramhygiene : public contract {
public:
  using contract::contract;

  static constexpr uint32_t GC_HARD_CAP = 50;

  ACTION open(name user, uint32_t ttl_sec) {
    require_auth(user);
    check(ttl_sec > 0 && ttl_sec <= 365u * 24u * 60u * 60u, "ttl out of range");

    rows_t rows(get_self(), get_self().value);
    auto existing = rows.find(user.value);
    check(existing == rows.end(), "row already open");

    const uint32_t now = current_time_point().sec_since_epoch();
    rows.emplace(user, [&](auto& row) {
      row.user = user;
      row.payer = user;
      row.expiry = now + ttl_sec;
    });
  }

  ACTION close(name user) {
    require_auth(user);
    rows_t rows(get_self(), get_self().value);
    auto it = rows.find(user.value);
    check(it != rows.end(), "no row");
    // Erase refunds RAM to the payer stored by emplace when that payer still exists.
    rows.erase(it);
  }

  /**
   * Permissionless GC. Touches at most GC_HARD_CAP expired rows.
   * Returns how many were erased so the caller can decide to call again.
   */
  ACTION gc(uint32_t max_rows) {
    const uint32_t cap = ramhygiene::clamp_page(max_rows, GC_HARD_CAP);
    check(cap > 0, "page cap is zero");

    rows_t rows(get_self(), get_self().value);
    auto by_expiry = rows.get_index<"byexpiry"_n>();
    const uint32_t now = current_time_point().sec_since_epoch();

    uint32_t erased = 0;
    auto it = by_expiry.begin();
    while (it != by_expiry.end() && erased < cap) {
      if (!ramhygiene::is_expired(now, it->expiry)) break;
      it = by_expiry.erase(it);
      ++erased;
    }
  }

private:
  TABLE row {
    name user;
    name payer;
    uint32_t expiry;

    uint64_t primary_key() const { return user.value; }
    uint64_t by_expiry() const { return expiry; }
  };

  using rows_t = multi_index<
    "rows"_n,
    row,
    indexed_by<"byexpiry"_n, const_mem_fun<row, uint64_t, &row::by_expiry>>
  >;
};
