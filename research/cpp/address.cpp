// Research only: non-Bitcoin address codec. Never fund these strings.
#include "lifecycle.hpp"
#include <openssl/evp.h>
#include <array>
#include <iostream>
#include <string_view>

namespace demo {
using Bytes = std::vector<std::uint8_t>;
using Commitment = std::array<std::uint8_t, 32>;
constexpr std::string_view HRP = "bcdemo";
constexpr std::string_view ALPHABET = "qpzry9x8gf2tvdw0s3jn54khce6mua7l";
constexpr std::uint32_t BECH32M = 0x2bc830a3;
constexpr std::uint8_t FORMAT = 1; // Toy format tag, NOT a witness version.

std::uint32_t polymod(std::string_view hrp, const Bytes& data) {
    constexpr std::uint32_t gen[]{0x3b6a57b2, 0x26508e6d, 0x1ea119fa, 0x3d4233dd, 0x2a1462b3};
    std::uint32_t chk = 1;
    const auto step = [&](std::uint8_t v) {
        const auto top = chk >> 25;
        chk = ((chk & 0x1ffffff) << 5) ^ v;
        for (unsigned i = 0; i < 5; ++i) if ((top >> i) & 1U) chk ^= gen[i];
    };
    for (unsigned char c : hrp) step(c >> 5);
    step(0);
    for (unsigned char c : hrp) step(c & 31);
    for (auto v : data) step(v);
    return chk;
}

Bytes symbols(std::string_view text) {
    Bytes data;
    for (char c : text) {
        const auto pos = ALPHABET.find(c);
        if (pos == std::string_view::npos) throw std::invalid_argument("invalid lowercase symbol");
        data.push_back(static_cast<std::uint8_t>(pos));
    }
    return data;
}

std::string encode_symbols(std::string_view hrp, Bytes data) {
    for (auto v : data) if (v >= 32) throw std::invalid_argument("invalid symbol value");
    data.resize(data.size() + 6, 0);
    const auto check = polymod(hrp, data) ^ BECH32M;
    for (unsigned i = 0; i < 6; ++i)
        data[data.size() - 6 + i] = static_cast<std::uint8_t>((check >> (5 * (5 - i))) & 31);
    std::string out(hrp);
    out += '1';
    for (auto v : data) out += ALPHABET[v];
    return out;
}

Bytes payload(const Commitment& c) {
    Bytes data{FORMAT};
    std::uint32_t acc = 0;
    unsigned bits = 0;
    for (auto b : c) {
        acc = (acc << 8) | b;
        bits += 8;
        while (bits >= 5) {
            bits -= 5;
            data.push_back(static_cast<std::uint8_t>((acc >> bits) & 31));
        }
    }
    if (bits) data.push_back(static_cast<std::uint8_t>((acc << (5 - bits)) & 31));
    return data;
}

std::string encode(const Commitment& c) { return encode_symbols(HRP, payload(c)); }

Commitment decode(std::string_view addr) {
    const std::string prefix = std::string(HRP) + '1';
    if (addr.size() != prefix.size() + 1 + 52 + 6 || addr.substr(0, prefix.size()) != prefix)
        throw std::invalid_argument("wrong demo network or length");
    auto data = symbols(addr.substr(prefix.size()));
    if (polymod(HRP, data) != BECH32M || data.front() != FORMAT)
        throw std::invalid_argument("checksum or unsupported format");
    data.resize(data.size() - 6);
    Commitment c{};
    std::uint32_t acc = 0;
    unsigned bits = 0;
    std::size_t n = 0;
    for (std::size_t i = 1; i < data.size(); ++i) {
        acc = (acc << 5) | data[i];
        bits += 5;
        if (bits >= 8) {
            bits -= 8;
            if (n >= c.size()) throw std::invalid_argument("oversized payload");
            c[n++] = static_cast<std::uint8_t>((acc >> bits) & 255);
        }
    }
    if (n != c.size() || bits != 4 || (acc & 15) != 0)
        throw std::invalid_argument("noncanonical padding");
    return c;
}

Commitment sha256(const Bytes& bytes) {
    Commitment result{};
    unsigned size = 0;
    if (EVP_Digest(bytes.data(), bytes.size(), result.data(), &size, EVP_sha256(), nullptr) != 1 || size != result.size())
        throw std::runtime_error("SHA-256 failed");
    return result;
}

// Single-scheme policy fixture. Key bytes are opaque; no key/signature validation.
struct Policy { std::string scheme; Bytes key; };
Commitment commit(const Policy& p) {
    if (p.scheme.empty() || p.scheme.size() > 32 || p.key.empty() || p.key.size() > 8192)
        throw std::invalid_argument("invalid policy size");
    for (char c : p.scheme)
        if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-'))
            throw std::invalid_argument("noncanonical scheme ID");
    constexpr std::string_view domain = "CipherAgora-address-demo-v1";
    Bytes bytes(domain.begin(), domain.end());
    bytes.push_back(0);
    bytes.push_back(FORMAT);
    const auto length = [&](std::size_t n) {
        bytes.push_back(static_cast<std::uint8_t>(n >> 8));
        bytes.push_back(static_cast<std::uint8_t>(n & 255));
    };
    length(p.scheme.size());
    bytes.insert(bytes.end(), p.scheme.begin(), p.scheme.end());
    length(p.key.size());
    bytes.insert(bytes.end(), p.key.begin(), p.key.end());
    return sha256(bytes);
}

bool active_policy(const research::Schedule& s, const Policy& p, research::Height h) {
    return research::contains(s.active(research::Kind::Signature, h), p.scheme);
}
std::string create(const research::Schedule& s, const Policy& p, research::Height h) {
    if (!active_policy(s, p, h)) throw std::invalid_argument("inactive signature scheme");
    return encode(commit(p));
}
bool matches_active_policy(const research::Schedule& s, std::string_view addr, const Policy& p, research::Height h) {
    // Requires supplied policy preimage. Decoding alone cannot determine scheme.
    return decode(addr) == commit(p) && active_policy(s, p, h);
}

void require(bool condition, const char* why) {
    if (!condition) throw std::runtime_error(why);
}
template<class F> void rejects(F f) {
    try { f(); } catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("expected rejection");
}
void tests() {
    const auto s = research::example_schedule();
    const Policy a{"A", {1, 2, 3}}, b{"B", {1, 2, 3}}, c{"C", {4, 5, 6}};
    int passed = 0;
    const auto test = [&](const char* name, auto f) { f(); ++passed; std::cout << "PASS " << name << '\n'; };
    test("BIP350 checksum reference", [] {
        require(polymod("a", symbols("lqfn3a")) == BECH32M, "Bech32m vector");
        require(encode_symbols("a", {}) == "a1lqfn3a", "reference encoding");
    });
    test("SHA256 reference", [] {
        const Commitment expected{0xba,0x78,0x16,0xbf,0x8f,0x01,0xcf,0xea,0x41,0x41,0x40,0xde,0x5d,0xae,0x22,0x23,
                                  0xb0,0x03,0x61,0xa3,0x96,0x17,0x7a,0x9c,0xb4,0x10,0xff,0x61,0xf2,0x00,0x15,0xad};
        require(sha256({'a','b','c'}) == expected, "digest vector");
    });
    test("uniform format, separate policies", [&] {
        const auto x = create(s,a,20), y = create(s,b,20), z = create(s,c,20);
        require(x.substr(0,8)=="bcdemo1p" && y.substr(0,8)==x.substr(0,8) && z.substr(0,8)==x.substr(0,8), "prefix");
        require(x.size()==66 && y.size()==x.size() && z.size()==x.size(), "length");
        require(x!=y && x!=z && y!=z, "distinct commitments in example");
        require(decode(x)==commit(a) && decode(y)==commit(b) && decode(z)==commit(c), "roundtrip");
        require(!matches_active_policy(s,x,b,20), "policy substitution");
    });
    test("activation and retirement", [&] {
        rejects([&]{ create(s,b,9); });
        rejects([&]{ create(s,Policy{"UNKNOWN",{1}},20); });
        const auto x = create(s,a,29);
        rejects([&]{ create(s,a,30); });
        require(decode(x)==commit(a), "historical syntax remains valid");
        require(!matches_active_policy(s,x,a,30) && matches_active_policy(s,x,a,29), "retirement boundary");
        require(matches_active_policy(s,create(s,b,30),b,30), "active alternative");
    });
    test("reject invalid checksum, prefix, format, padding", [&] {
        auto x = create(s,a,20); x.back() = x.back()=='q'?'p':'q'; rejects([&]{ decode(x); });
        rejects([&]{ decode(encode_symbols("bc",payload(commit(a)))); });
        auto d = payload(commit(a)); d.front()=2; rejects([&]{ decode(encode_symbols(HRP,d)); });
        d=payload(commit(a)); d.back() |= 1; rejects([&]{ decode(encode_symbols(HRP,d)); });
        x=create(s,a,20); x[8]='Q'; rejects([&]{ decode(x); });
        rejects([&]{ decode(create(s,a,20)+"q"); });
    });
    test("canonical policy and distinct key binding", [&] {
        rejects([]{ commit(Policy{"a",{1}}); }); rejects([]{ commit(Policy{"A",{}}); });
        rejects([]{ commit(Policy{"A",Bytes(8193,0)}); });
        require(commit(a)!=commit(Policy{"A",{1,2,4}}), "key binding");
        require(commit(a)!=commit(b), "scheme binding");
    });
    std::cout << passed << "/6 address test groups passed\n";
}
} // namespace demo

int main(int argc, char** argv) {
    try {
        if (argc==2 && std::string_view(argv[1])=="--test") demo::tests();
        else if (argc==1) {
            std::cout << "DEMO ONLY - NOT BITCOIN PAYMENT ADDRESSES\n";
            const auto s=research::example_schedule();
            for (const auto& name : s.active(research::Kind::Signature,20))
                std::cout << name << ": " << demo::create(s,demo::Policy{name,{1,2,3}},20) << '\n';
        } else return 2;
    } catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
    return 0;
}
