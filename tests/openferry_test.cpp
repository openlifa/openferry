// The words of the specification, and that its check finds what is wrong with an implementation. That the vectors say what
// the specification does is held by an implementation of its own (luban-os/oferry) and by tools/vectors.py.
import std;
import openferry;
import openferry.conformance;
import openferry.vectors;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace openferry::conformance;

namespace {

// One that knows the answers, in the order they are asked for; `wrong` names the one it gets wrong.
struct Knows final : Implementation {
    std::string_view wrong;
    std::size_t      at { 0 };

    std::string_view next() {
        const auto& v = openferry::vectors[at++];
        return v.id == wrong ? std::string_view{"something else"} : v.expected;
    }
    static std::vector<std::string> parts(std::string_view text, char between) {
        std::vector<std::string> out;
        for (const auto part : text | std::views::split(between))
            if (!part.empty()) out.emplace_back(std::string_view{part});
        return out;
    }
    static openferry::Fault fault(std::string_view word) { return static_cast<openferry::Fault>(std::ranges::find(openferry::faults, word) - std::begin(openferry::faults)); }
    Result<std::string> told() {
        const auto text = next();
        if (text.starts_with('!')) return std::unexpected(fault(text.substr(1)));
        return std::string{text};
    }

    Result<std::string> letter(std::string_view, std::int64_t) override { return told(); }
    Result<std::string> path(std::string_view, std::string_view, std::int64_t) override { return told(); }
    Result<Reach> card(std::string_view, std::int64_t) override {
        const auto text = next();
        if (text.starts_with('!')) return std::unexpected(fault(text.substr(1)));
        const auto one = text.find('|'), two = text.rfind('|');
        if (one == text.npos) return Reach{std::string{text}, {}, {}};
        return Reach{std::string{text.substr(0, one)}, parts(text.substr(one + 1, two - one - 1), ' '), parts(text.substr(two + 1), ' ')};
    }
    Names way(const Way&) override { return parts(next(), ' '); }
    Names forgets(std::span<const Known>, std::size_t) override { return parts(next(), ' '); }
    // The bytes an answer says in hexadecimal digits.
    std::string bytes() {
        const auto  text = next();
        std::string out;
        for (std::size_t i = 0; i + 1 < text.size(); i += 2) {
            unsigned value = 0;
            std::from_chars(text.data() + i, text.data() + i + 2, value, 16);
            out += static_cast<char>(value);
        }
        return out;
    }
    std::string says(std::span<const unsigned char, 32>, openferry::LinkSaid, std::span<const unsigned char, 8>) override { return bytes(); }
    std::string keys(int, std::string_view, std::string_view) override { return bytes(); }
    std::string token(std::span<const unsigned char, 32>, std::span<const unsigned char, 32>) override { return bytes(); }
    std::string stun(std::string_view, std::string_view, std::string_view) override {
        if (openferry::vectors[at].expected != "nobody") return bytes();
        static_cast<void>(next());
        return {};
    }
    std::optional<openferry::LinkSaid> hears(std::span<const unsigned char, 32>, std::string_view) override {
        const auto          text = next();
        openferry::LinkSaid said {.port = 0, .asks = text.ends_with('?')};
        if (std::from_chars(text.data(), text.data() + text.size(), said.port).ec != std::errc{}) return std::nullopt;
        return said;
    }
    std::optional<std::uint16_t> pairs(std::string_view) override {
        const auto    text = next();
        std::uint16_t port = 0;
        return std::from_chars(text.data(), text.data() + text.size(), port).ec == std::errc{} ? std::optional{port} : std::nullopt;
    }
    std::string digits(std::string_view, std::string_view, std::string_view, std::string_view) override { return std::string{next()}; }
    std::string by(std::span<const unsigned char, 16>, std::string_view, std::string_view) override { return std::string{next()}; }
    Result<Carried> line(std::string_view, std::int64_t) override {
        const auto text = next();
        if (text.starts_with('!')) return std::unexpected(fault(text.substr(1)));
        std::vector<std::string> of;
        for (const auto part : text | std::views::split('|')) of.emplace_back(std::string_view{part});
        if (of.size() != 4) return Carried{};
        Carried out {.node = of[0], .at = parts(of[1], ' '), .secret = of[2]};
        std::from_chars(of[3].data(), of[3].data() + of[3].size(), out.until);
        return out;
    }
    openferry::Stays stays(const openferry::Pairs&, const openferry::Pairs&) override {
        const auto text = next();
        return text == "one" ? openferry::Stays::one : text == "other" ? openferry::Stays::other : openferry::Stays::neither;
    }
    openferry::Seat seat(const openferry::Host&, std::string_view, std::string_view) override {
        const auto text = next();
        return text == "owner" ? openferry::Seat::owner : text == "admin" ? openferry::Seat::admin : text == "guest" ? openferry::Seat::guest : openferry::Seat::none;
    }
};

}  // namespace

UTest Openferry__AWordIsReadAsItIsWritten{"Openferry.AWordIsReadAsItIsWritten", [] {
    for (const auto word : openferry::fors) expect(eq(openferry::name_of(openferry::path_for(word).value()), word));
    expect(!openferry::path_for("tunnel"));
    expect(eq(openferry::name_of(openferry::TakesFor::related), std::string_view{"related"}));
}};

// The rule of who stays is one, whichever of the two asks.
UTest Openferry__TwoAgreeWhoStays{"Openferry.TwoAgreeWhoStays", [] {
    using enum openferry::Stays;
    for (int i = 0; i < 256; ++i) {
        const openferry::Pairs a {.node = "a", .adds = (i & 1) != 0, .joins = (i & 2) != 0, .since = std::chrono::milliseconds{i >> 4 & 3}};
        const openferry::Pairs b {.node = "b", .adds = (i & 4) != 0, .joins = (i & 8) != 0, .since = std::chrono::milliseconds{i >> 6 & 3}};
        const auto here = openferry::stays(a, b), there = openferry::stays(b, a);
        expect(here == neither ? there == neither : (here == one) == (there == other));
        expect(here != one || (a.adds && b.joins));
        expect(here != other || (b.adds && a.joins));
    }
}};

UTest Openferry__TheCheckHoldsWhatItSays{"Openferry.TheCheckHoldsWhatItSays", [] {
    Knows      knows;
    const auto all = check(knows);
    expect(all.ok()) << (all.failed.empty() ? "" : all.failed.front());
    expect(eq(all.held, static_cast<int>(std::size(openferry::vectors))));
}};

UTest Openferry__TheCheckFindsWhatIsWrong{"Openferry.TheCheckFindsWhatIsWrong", [] {
    for (const auto* id : {"letter.good", "card.at", "path.good", "way.home-first", "forgets.too-many", "says.7411", "hears.7411", "hears.7411-and-asks", "pairs.good", "digits.0", "line.good", "line.ended", "stays.longer", "seat.owner", "seat.admin", "keys.0", "token.0", "stun.a-check", "stun.a-check-by-ipv6"}) {
        Knows knows;
        knows.wrong = id;
        const auto report = check(knows);
        expect(eq(report.failed.size(), 1u) && report.failed.front().starts_with(id)) << id;
    }
}};
