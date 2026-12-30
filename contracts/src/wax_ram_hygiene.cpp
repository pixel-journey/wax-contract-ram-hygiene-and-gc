#include <eosio/eosio.hpp>
#include <eosio/system.hpp>
#include <string>

using namespace eosio;

/**
 * Educational RAM Hygiene & Paginated Garbage Collection Contract for WAX / Antelope.
 *
 * Teaches:
 * - User-paid RAM: openrow() and putentry() bill the user's RAM quota, never the contract's
 * - Immediate RAM reclamation: closerow() lets users reclaim 100% of their row RAM
 * - Secondary index on expires_sec (byexpiry) so expired rows are sorted at the front of the index
 * - Bounded-CPU permissionless garbage collection: gcbatch(max_rows) erases up to 50 expired rows
 *   per transaction without hitting the 30ms CPU execution limit
 *
 * Educational example — not deployed on mainnet and not audited.
 */
CONTRACT wax_ram_hygiene : public contract {
public:
    using contract::contract;

    static constexpr uint32_t MAX_GC_BATCH = 50;
    static constexpr size_t MAX_VALUE_BYTES = 128;

    struct [[eosio::table]] entry_row {
        uint64_t id = 0;
        name owner;
        std::string value;
        uint32_t expires_sec = 0;

        uint64_t primary_key() const { return id; }
        uint64_t by_expiry() const { return static_cast<uint64_t>(expires_sec); }
        uint64_t by_owner() const { return owner.value; }
    };

    using entries_table = multi_index<
        "entries"_n,
        entry_row,
        indexed_by<"byexpiry"_n, const_mem_fun<entry_row, uint64_t, &entry_row::by_expiry>>,
        indexed_by<"byowner"_n, const_mem_fun<entry_row, uint64_t, &entry_row::by_owner>>
    >;

    // User pays RAM for their own bounded-size row with an explicit TTL.
    [[eosio::action]]
    uint64_t putentry(const name& owner, const std::string& value, uint32_t ttl_sec) {
        require_auth(owner);
        check(!value.empty() && value.size() <= MAX_VALUE_BYTES, "value must be 1..128 bytes");
        check(ttl_sec >= 60 && ttl_sec <= 86400 * 30, "ttl_sec must be 60s..30d");

        entries_table tbl(get_self(), get_self().value);
        const uint64_t id = tbl.available_primary_key();
        const uint32_t now = current_time_point().sec_since_epoch();

        tbl.emplace(owner, [&](auto& r) {
            r.id = id;
            r.owner = owner;
            r.value = value;
            r.expires_sec = now + ttl_sec;
        });
        return id;
    }

    // Owner immediately deletes their row and reclaims their RAM.
    [[eosio::action]]
    void closerow(uint64_t id) {
        entries_table tbl(get_self(), get_self().value);
        auto it = tbl.find(id);
        check(it != tbl.end(), "entry not found");
        require_auth(it->owner);
        tbl.erase(it);
    }

    // Permissionless bounded-CPU garbage collection of expired rows using the byexpiry index.
    [[eosio::action]]
    uint32_t gcbatch(uint32_t max_rows) {
        check(max_rows >= 1 && max_rows <= MAX_GC_BATCH, "max_rows must be 1..50");

        entries_table tbl(get_self(), get_self().value);
        auto idx = tbl.get_index<"byexpiry"_n>();
        const uint64_t now = static_cast<uint64_t>(current_time_point().sec_since_epoch());

        uint32_t erased = 0;
        auto it = idx.begin();
        while (it != idx.end() && it->by_expiry() <= now && erased < max_rows) {
            it = idx.erase(it); // Reclaims RAM back to the original ram_payer (owner)
            ++erased;
        }
        check(erased > 0, "no expired rows to collect");
        return erased;
    }
};
