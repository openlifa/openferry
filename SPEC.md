# The openferry specification, version 0.2

Status: draft. This document is normative. The key words MUST, MUST NOT, SHOULD and MAY are used as in RFC 2119.

## 1. Scope

openferry answers one question: *I know who you are; how does what I say get to you*, wherever you are, whether or not you
are there now, and whoever is in between.

It carries statements of [openself](https://github.com/openlifa/openself) to a name. It does not say what they mean, who is
to be trusted, or what a node is asked to do once they came; it offers no search. What it says is that a letter lies where
its receiver looks, never that somebody read it: that, the receiver says.

One node alone needs none of it.

Version 0.2 adds datagrams, direct ways and a path that goes on over another stream (5.8 to 5.11), and who administers the nodes of one
owner (2.3). Nothing that was there changed, so what nodes say of their version to each other, and the words keys are derived with, stay
`0.1`.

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

It MAY name two of its `nodes` for more. `admin`: the node whose administrator, the one that looks after a system from day to
day, looks after the others as well (§5.6). `primary`: the node that is taken where one is to be chosen and nobody said which,
as for a copy of something; it has no right that the others have not. A name that is not in `nodes` counts as none, and a reader
that knows neither member keeps to all else.

2.4 From where a node is on a network nothing follows about trust.

## 3. What a card says

A card (openself §5) that can be written to has these members:

| member | value | |
|---|---|---|
| `seal` | `{"key": …, "until": …}`: an X25519 key as 64 hexadecimal digits, and until when it is used | MUST |
| `inbox` | names of nodes, in the order they are tried, that take letters for it. A node without it is its own | MAY |
| `at` | of a node: `[{"by": …, "to": …}, …]`, in the order they are tried | MAY |

`by` is `tcp`, with `to` a `<host>:<port>`: an IPv4 address, an IPv6 address in brackets, or a name of the DNS. A reader
passes over a `by` it does not know: that is how another way of reaching somebody is added. A node that takes datagrams
(§5.8) takes them at the same ports as it takes connections.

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
the other. What it is made of is not known above it, and may change while it is used (§5.11). It is *direct*, over a TCP
connection to an `at` of the other's card or over a stream of a connection of datagrams (§5.8), or *relayed*, through a
node both reach (§7).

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
`{"no": <why>}`. `for` is `letters`, `wait`, `relay`, `relayed`, `content`, `bus`, `pair` (§10.5) or `direct` (§5.10);
another is answered `{"no": "unknown"}`.
Where a better path can be had, what comes next goes over it, and what is under way ends where it began.

5.6 What follows `{"for": "bus"}` is openbus, by which one node uses what another offers it. That is for a program that is
trusted with more than whoever reads letters (§12). So the stream after the answer is opened by a handshake of its own
(§5.2), between the two programs that speak openbus, and is openbus from then on. The `body` of the two statements there has
`for`: `"bus"` as well. A statement that has it proves nothing in a path as such, and one that does not proves nothing
here: `other`. Whoever signs for a node signs one with `for` only for the program that is meant.

For whom a node comes is in the statement of whoever opened that path, as `as` in its `body`: `admin` for the administrator of its
system, `agent:<name>` for another agent there; without it for a person, the owner. The node that is come to decides by what it knows
itself, and lets in nobody else:

| comes, from a node of the same domain | is let in | as |
|---|---|---|
| the owner | where the owner said of this node that their others may do there what they may | the owner |
| the administrator of the node that `admin` names (§2.3) | unless the owner said that this node keeps its own | its own administrator |
| another agent, or the administrator of another node | where the owner would be | a guest: with the rights of nobody |

Whoever is there because of the domain's statement MUST be shown out within a second of a later one that says otherwise.

A node MAY hear the owner at another of its nodes that it does not let in, to ask its own person about one thing, as for a device that is
there (openhal 3.13). Nothing else is offered on that path, and what is not offered is answered with why.

5.7 A node may be reached in several ways: at each of its addresses, and through each node that both reach. One that does not
answer says nothing for long. So the next SHOULD be begun a moment after the one before it (a quarter of a second), and the
first whose handshake proves the name is the one that is used; one that did not answer lately comes after the others. A
stream of a connection of datagrams to the node, where there is one, is one of the ways, after its addresses.

### Datagrams

5.8 Where no TCP connection can be made, two nodes may carry paths over datagrams. A *connection of datagrams* is QUIC
(RFC 9000, its packets protected as RFC 9001 says for ChaCha20-Poly1305 and ChaCha20 header protection, its losses and
its congestion as RFC 9002 says) with another handshake than TLS: its version is `0x4f465931`, which stands in the
version field of every packet with a long header; the protection of a packet is computed with 1 in that field. Each
bidirectional stream carries what a TCP connection would: a path (§5.2), or one that goes on (§5.11). Who is at the
other end of a connection is proved by nothing but the paths on its streams.

The secret of an Initial packet is HKDF-Expand(HKDF-Extract(`openferry/0.1`, *name*), *label*, 32), with HKDF of SHA-256,
where *name* is the destination connection ID of the first packet of whoever opens and *label* `opens first` or
`answers first`, of the direction. At the Initial level whoever opens sends two bytes of length, the higher first, and then
its X25519 key and its transport parameters (RFC 9000 §18); whoever answers sends its X25519 key. The secrets of the
other levels are HKDF-Expand(HKDF-Extract(*said*, X25519(own, other)), *label*, 32), where *said* is all that whoever
opened sent, with its length, followed by the key of whoever answers, and *label* `opens meeting` and `answers meeting`
for the Handshake level, `opens then` and `answers then` for 1-RTT. At the Handshake level whoever answers sends two bytes
of length and its transport parameters, and whoever opens `ok`, after which the answerer confirms the handshake
(`HANDSHAKE_DONE`). Of each secret, the key is HKDF-Expand(secret, `key`, 32), the start of the nonces the first 12 bytes
of HKDF-Expand(secret, `iv`, 32), and the key of the headers HKDF-Expand(secret, `head`, 32); after a key update
(RFC 9001 §6) the secret is HKDF-Expand(secret, `next`, 32). No side sends more than 600 bytes of handshake at a level.

A router may give either end another address while a connection stands. A node that gets a packet of it with a short header
that is good, from another address than it sends to, asks that address by a check (§5.10) whose secret is HKDF-Expand(the
same extract as for the 1-RTT secrets, `asks`, 32) as 64 hexadecimal digits, and sends there once that answers. It sends
such checks at most five times a second, and answers those of the other. A packet that is not good, and every one with a
long header, changes nothing.

5.9 A node that others come to answers, at the ports it takes datagrams at, a Binding request of STUN (RFC 8489) that
has no `USERNAME` with an `XOR-MAPPED-ADDRESS`, never with more bytes than it got, and keeps nothing of it. A first byte
below 4 tells such a datagram from one of QUIC (RFC 9443). By this a node learns at which address and port others see
the socket it sends from; its request is long enough to be answered, for which a `SOFTWARE` attribute will do.

5.10 Two nodes whose path is relayed may find a direct way. Whoever opened that path opens another through the same node
and says `{"for": "direct", "at": [<address>:<port>, …], "secret": <64 hexadecimal digits>}`; the other answers
`{"ok": true, "at": […]}`, or `{"no": "unknown"}` where it does not do this, or `{"no": "full"}` where one with the same
node is being tried already. `at` is where each may be reached by datagrams: what others see (§5.9), asked of the node
that relays and of those where it waits, and the addresses it knows it has. A node says them only to one that it lets
know where it is; where nothing else is said, those of its domain.

Both then send Binding requests to the addresses of the other, each with `USERNAME` the first 32 hexadecimal digits of
SHA-256 of the secret, as text, and `MESSAGE-INTEGRITY-SHA256` with that text as the password (a short-term credential).
Whoever gets one that is good answers it with a success response of the same integrity, and sends a request of its own to
where it came from, which may be another port than was said. Of the addresses it was told at most 8 are taken, and as many
again that checks showed; each is sent at most 7 requests, twice as long apart from 100 ms, up to 1.6 seconds, for at
most 4 seconds. Whoever opened uses
the first address that answers: it makes a connection of datagrams there. Where none answers, and where anything else
fails, the relayed path stays as it is. A connection that carries a path and is silent for 8 seconds is sought again the
same way, for a router may have given one of the two another address: each sends from then on to where the other
answered.

5.11 Where whoever opened a relayed path has a connection of datagrams to the other, the path goes on over a new stream
of it. That stream begins with two zero bytes, which no handshake begins with, and the 32 bytes of the path's token:
HMAC-SHA256, with the key X25519(own static key of Noise, the other's), over `openferry move`, a line feed, and the hash
of the path's handshake. Only the two can make it: whoever relayed saw the handshake and neither private key. Whoever is
come to answers with two zero bytes where it has a path with this token that did not go on yet, and whoever opened the
stream says two zero bytes as well. From then on each says what follows over the new stream: it sends one Noise transport
message with an empty payload over the old one, and nothing more there. The other reads the old stream up to that
message and the new one from then on; the nonces go on, so nothing is lost or read twice without the path ending. The
old stream is ended once both directions have left it, and whoever relayed sees it end.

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

7.4 A path that goes over a relay and one that is made another way are the same to all above them, and one may become the
other (§5.11).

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

### Two nodes become one owner's

10.5 **Pairing** makes two nodes one owner's in one step, while their person is at both. A node pairs because its person said so
there a moment ago, for five minutes at most and with three others at most, not counting one that proved the secret of a line
(10.11). At any other time `{"for": "pair"}` is answered `{"no": "unknown"}`, and nothing of what follows is said.

10.6 The two find each other by one of these:

- on a link: a node that pairs says so every two seconds by a datagram as in 10.1 that asks, whose zero byte is 1 and whose last
  32 bytes are random. Another that pairs opens a path to the sender. To every other node it is a datagram of nobody's;
- at an address the person was told at the other;
- by a **line** that one of the two made and the person carried to the other, as a picture or as text: `openferry:` and, in base64url
  without padding, `{"node": <name>, "at": [<host>:<port>, …], "secret": <32 hexadecimal digits>, "until": …}`. It is good once.

A node that was given an address goes there again, once a second at most, until it is over with whoever is there or its time is: the
other person may begin later, and a path may be lost.

10.7 Whoever opens the path says `{"for": "pair", "promised": …}` and is answered `{"ok": true, "promised": …}`; then it says
`{"number": …}` and is answered with the same. `number` is 32 random bytes as hexadecimal digits, made for this pairing and this other,
and `promised` the SHA-256 of these bytes. Neither says its number before the other promised one. Each MUST hold the other to its
promise, and to one promise for as long as it pairs, over whichever path. What both show to their person is six decimal digits: the
first eight bytes, the highest first, of the SHA-256 of `openferry pair`, the smaller name, the greater name, and the number of each in
that order, each followed by a line feed, modulo 1,000,000.

Somebody in the middle shows each of the two another name. The promise leaves them one try in a million, where they
could else compute until the digits are the same.

10.8 Beside `number` each says what follows from it: `adds`, that its owner's key is here and takes in another node; `joins`, that it
has no other nodes and may become another owner's; `for`, for how long it had been pairing when it first said so to this other, in
milliseconds; and `called`. Each MUST hold the other to the first `adds`, `joins` and `for` it said, over whichever path: with one that
says something else it is over. The one that adds stays with its owner and the other joins. Where both could do either, the one stays
that has been pairing for longer, and of two that began at once the one of the smaller name. Where neither can, they cannot be paired.

10.9 Each node shows its person the digits and which of the two becomes the other's owner's. Where the person says that the digits are
the same and agrees to that, it says `{"agrees": true, "stays": <the name of the one that stays>, "cards": …}`: its card, and, where it
stays, the card of its owner before it. With one that names another as the one that stays it is over: the two persons agreed to different
things. A node whose time to pair is over MUST NOT take part in this any more, whatever its person says then.

10.10 When both have agreed, the one that stays adds the other (§2.3), and says `{"added": true}` once that is done. The other joins when
it has heard this and not before, so that it never becomes the node of an owner who did not take it in; it waits for this for a
minute at most, also after its time to pair. A node to which the other agreed and its own person did not does nothing. What a node
may do at the other is no part of pairing, and MUST NOT be let before both have agreed.

10.11 Whoever opened the path by a line adds `by` to its first line, the HMAC-SHA256 with `secret` over `openferry pair`, its own name and
the other's, each followed by a line feed. No digits are shown then: that it knows the secret proves the one to the other. It does not
say who read the line. The person at each is asked all the same whether what follows is meant (10.9), at the one that made it with the
name of the one that used it.

## 11. Conformance

`openferry.conformance` holds an implementation to [the vectors](vectors.jsonl): the lines of letters (§4), what a card says
of reaching somebody (§3), what a `path` statement proves (§5.3), the keys of a connection of datagrams (§5.8), the answers
of STUN (§5.9, §5.10), the token of a path (§5.11), the way of a letter (§9), whom a node forgets (§8.2), datagrams on a link
(§10), the digits of a pairing (§10.7), who stays (§10.8) and as whom one that came is let in (§5.6). The handshake is held by
the vectors of Noise. `tools/vectors.py` writes ours and shares no code with an
implementation.

## 12. Security considerations

- Who carries a letter learns to whom it goes, when, and its size. Who relays learns who speaks to whom.
- A `seal` key that is stolen opens the letters of its few days.
- Whoever has one neighbour only sees of the world what that one shows: it can keep somebody from them, and pass for nobody.
- Whoever is on the link while two nodes pair learns that they do, what they are called, and of each whether it is alone. A person who says
  yes to digits they did not compare takes in whoever is there.
- A node reads bytes of strangers. It SHOULD run with no key of a subject and no file of its owner: who signs and who
  opens letters is another program.
- The handshake of a connection of datagrams proves nobody (§5.8). Whoever is on its way may stand between its ends, and
  then learns what it would of a TCP connection: each stream carries a path that proves both names and that it cannot read
  or change, and a token it cannot make. It can end the connection, and keep two from finding one another.
- A relay learns that two try a direct way only by the size and time of what it carries: the addresses, the secret and
  the token are inside the path. It can refuse to relay, which leaves them with no way.
- Whoever sends datagrams under an address that is not its own gets nothing bigger sent there: an answer of STUN is no longer
  than its request (§5.9), and QUIC sends at most three times what it got to an address that has not answered (RFC 9000
  §8.1). A node keeps a bounded number of connections that have not ended their handshake, and of those of one address; for one more it
  lets the oldest go, so that whoever fills them shuts nobody out without sending all the time.
- A node follows the other to another address once that has answered a check of the connection (§5.8): neither a copied datagram nor
  whoever is at the other end turns what it sends to somebody who did not ask for it. Whoever is between the two and passes on both the
  datagrams and the check stays between them. It reads nothing, as before.
- Who asks for a direct way names addresses, which are sent checks. They go only for those a node lets know where it is,
  one at a time for each, and are at most 112 small datagrams. A check is signed, so a replayed one is answered to where it came from
  with no more bytes than it had, and an answer without the secret is not taken.
- A direct way tells each where the other is, and what it was let know: a node that hides behind a relay from somebody does
  not say it (§5.10).
- To be told that something came costs its receiver: who may wake whom is not for this document.
