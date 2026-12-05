#include "lifecycle.hpp"
#include <iostream>
#include <string>

using namespace research;

void require(bool condition, const char* description) {
    if (!condition) throw std::runtime_error(description);
}
template<class F> void rejects(F action) {
    try { action(); } catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("expected rejection");
}

void tests() {
    const auto s = example_schedule();
    int passed = 0;
    const auto test = [&](const char* name, auto body) {
        body(); ++passed; std::cout << "PASS " << name << '\n';
    };
    test("activation, coexistence, retirement, historical context", [&] {
        for (auto k : {Kind::Signature, Kind::Pow}) {
            require(s.active(k, 9) == Names{"A"}, "before activation");
            require(s.active(k, 10) == Names{"A", "B"}, "activate B");
            require(s.active(k, 20) == Names{"A", "B", "C"}, "activate C");
            require(s.active(k, 30) == Names{"B", "C"}, "retire A");
            require(s.active(k, 29) == Names{"A", "B", "C"}, "historical context");
        }
    });
    test("unknown and duplicate identifiers", [&] {
        rejects([&] { s.classify(Output(1, {"unknown"}), 20); });
        rejects([] { Schedule({{Kind::Signature, "A", 0}, {Kind::Signature, "A", 1}}); });
        require(!s.accepts_pow_id("unknown", 20), "unknown work ID");
        require(!s.authorizes(Output(1, {"A", "B"}, 2), {"A", "A"}, 20), "duplicate verification");
        rejects([&] { s.classify(Output(1, {"C"}), 19); });
    });
    test("migration requires original authorization and active target", [&] {
        const Output out(10, {"A"});
        require(s.migrate(out, {"A"}, {"B"}, 1, 20).value == 10, "value preserved");
        rejects([&] { s.migrate(out, {"B"}, {"B"}, 1, 20); });
        rejects([&] { s.migrate(out, {"A"}, {"C"}, 1, 10); });
        rejects([&] { s.migrate(out, {"A"}, {"B"}, 1, 30); });
    });
    test("threshold policy and permanent lock", [&] {
        require(s.classify(Output(1, {"A", "B"}), 30) == Status::Eligible, "1-of-2");
        require(s.classify(Output(1, {"A", "B"}, 2), 30) == Status::PermanentlyLocked, "2-of-2");
        require(!s.authorizes(Output(1, {"A", "B"}), {"A"}, 30), "retired ID");
        require(s.authorizes(Output(1, {"A", "B"}), {"B"}, 30), "active alternative");
    });
    test("restriction is not permanent loss", [] {
        const Schedule t({{Kind::Signature, "A", 0, 10}});
        const auto v = t.supply({Output(50, {"A"})}, 10);
        require(v.eligible == 0 && v.restricted == 50 && v.permanently_locked == 0, "restriction");
    });
    test("conditional stock contraction and accounting", [&] {
        const auto migrated = s.migrate(Output(700 * COIN, {"A"}), {"A"}, {"B"}, 1, 20);
        const std::vector<Output> outputs{migrated, Output(200 * COIN, {"A"}), Output(100 * COIN, {"A", "B"})};
        const auto before = s.supply(outputs, 29), after = s.supply(outputs, 30);
        require(before.eligible == 1000 * COIN && after.eligible == 800 * COIN, "eligible supply");
        require(after.permanently_locked == 200 * COIN && before.total() == after.total(), "conservation");
        require(s.supply(outputs, 29).eligible == before.eligible, "historical query");
    });
    test("PoW retirement alone cannot lock existing outputs", [] {
        const Schedule t({{Kind::Signature, "A", 0}, {Kind::Pow, "A", 0, 10, true}, {Kind::Pow, "B", 5}});
        const std::vector<Output> outputs{Output(100, {"A"})};
        require(t.accepts_pow_id("A", 9) && !t.accepts_pow_id("A", 10) && t.accepts_pow_id("B", 10), "work IDs");
        require(t.supply(outputs, 9).eligible == t.supply(outputs, 10).eligible, "stock unaffected");
    });
    test("height-based subsidy and issuance scenarios", [] {
        require(subsidy(839999) == 625000000 && subsidy(840000) == 312500000, "halving");
        require(interval_issuance(840000, 144) == 450 * COIN, "144 blocks");
        require(interval_issuance(840000, 72) == 225 * COIN, "72 blocks");
        require(interval_issuance(839998, 2) == 937500000, "across halving");
        require(interval_issuance(840000, 0) == 0 && subsidy(64 * HALVING_INTERVAL) == 0, "zero cases");
    });
    test("invalid inputs and bounded arithmetic", [&] {
        rejects([] { Algorithm(Kind::Signature, "A", 10, 10); });
        rejects([] { Algorithm(Kind::Pow, "A", 0, std::nullopt, true); });
        rejects([] { Output(0, {"A"}); });
        rejects([] { Output(1, {"A", "A"}); });
        rejects([] { Output(1, {"A"}, 2); });
        rejects([&] { s.supply({Output(MAX_MONEY, {"A"}), Output(1, {"A"})}, 0); });
        rejects([&] { s.active(Kind::Signature, -1); });
        rejects([] { interval_issuance(std::numeric_limits<Height>::max(), 1); });
        require(interval_issuance(0, std::numeric_limits<Height>::max()) < MAX_MONEY, "bounded total issuance");
    });
    std::cout << passed << "/9 test groups passed\n";
}

void demo() {
    const auto s = example_schedule();
    std::cout << "Illustrative only: assumed adopted schedules; no real signatures or PoW.\n";
    for (Height h : {0, 10, 20, 30}) {
        std::cout << "Height " << h << " signatures:";
        for (const auto& n : s.active(Kind::Signature, h)) std::cout << ' ' << n;
        std::cout << " | PoW IDs:";
        for (const auto& n : s.active(Kind::Pow, h)) std::cout << ' ' << n;
        std::cout << '\n';
    }
    const auto migrated = s.migrate(Output(700 * COIN, {"A"}), {"A"}, {"B"}, 1, 20);
    const std::vector<Output> outputs{migrated, Output(200 * COIN, {"A"}), Output(100 * COIN, {"A", "B"})};
    for (Height h : {29, 30}) {
        const auto v = s.supply(outputs, h);
        std::cout << "Height " << h << ": eligible=" << v.eligible / COIN
                  << " BTC, restricted=" << v.restricted / COIN
                  << " BTC, permanently locked=" << v.permanently_locked / COIN << " BTC\n";
    }
    std::cout << "Conditional stock contraction: 20% (hypothetical, not a price prediction).\n";
    std::cout << "144 vs 72 accepted blocks: " << interval_issuance(840000, 144) / COIN
              << " vs " << interval_issuance(840000, 72) / COIN << " BTC issuance.\n";
    std::cout << "PoW retirement alone does not lock existing BTC; block counts are inputs.\n";
}

int main(int argc, char** argv) {
    try {
        if (argc == 1) demo();
        else if (argc == 2 && std::string(argv[1]) == "--test") tests();
        else { std::cerr << "Usage: lifecycle [--test]\n"; return 2; }
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
    return 0;
}
