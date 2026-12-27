# The openferry specification, version 0.1

Status: draft. This document is normative. The key words MUST, MUST NOT, SHOULD and MAY are used as in RFC 2119.

## 1. Scope

openferry answers one question: *I know who you are; how does what I say get to you*, wherever you are, whether or not you
are there now, and whoever is in between.

It carries statements of [openself](https://github.com/openlifa/openself) to a name. It does not say what they mean, who is
to be trusted, or what a node is asked to do once they came; it offers no search. What it says is that a letter lies where
its receiver looks, never that somebody read it: that, the receiver says.

One node alone needs none of it.

## 2. Nodes

2.1 A *node* is one installation of a system, a subject of openself of the kind `node`. A computer that is let to a hundred
people holds a hundred nodes.

2.2 Three questions tell what a node does, and nothing else does; there is no other kind of node:

| question | answered by |
|---|---|
| whose is it | its *domain* (§2.3) |
| whom does it reach | trying: a path stands and the other proved its name (§5) |
| whom does it take letters for | a setting: `none`, `domain`, `related`, `known` |

2.3 A **domain** is the nodes of one owner. The owner says it in a statement of kind `domain`: `n`, one more in each that
follows; `nodes`, an array of names; `secret`, 32 bytes as hexadecimal digits, another whenever a node leaves. It goes to
the nodes it names and to nobody else, sealed. Which nodes are of one domain is never told outside it, and neither is
that a node is of one.

2.4 From where a node is on a network nothing follows about trust.

## 3. What a card says

A card (openself §5) that can be written to has these members:

| member | value | |
|---|---|---|
| `seal` | `{"key": …, "until": …}`: an X25519 key as 64 hexadecimal digits, and until when it is used | MUST |
| `inbox` | names of nodes, in the order they are tried, that take letters for it. A node without it is its own | MAY |
| `at` | of a node: `[{"by": …, "to": …}, …]`, in the order they are tried | MAY |

`by` is `tcp`, with `to` a `<host>:<port>`: an IPv4 address, an IPv6 address in brackets, or a name of the DNS. A reader
passes over a `by` it does not know: that is how another way of reaching somebody is added.

3.1 The `seal` key SHOULD be another every few days; the one before is kept until the letters that were sealed with it have
ended, and then destroyed. The last one of a subject that is away for long stays until there is another.

3.2 Whoever gives a card gives with it those of the nodes its `inbox` names, where it has them: a text of openself with the
card first. Without them its reader would know who takes the letters and not where that one is.

3.3 Before a letter is written the newest card is asked for, of the inbox (§6.3): the one at hand may lie beside a work since
last year. Where nobody answers, a card whose `seal` has ended is of use to find the inbox only.

3.4 An address that only a link or a private network has is tried by everybody else in vain. A node whose `at` are all of
that kind names an `inbox` as well, as one without any does.

## 4. Letters

4.1 A **letter** is one line, a JSON object ended by a line feed, and the bytes it states:

| member | value |
|---|---|
| `v` | `"0.1"` |
| `to` | one name |
| `until` | after which nobody keeps it, at most 14 days from when it is given |
| `key` | which `seal` key it is sealed with |
| `size` | of the bytes that follow, at most 262,144 |

Its *digest* is SHA-256 of the bytes. Whoever carries it sees these members and nothing of who it is from: the letter says
that inside.

4.2 The bytes are a sealed box of libsodium (`crypto_box_seal`: an ephemeral X25519 key, XSalsa20-Poly1305) of a text of
openself: the card of who writes (§3.2), and then what they say. Who opens one checks each statement; what is not good, or not to
the subject the letter was to, is dropped.

4.3 Letters are small. What goes with a statement (`parts`, openself §3.3) is fetched by its digest over a path (§6.5).

## 5. Paths

5.1 A **path** is a reliable, ordered stream of bytes in both directions between two nodes, each of which proved its name to
the other. What it is made of is not known above it. There are two kinds: *direct*, a TCP connection to an `at` of the
other's card, and *relayed*, through a node both reach (§7).

5.2 It is opened by the handshake `Noise_XX_25519_ChaChaPoly_SHA256` ([Noise](https://noiseprotocol.org/noise.html)) with
the prologue `openferry/0.1`, whoever opens it being the initiator. Each message is preceded by its length in two bytes,
the higher first. The payload of the second and of the third message is openself text: the card of the node, and a
statement of kind `path` from it whose body is `{"static": …}`, the Noise static key it uses, as hexadecimal digits, with
`until` at most a day later.

5.3 Each side MUST check that the statement is good by the key line in the card, that it was not said later than now by
more than two clocks are apart (openself §4.2), and that `static` is the key the handshake proved: whoever once had a
statement signed for a time to come would be that node then. Who opened the path does so before it sends the third message,
and closes where the name is not one it meant to reach: it has not told who it is then. A static key is made for each start
of a node and kept nowhere. Where the proof is good but for the time, whoever was asked for a path answers the first line
(§5.5), whatever it says, with `{"no": "clock", "now": <its time>}` and closes: so the other learns by how much the two
clocks are apart, which neither would be told otherwise.

5.4 What follows are Noise transport messages, each preceded by its length likewise. Their payloads joined are the stream.

5.5 One path is for one thing. The first line says what: `{"for": …}`; the answer is a line, `{"ok": true}` or
`{"no": <why>}`. `for` is `letters`, `wait`, `relay`, `relayed`, `content` or `bus`; another is answered `{"no": "unknown"}`.
Where a better path can be had, what comes next goes over it, and what is under way ends where it began.

5.6 What follows `{"for": "bus"}` is openbus, by which one node uses what another offers it. That is for a program that is
trusted with more than whoever reads letters (§12). So the stream after the answer is opened by a handshake of its own
(§5.2), between the two programs that speak openbus, and is openbus from then on. The `body` of the two statements there has
`for`: `"bus"` as well. A statement that has it proves nothing in a path as such, and one that does not proves nothing
here: `other`. Whoever signs for a node signs one with `for` only for the program that is meant.

5.7 A node may be reached in several ways: at each of its addresses, and through each node that both reach. One that does not
answer says nothing for long. So the next SHOULD be begun a moment after the one before it (a quarter of a second), and the
first whose handshake proves the name is the one that is used; one that did not answer lately comes after the others.

## 6. Letters over a path

After `{"for": "letters"}` the side that opened it asks, each question a line, and the other answers each with a line.

6.1 `{"put": <letter's line as an object>}` followed by the letter's bytes. `{"took": true}`; or `{"no": …}`: `nobody` (it
takes no letters for that name), `full` (§8.4), `size`, `ended`, `key` (it was sealed with one that is no more, and `card`
is the newest). Whoever hears `took` forgets the letter: a node says so of what it still has after its power was gone, and
asks for letters to be dropped (§6.2) when what they said is kept so.

6.2 `{"take": <name>, "by": <text>}`: the text of openself is the card of that name and a statement of kind `takes` from it, to
the node that is asked, whose `body` has `node`, the name of the one that asks. `{"letters": n}` followed by n letters, those
that came first and at most 64; those whose digests the next question names, `{"drop": [digests]}`, are gone after it, and
`{"ok": true}` says so. A node that takes letters for a node takes them for each subject that says so of that one: to know a
node is to know whom it answers for. So a node asks this for each of its own when it begins to wait (§6.4), and for one that is
new as soon as there is one.

6.3 `{"card": <name>, "turns": n}`: the newest card it has of that name, `{"card": <text>}` (§3.2), or `{"no": "unknown"}`. A node
answers for a subject it takes letters for; for others where their card has `introduce` (§8.3). `turns`, at most 2, is how
often the question may be passed on. A node passes on a bounded number of them for each that asks.

6.4 `{"for": "wait"}`: whoever opened it is told as soon as there is something: `{"letter": <name>}`, or `{"relayed": <id>}`
(§7). A node behind a router keeps one such path to each of its inboxes. Either side sends an empty line at least
every 60 seconds, and takes a path that was silent for 180 as gone.

6.5 `{"for": "content"}`: `{"get": <digest>}` is answered by `{"size": n}` and n bytes, or `{"no": …}`. Who may have what is
for the node that is asked to say. Whoever gets it checks the digest.

## 7. Relays

7.1 A node that reaches both joins two that do not reach one another. Whoever wants the path sends `{"for": "relay", "to":
<node>}`. Where that node keeps a `wait` open and lets it, it is told `{"relayed": <id>}`, opens `{"for": "relayed", "id":
<id>}`, and the two streams are joined from their next byte on. `{"no": "away"}` where it does not.

7.2 Over the joined stream the two open a path as over any other (§5.2). The relay sees who is joined to whom and how much
they send, and nothing else.

7.3 To relay costs what it carries. A node relays for its domain; for others where its owner said so.

7.4 A path that goes over a relay and one that will be made another way are the same to all above them.

## 8. Contacts

8.1 A node *knows* a subject whose card it has. It comes to know those it works with: a card lies beside a work both take
part in, came with a letter, was given by another who knows them, or by a person. There is no list of all, no node that
has one, and no node everybody begins with: whoever answers first is where one begins.

8.2 It keeps so many cards and forgets one with which nothing passed for so long, of the time in which the node itself was
there: 1,000 and 90 days where nothing else is said. Where there are too many still, those that were silent longest go. It
never forgets one of its domain, one it is told to keep, or one with a matter that is not over. Forgetting takes nothing else
away.

8.3 It answers for the one name it is asked for and never says whom it knows. It answers `unknown` for one whose card has
no `introduce`, as for one it does not know: the two are not told apart.

8.4 What it keeps for others has one bound (letters: 1,000 and 64 MiB where nothing else is said), shared by the nodes that
bring it: where it is reached, what came last from who brought most is dropped (openanet §4.4). Of cards that others gave
unasked the same holds, and of those that came with a letter from somebody to whom nothing went yet.

8.5 Not to find somebody is an ordinary answer: one has not met them. What was to be sent stays with whoever wrote it and
is tried again when something changed, until it ends.

8.6 To know somebody lets them send a small letter, and nothing else.

## 9. The way of a letter

In this order, until one took it: the receiver's own node, where it is a node or its node is known; the nodes of its
`inbox`; and, where none of them is reached, each node of one's own domain that takes letters for those outside, which goes
on from there. None is tried twice, and none is the one that asks. At most two nodes lie between the two ends.

## 10. Finding one's own on a link

10.1 A node MAY say that it is there, by a datagram to the IPv4 broadcast address, port 7412, of 48 bytes: `OFY1`; two bytes
of the port it listens at, the higher first, 0 where nobody can come to it; a byte that is 1 where it *asks*, else 0; a zero
byte; 8 random bytes; and the 32 bytes of HMAC-SHA256 with the domain's `secret` over the first 16.

10.2 Whoever has the secret recomputes it, opens a path to the sender's address at that port, whose handshake proves the
rest, and, where it asks, says that it is there as well, without asking. To anybody else it is 48 bytes without a name, and two
of them are not told to be of one node or of one domain.

10.3 It asks when it starts, and when one of its own is not where it was; it says so without asking once a minute; and neither
more often than once a second. Where a system lets no program send to all, this alone is missing.

10.4 A node whose person said whose it is has no secret before the owner's statement of their nodes (§2.3) came to it, for
which it has to be found. It asks with 32 random bytes in place of the last 32. One of a domain of which a node was not found
yet says that it is there where somebody asks whom it cannot tell; and the first opens a path to whoever says so, for at most
ten in a minute, and goes on only where the name that is proved is of a node whose card its person had with the owner's.

## 11. Conformance

`openferry.conformance` holds an implementation to [the vectors](vectors.jsonl): the lines of letters (§4), what a card says
of reaching somebody (§3), what a `path` statement proves (§5.3), the way of a letter (§9), whom a node forgets (§8.2) and
datagrams (§10). The handshake is held by the vectors of Noise. `tools/vectors.py` writes ours and shares no code with an
implementation.

## 12. Security considerations

- Who carries a letter learns to whom it goes, when, and its size. Who relays learns who speaks to whom.
- A `seal` key that is stolen opens the letters of its few days.
- Whoever has one neighbour only sees of the world what that one shows: it can keep somebody from them, and pass for nobody.
- A node reads bytes of strangers. It SHOULD run with no key of a subject and no file of its owner: who signs and who
  opens letters is another program.
- To be told that something came costs its receiver: who may wake whom is not for this document.
