#ifndef CIPHERAGORA_RESEARCH_LIFECYCLE_HPP
#define CIPHERAGORA_RESEARCH_LIFECYCLE_HPP

// Standalone C++17 research model. NOT Bitcoin Core consensus or cryptography.
// A verified ID stands for an assumed successful signature verification.
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace research {
using Height = std::int64_t;
using Amount = std::int64_t;
using Names = std::vector<std::string>;
constexpr Amount COIN = 100'000'000;
constexpr Amount MAX_MONEY = 21'000'000 * COIN;
constexpr Height HALVING_INTERVAL = 210'000;

enum class Kind { Signature, Pow };
enum class Status { Eligible, Restricted, PermanentlyLocked };
inline bool valid_kind(Kind k) { return k == Kind::Signature || k == Kind::Pow; }
inline void check_height(Height h) {
    if (h < 0) throw std::invalid_argument("negative height");
}
inline bool contains(const Names& names, const std::string& name) {
    return std::find(names.begin(), names.end(), name) != names.end();
}
inline bool unique(const Names& names) {
    return std::set<std::string>(names.begin(), names.end()).size() == names.size();
}
inline Amount add_money(Amount a, Amount b) {
    if (a < 0 || b < 0 || a > MAX_MONEY || b > MAX_MONEY - a)
        throw std::invalid_argument("amount out of range");
    return a + b;
}

struct Algorithm {
    const Kind kind;
    const std::string name;
    const Height start;
    const std::optional<Height> retire;
    const bool permanent;
    Algorithm(Kind k, std::string n, Height s,
              std::optional<Height> r = std::nullopt, bool p = false)
        : kind(k), name(std::move(n)), start(s), retire(r), permanent(p) {
        if (!valid_kind(kind) || name.empty() || start < 0 ||
            (retire && *retire <= start) || (permanent && !retire))
            throw std::invalid_argument("invalid algorithm schedule");
    }
    bool active(Height h) const {
        return h >= start && (!retire || h < *retire);
    }
};

struct Output {
    const Amount value;
    const Names schemes;
    const std::size_t threshold;
    Output(Amount v, Names s, std::size_t k = 1)
        : value(v), schemes(std::move(s)), threshold(k) {
        if (value <= 0 || value > MAX_MONEY || !unique(schemes) ||
            threshold == 0 || threshold > schemes.size() || contains(schemes, ""))
            throw std::invalid_argument("invalid output policy");
    }
};

struct Supply {
    Amount eligible = 0;
    Amount restricted = 0;
    Amount permanently_locked = 0;
    Amount total() const {
        return add_money(add_money(eligible, restricted), permanently_locked);
    }
};

class Schedule {
    const std::vector<Algorithm> algorithms_;
public:
    explicit Schedule(std::vector<Algorithm> algorithms)
        : algorithms_(std::move(algorithms)) {
        std::set<std::pair<Kind, std::string>> ids;
        for (const auto& a : algorithms_)
            if (!ids.emplace(a.kind, a.name).second)
                throw std::invalid_argument("duplicate algorithm identity");
    }
    const Algorithm& lookup(Kind kind, const std::string& name) const {
        for (const auto& a : algorithms_)
            if (a.kind == kind && a.name == name) return a;
        throw std::invalid_argument("unknown algorithm");
    }
    Names active(Kind kind, Height h) const {
        check_height(h);
        if (!valid_kind(kind)) throw std::invalid_argument("invalid namespace");
        Names names;
        for (const auto& a : algorithms_)
            if (a.kind == kind && a.active(h)) names.push_back(a.name);
        std::sort(names.begin(), names.end());
        return names;
    }
    Status classify(const Output& out, Height h) const {
        check_height(h);
        std::size_t active_count = 0, possible_count = 0;
        for (const auto& name : out.schemes) {
            const auto& a = lookup(Kind::Signature, name);
            if (a.start > h) throw std::invalid_argument("unactivated output scheme");
            if (a.active(h)) ++active_count;
            // Permanent only under the fixed assumed rules and output policy.
            if (!(a.permanent && a.retire && h >= *a.retire)) ++possible_count;
        }
        if (active_count >= out.threshold) return Status::Eligible;
        return possible_count < out.threshold ? Status::PermanentlyLocked : Status::Restricted;
    }
    bool authorizes(const Output& out, const Names& verified, Height h) const {
        if (classify(out, h) != Status::Eligible || !unique(verified) ||
            verified.size() < out.threshold) return false;
        const auto names = active(Kind::Signature, h);
        for (const auto& id : verified)
            if (!contains(out.schemes, id) || !contains(names, id)) return false;
        return true;
    }
    Output migrate(const Output& out, const Names& verified, Names target,
                   std::size_t threshold, Height h) const {
        if (!authorizes(out, verified, h))
            throw std::invalid_argument("migration lacks original authorization");
        Output next(out.value, std::move(target), threshold);
        const auto names = active(Kind::Signature, h);
        for (const auto& id : next.schemes)
            if (!contains(names, id)) throw std::invalid_argument("inactive target");
        return next; // Fees omitted. No new issuance or reassignment.
    }
    bool accepts_pow_id(const std::string& name, Height h) const {
        // ID eligibility only: no proof verification or chain selection.
        return contains(active(Kind::Pow, h), name);
    }
    Supply supply(const std::vector<Output>& outputs, Height h) const {
        check_height(h);
        Supply result;
        for (const auto& out : outputs) {
            switch (classify(out, h)) {
            case Status::Eligible: result.eligible = add_money(result.eligible, out.value); break;
            case Status::Restricted: result.restricted = add_money(result.restricted, out.value); break;
            case Status::PermanentlyLocked:
                result.permanently_locked = add_money(result.permanently_locked, out.value); break;
            }
            (void)result.total();
        }
        return result;
    }
};

inline Amount subsidy(Height h) {
    if (h < 1) throw std::invalid_argument("height must be positive");
    const auto halvings = h / HALVING_INTERVAL;
    return halvings >= 64 ? 0 : (50 * COIN) >> halvings;
}

// Full hypothetical subsidies for accepted blocks, grouped by halving epoch.
// Excludes genesis, fees, underclaimed subsidies, and actual UTXO state.
inline Amount interval_issuance(Height start, Height blocks) {
    check_height(start);
    check_height(blocks);
    if (blocks > std::numeric_limits<Height>::max() - start)
        throw std::invalid_argument("height overflow");
    Amount total = 0;
    while (blocks > 0) {
        const Height next = start + 1;
        const Amount reward = subsidy(next);
        if (reward == 0) break;
        const Height count = std::min(blocks, HALVING_INTERVAL - next % HALVING_INTERVAL);
        total = add_money(total, reward * count); // At most one halving epoch.
        start += count;
        blocks -= count;
    }
    return total;
}

inline Schedule example_schedule() {
    return Schedule({{Kind::Signature, "A", 0, 30, true},
                     {Kind::Signature, "B", 10}, {Kind::Signature, "C", 20},
                     {Kind::Pow, "A", 0, 30, true},
                     {Kind::Pow, "B", 10}, {Kind::Pow, "C", 20}});
}
} // namespace research
#endif
