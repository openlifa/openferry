// openferry: how what one says gets to somebody whose name one knows (SPEC.md): the words and the bounds, as declarations.
// Sealing, connecting and keeping are an implementation's; `openferry.conformance` holds it to the specification.
export module openferry;

import std;

export namespace openferry {

using std::chrono::milliseconds;

// The version of SPEC.md these declarations are, as a letter's `v` names it.
inline constexpr std::string_view version = "0.1";

// Whom a node takes letters for (§2.2).
enum class TakesFor : std::uint8_t { none, domain, related, known };
inline constexpr std::string_view takes_for[] = {"none", "domain", "related", "known"};
constexpr std::string_view name_of(TakesFor t) { return takes_for[std::to_underlying(t)]; }

// The kinds of openself's statements this document defines (§2.3, §5.2, §6.2).
namespace kind {
inline constexpr std::string_view domain = "domain", path = "path", takes = "takes";
}

// A letter (§4.1).
inline constexpr std::size_t  largest = 262144;
inline constexpr milliseconds kept    = std::chrono::days{14};

// A path (§5): what the handshake is, and what the first line says it is for.
inline constexpr std::string_view handshake = "Noise_XX_25519_ChaChaPoly_SHA256", prologue = "openferry/0.1";
inline constexpr milliseconds     proves    = std::chrono::days{1};    // a statement of kind `path`, at most
inline constexpr milliseconds     later     = milliseconds{250};       // another way is begun after one that says nothing (§5.7)
enum class For : std::uint8_t { letters, wait, relay, relayed, content, bus, pair, direct };
inline constexpr std::string_view fors[] = {"letters", "wait", "relay", "relayed", "content", "bus", "pair", "direct"};
constexpr std::string_view name_of(For f) { return fors[std::to_underlying(f)]; }
constexpr std::optional<For> path_for(std::string_view word) {
    const auto at = std::ranges::find(fors, word);
    return at == std::end(fors) ? std::nullopt : std::optional{static_cast<For>(at - std::begin(fors))};
}

// Datagrams (§5.8): the version of QUIC whose handshake is the one of that section; the labels of the secrets of its two directions at its three
// levels, of the parts of a secret, of the secret after a key update, and of that by which a connection asks another address.
inline constexpr std::uint32_t    datagrams = 0x4f46'5931;
inline constexpr std::string_view secrets[] = {"opens first", "answers first", "opens meeting", "answers meeting", "opens then", "answers then"};
inline constexpr std::string_view key_seals = "key", key_iv = "iv", key_head = "head", key_next = "next", key_asks = "asks";

// Direct ways between two nodes (§5.10): at most so many addresses of the other are tried, each so often, for so long.
inline constexpr std::size_t  addresses = 8;
inline constexpr int          checks    = 7;
inline constexpr milliseconds checking  = std::chrono::seconds{4};

// A path that goes on over another stream (§5.11): what the token of it is made with.
inline constexpr std::string_view move_word = "openferry move";

// Why a node does not do what it was asked over a path (§5.5, §6, §7.1).
namespace no {
inline constexpr std::string_view unknown = "unknown", nobody = "nobody", full = "full", size = "size", ended = "ended", key = "key", away = "away", clock = "clock";
}

// As whom a node that came by a path for the bus is let in (§5.6), by its word for whom it comes: none, for the owner; else the
// administrator of its system, or another agent there by its name.
inline constexpr std::string_view as_admin = "admin", as_agent = "agent:";
enum class Seat : std::uint8_t { none, owner, admin, guest };
struct Host {
    std::string_view             self;
    std::span<const std::string> nodes;              // of its domain
    std::string_view             admin;              // the node whose administrator looks after the others; empty: none does
    bool                         lets { false };     // the owner's other nodes do here what the owner may
    bool                         keeps { false };    // its own administrator alone looks after it
};
constexpr Seat seat(const Host& at, std::string_view node, std::string_view as) {
    if (node == at.self || !std::ranges::contains(at.nodes, node)) return Seat::none;
    if (as == as_admin && node == at.admin) return at.keeps ? Seat::none : Seat::admin;
    if (!at.lets || (!as.empty() && as != as_admin && (!as.starts_with(as_agent) || as.size() == as_agent.size()))) return Seat::none;
    return as.empty() ? Seat::owner : Seat::guest;
}

inline constexpr milliseconds alive = std::chrono::seconds{60}, gone = std::chrono::seconds{180};    // one that waits (§6.4)
inline constexpr int          turns = 2;                                                            // a question for a card (§6.3)

// Contacts and what is kept for others, where nothing else is said (§8.2, §8.4).
inline constexpr std::size_t  contacts = 1000, letters = 1000, room = std::size_t{64} << 20;
inline constexpr milliseconds silent   = std::chrono::days{90};

// To all of a link (§10.1).
inline constexpr std::uint16_t    link_port = 7412;
inline constexpr std::size_t      link_size = 48;
inline constexpr std::string_view link_word = "OFY1";
inline constexpr milliseconds     link_rest = std::chrono::minutes{1}, link_again = std::chrono::seconds{1};    // by itself; at all
inline constexpr std::size_t      link_tries = 10;    // paths in a minute to those that cannot be told (§10.4)
struct LinkSaid {
    std::uint16_t port { 0 };         // 0: nobody can come to it
    bool          asks { false };    // whoever hears it is to say that it is there
    bool          pairs { false };   // its person is at it, and wants another there to be of the same owner (§10.6)
    friend bool operator==(const LinkSaid&, const LinkSaid&) = default;
};

// Two nodes become one owner's (§10.5 to §10.11).
inline constexpr milliseconds     pairs_for = std::chrono::minutes{5}, pairs_again = std::chrono::seconds{2};    // at most; between two datagrams
inline constexpr milliseconds     pair_waits = std::chrono::minutes{1};                                           // for the other to have taken this one in
inline constexpr std::size_t      pairs_with = 3;                                                                 // others in one pairing
inline constexpr std::string_view pair_word = "openferry pair", line_word = "openferry:";
struct Pairs {
    std::string_view node;
    bool             adds { false }, joins { false };    // its owner's key is here; it has no others
    milliseconds     since { 0 };                         // for how long it has been pairing
};
enum class Stays : std::uint8_t { one, other, neither };
// Whose owner is that of both from then on (§10.8).
constexpr Stays stays(const Pairs& one, const Pairs& other) {
    const bool first = one.adds && other.joins, second = other.adds && one.joins;
    if (first && second) return one.since != other.since ? one.since > other.since ? Stays::one : Stays::other : one.node < other.node ? Stays::one : Stays::other;
    return first ? Stays::one : second ? Stays::other : Stays::neither;
}

// Two clocks (openself §4.2).
inline constexpr milliseconds apart = std::chrono::minutes{10};

// Why a letter, a card or a statement of kind `path` is of no use here.
enum class Fault : std::uint8_t {
    malformed,    // it does not read
    version,      // it is of a version that is not known here
    ended,        // its `until` has passed
    late,         // its `until` is later than it may be
    size,         // it states more bytes than a letter has
    closed,       // a card without `seal`: nobody writes to its subject (§3)
    other         // it proves another key than the one the handshake did (§5.3), or was said for something else (§5.6)
};
inline constexpr std::string_view faults[] = {"malformed", "version", "ended", "late", "size", "closed", "other"};
constexpr std::string_view name_of(Fault f) { return faults[std::to_underlying(f)]; }

}  // namespace openferry
