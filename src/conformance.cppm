// openferry.conformance: what an implementation of openferry makes of the vectors of the specification (SPEC.md §11).
export module openferry.conformance;

import std;
import openferry;

export namespace openferry::conformance {

template <class T>
using Result = std::expected<T, Fault>;
using Names  = std::vector<std::string>;

// What a card says of reaching its subject (§3).
struct Reach {
    std::string key;      // what a letter is sealed with; empty where that has ended
    Names       inbox;
    Names       at;       // `<host>:<port>`, of those that are reached by TCP
};
struct Known {
    std::string  name;
    std::int64_t silent { 0 };      // for how long, of the time in which the node was there
    bool         keeps { false };    // it is never forgotten
};
struct Way {
    std::string self;     // the node that asks
    std::string home;     // the receiver's own node; empty: not known
    Names       inbox;
    Names       own;      // of one's own domain, those that take letters for those outside
};

// What a person carries from one node to the other (§10.6).
struct Carried {
    std::string  node;
    Names        at;
    std::string  secret;    // hexadecimal digits
    std::int64_t until { 0 };
};

class Implementation {
public:
    virtual ~Implementation() = default;
    // The name a letter is to, by its line (§4.1).
    virtual Result<std::string> letter(std::string_view line, std::int64_t now) = 0;
    // `body`: of a card that is good.
    virtual Result<Reach> card(std::string_view body, std::int64_t now) = 0;
    // The name of the node at the other end: by the first line of its statement of kind `path`, which is good, and the key
    // the handshake proved.
    virtual Result<std::string> path(std::string_view line, std::string_view key, std::int64_t now) = 0;
    virtual Names way(const Way& of) = 0;
    // Those a node forgets that keeps `most`.
    virtual Names forgets(std::span<const Known> known, std::size_t most) = 0;
    // What a node says to all of a link, and what one hears of it (§10); nothing: it is none of the domain's.
    virtual std::string says(std::span<const unsigned char, 32> secret, LinkSaid what, std::span<const unsigned char, 8> random) = 0;
    virtual std::optional<LinkSaid> hears(std::span<const unsigned char, 32> secret, std::string_view datagram) = 0;
    // The port of one that pairs; nothing: it says no such thing.
    virtual std::optional<std::uint16_t> pairs(std::string_view datagram) = 0;
    // What both show, by the names and the numbers of the two (§10.7); and what whoever read a line shows to the one that made it (§10.11).
    virtual std::string digits(std::string_view one, std::string_view its, std::string_view other, std::string_view others) = 0;
    virtual std::string by(std::span<const unsigned char, 16> secret, std::string_view opens, std::string_view made) = 0;
    virtual Result<Carried> line(std::string_view text, std::int64_t now) = 0;
    // Whose owner is that of both (§10.8).
    virtual Stays stays(const Pairs& one, const Pairs& other) = 0;
    // As whom a node is let in that says for whom it comes (§5.6).
    virtual Seat seat(const Host& at, std::string_view node, std::string_view as) = 0;
    // Of the secret `which` names (§5.8), in the order of `openferry::secrets`, and 6: that after a key update of `opens then`: the key, the start
    // of the nonces and the key of the headers, one after another; and with 7 the secret of the connection's checks, its 32 bytes alone. `said`: the
    // connection's first name, for the first level; `made`: by X25519.
    virtual std::string keys(int which, std::string_view said, std::string_view made) = 0;
    // The token of a path (§5.11).
    virtual std::string token(std::span<const unsigned char, 32> shared, std::span<const unsigned char, 32> hash) = 0;
    // What is answered to a datagram from `from` (§5.9, §5.10), by a node that knows no secret or this one; empty: nothing.
    virtual std::string stun(std::string_view datagram, std::string_view from, std::string_view secret) = 0;
};

struct Report {
    int                      held { 0 };
    std::vector<std::string> failed;

    bool ok() const { return failed.empty(); }
};

Report check(Implementation& it);

}  // namespace openferry::conformance

module :private;

import openferry.vectors;

namespace openferry::conformance {

namespace {

std::vector<std::string> parts_of(std::string_view text, char between = ' ') {
    std::vector<std::string> out;
    while (!text.empty()) {
        const auto at = text.find(between);
        out.emplace_back(text.substr(0, at));
        text.remove_prefix(at == text.npos ? text.size() : at + 1);
    }
    return out;
}

std::string joined(const Names& names) { return names | std::views::join_with(' ') | std::ranges::to<std::string>(); }

std::string bytes_of(std::string_view hex) {
    std::string out(hex.size() / 2, '\0');
    for (std::size_t i = 0; i < out.size(); ++i) {
        unsigned value = 0;
        std::from_chars(hex.data() + 2 * i, hex.data() + 2 * i + 2, value, 16);
        out[i] = static_cast<char>(value);
    }
    return out;
}
template <std::size_t N>
std::array<unsigned char, N> bytes(std::string_view hex) {
    std::array<unsigned char, N> out {};
    std::ranges::copy(bytes_of(hex) | std::views::take(N), out.begin());
    return out;
}
std::string hex_of(std::string_view bytes) {
    std::string out;
    for (const unsigned char c : bytes) out += std::format("{:02x}", c);
    return out;
}

std::string told(Fault f) { return std::format("!{}", name_of(f)); }
std::string told(const Result<std::string>& result) { return result ? *result : told(result.error()); }

std::string answer(Implementation& it, const Vector& v) {
    if (v.what == "letter") return told(it.letter(v.text, v.now));
    if (v.what == "path") return told(it.path(v.text, v.key, v.now));
    if (v.what == "card") {
        const auto r = it.card(v.text, v.now);
        return r ? std::format("{}|{}|{}", r->key, joined(r->inbox), joined(r->at)) : told(r.error());
    }
    if (v.what == "way") {
        // `self|home|inbox|own`
        const auto of = parts_of(v.text, '|');
        const auto at = [&](std::size_t i) { return i < of.size() ? of[i] : std::string{}; };
        return joined(it.way({.self = at(0), .home = at(1), .inbox = parts_of(at(2)), .own = parts_of(at(3))}));
    }
    if (v.what == "forgets") {
        // A line for each: `<name> <silent> <keeps>`.
        std::vector<Known> known;
        for (const auto& line : parts_of(v.text, '\n')) {
            const auto of = parts_of(line);
            known.push_back({.name = of.at(0), .silent = 0, .keeps = of.at(2) == "1"});
            std::from_chars(of[1].data(), of[1].data() + of[1].size(), known.back().silent);
        }
        auto gone = it.forgets(known, static_cast<std::size_t>(v.now));
        std::ranges::sort(gone);
        return joined(gone);
    }
    if (v.what == "digits" || v.what == "by" || v.what == "stays") {
        const auto of = parts_of(v.text);
        if (v.what == "digits") return it.digits(of.at(0), of.at(1), of.at(2), of.at(3));
        if (v.what == "by") return it.by(bytes<16>(v.key), of.at(0), of.at(1));
        // Of each its name, whether it adds and joins, and for how long it has been pairing.
        const auto is = [&](std::size_t i) {
            Pairs out {.node = of.at(i), .adds = of.at(i + 1) == "1", .joins = of.at(i + 2) == "1"};
            std::int64_t since = 0;
            std::from_chars(of.at(i + 3).data(), of.at(i + 3).data() + of.at(i + 3).size(), since);
            out.since = milliseconds{since};
            return out;
        };
        constexpr std::string_view names[] = {"one", "other", "neither"};
        return std::string{names[std::to_underlying(it.stays(is(0), is(4)))]};
    }
    if (v.what == "keys") return hex_of(it.keys(static_cast<int>(v.now), bytes_of(v.text), bytes_of(v.key)));
    if (v.what == "token") return hex_of(it.token(bytes<32>(v.key), bytes<32>(v.text)));
    if (v.what == "stun") {
        const auto of   = parts_of(v.text);
        const auto back = it.stun(bytes_of(of.at(0)), of.at(1), v.key);
        return back.empty() ? "nobody" : hex_of(back);
    }
    if (v.what == "seat") {
        // `self|nodes|admin|lets|keeps|node|as`
        const auto of    = parts_of(v.text, '|');
        const auto nodes = parts_of(of.at(1));
        constexpr std::string_view names[] = {"none", "owner", "admin", "guest"};
        return std::string{names[std::to_underlying(it.seat({.self = of[0], .nodes = nodes, .admin = of.at(2), .lets = of.at(3) == "1", .keeps = of.at(4) == "1"}, of.at(5), of.size() > 6 ? of[6] : std::string{}))]};
    }
    if (v.what == "line") {
        const auto r = it.line(v.text, v.now);
        return r ? std::format("{}|{}|{}|{}", r->node, joined(r->at), r->secret, r->until) : told(r.error());
    }
    if (v.what == "pairs") {
        const auto port = it.pairs(bytes_of(v.text));
        return port ? std::to_string(*port) : "nobody";
    }
    // One that asks has 65,536 more than its port, and `?` after it.
    if (v.what == "says") return hex_of(it.says(bytes<32>(v.key), {.port = static_cast<std::uint16_t>(v.now & 65535), .asks = v.now > 65535}, bytes<8>(v.text)));
    const auto said = it.hears(bytes<32>(v.key), bytes_of(v.text));
    return said ? std::format("{}{}", said->port, said->asks ? "?" : "") : "nobody";
}

}  // namespace

Report check(Implementation& it) {
    Report out;
    for (const auto& v : vectors) {
        if (const auto came = answer(it, v); came == v.expected) ++out.held;
        else out.failed.push_back(std::format("{}: `{}` was to come of it, and `{}` did", v.id, v.expected.substr(0, 160), came.substr(0, 160)));
    }
    return out;
}

}  // namespace openferry::conformance
