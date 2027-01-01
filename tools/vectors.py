#!/usr/bin/env python3
"""tools/vectors.py [--check]: writes the vectors of openferry's conformance (SPEC.md §11) into vectors.jsonl, for any
language, and into src/vectors.cppm, for `openferry.conformance`; --check: says whether both are what this writes.

What is to come of each is worked out here by the rules of the specification, written once more and sharing no code with an
implementation; beside the cases with a name there are many made by chance, from a fixed beginning.
"""
import base64, hashlib, hmac, ipaddress, json, pathlib, random, sys

T, MINUTE = 1_790_000_000_000, 60_000
HOUR, DAY = 60 * MINUTE, 24 * 60 * MINUTE


def name(word):
    return hashlib.sha256(b'openferry vectors: ' + word.encode()).hexdigest()


def text(value):
    return json.dumps(value, ensure_ascii=False, separators=(',', ':'))


def way(self, home, inbox, own):
    out = []
    for one in [home, *inbox, *own]:
        if one and one != self and one not in out:
            out.append(one)
    return out


def forgets(known, most):
    gone = {n for n, silent, keeps in known if not keeps and silent > 90 * DAY}
    left = sorted(((silent, n) for n, silent, keeps in known if not keeps and n not in gone), reverse=True)
    for _, n in left[:max(0, len(known) - len(gone) - most)]:
        gone.add(n)
    return sorted(gone)


def says(secret, port, chance, asks=0):
    head = b'OFY1' + port.to_bytes(2, 'big') + bytes([asks, 0]) + chance
    return head + hmac.new(secret, head, hashlib.sha256).digest()


def digits(one, its, other, others):
    first, second = sorted([(one, its), (other, others)])
    said = 'openferry pair\n' + ''.join(f'{x}\n' for x in (first[0], second[0], first[1], second[1]))
    return f"{int.from_bytes(hashlib.sha256(said.encode()).digest()[:8], 'big') % 1_000_000:06}"


def stays(one, other):
    first, second = one[1] and other[2], other[1] and one[2]
    if first and second:
        return 'one' if (-one[3], one[0]) < (-other[3], other[0]) else 'other'
    return 'one' if first else 'other' if second else 'neither'


def seat(me, nodes, admin, lets, keeps, node, by):
    if node == me or node not in nodes:
        return 'none'
    if by == 'admin' and node == admin:
        return 'none' if keeps else 'admin'
    if not lets or not (by in ('', 'admin') or (by.startswith('agent:') and by != 'agent:')):
        return 'none'
    return 'guest' if by else 'owner'


def expanded(secret, label):
    return hmac.new(secret, label + b'\x01', hashlib.sha256).digest()


# The key, the start of the nonces and the key of the headers of the secret `which` names, and with 7 the secret of the checks (§5.8).
def keys(which, said, made):
    labels = [b'opens first', b'answers first', b'opens meeting', b'answers meeting', b'opens then', b'answers then']
    if which < 2:
        secret = expanded(hmac.new(b'openferry/0.1', said, hashlib.sha256).digest(), labels[which])
    elif which == 7:
        return expanded(hmac.new(said, made, hashlib.sha256).digest(), b'asks')
    else:
        secret = expanded(hmac.new(said, made, hashlib.sha256).digest(), labels[4 if which == 6 else which])
    if which == 6:
        secret = expanded(secret, b'next')
    return expanded(secret, b'key') + expanded(secret, b'iv')[:12] + expanded(secret, b'head')


def token(shared, transcript):
    return hmac.new(shared, b'openferry move\n' + transcript, hashlib.sha256).digest()


COOKIE = (0x2112A442).to_bytes(4, 'big')


def attribute(kind, value):
    return kind.to_bytes(2, 'big') + len(value).to_bytes(2, 'big') + value + bytes(-len(value) % 4)


def message(kind, ident, attributes):
    return kind.to_bytes(2, 'big') + len(attributes).to_bytes(2, 'big') + COOKIE + ident + attributes


def signed(kind, ident, attributes, password):
    covered = message(kind, ident, attributes)
    covered = covered[:2] + (len(attributes) + 36).to_bytes(2, 'big') + covered[4:]
    return message(kind, ident, attributes + attribute(0x001C, hmac.new(password.encode(), covered, hashlib.sha256).digest()))


def username(password):
    return hashlib.sha256(password.encode()).hexdigest()[:32]


def binding(ident, password=None, name=None):
    if password is None:
        return message(0x0001, ident, attribute(0x8022, b'openferry, asking for its address'))
    return signed(0x0001, ident, attribute(0x0006, (name or username(password)).encode()), password)


# What is answered to a datagram from `at`, port (§5.9, §5.10).
def answered(datagram, at, port, password):
    if len(datagram) < 20 or len(datagram) % 4 or datagram[:2] != b'\0\1' or datagram[4:8] != COOKIE or int.from_bytes(datagram[2:4], 'big') != len(datagram) - 20:
        return None
    found, where = {}, 20
    while where < len(datagram):
        kind, size = int.from_bytes(datagram[where:where + 2], 'big'), int.from_bytes(datagram[where + 2:where + 4], 'big')
        if where + 4 + size > len(datagram):
            return None
        found[kind] = (where, datagram[where + 4:where + 4 + size])
        where += 4 + size + (-size % 4)
    ident = datagram[8:20]
    if password:
        if found.get(0x0006, (0, b''))[1] != username(password).encode() or 0x001C not in found:
            return None
        start = found[0x001C][0]
        if signed(0x0001, ident, datagram[20:start], password) != datagram[:start + 36]:
            return None
    elif 0x0006 in found:
        return None
    address = ipaddress.ip_address(at).packed
    mask = COOKIE + ident
    mapped = bytes([0, 1 if len(address) == 4 else 2]) + (port ^ 0x2112).to_bytes(2, 'big') + bytes(a ^ m for a, m in zip(address, mask))
    out = signed(0x0101, ident, attribute(0x0020, mapped), password) if password else message(0x0101, ident, attribute(0x0020, mapped))
    return out if len(out) <= len(datagram) else None


def carried(value):
    return 'openferry:' + base64.urlsafe_b64encode(value if isinstance(value, bytes) else text(value).encode()).decode().rstrip('=')


def vectors():
    out = []

    def case(id, what, expected, **given):
        out.append({'id': id, 'what': what, **given, 'expected': expected})

    def letter(id, expected, line=None, **more):
        members = {'v': '0.1', 'to': name('one'), 'until': T + DAY, 'key': name('seal'), 'size': 1000, **more}
        case('letter.' + id, 'letter', expected, text=line if line is not None else text({k: v for k, v in members.items() if v is not None}), now=T)

    letter('good', name('one'))
    letter('member-that-is-not-known', name('one'), colour={'red': 1})
    letter('as-large-as-one-is', name('one'), size=262144)
    letter('larger', '!size', size=262145)
    letter('empty', '!malformed', size=0)
    letter('ended', '!ended', until=T - DAY)
    letter('ended-by-another-clock', name('one'), until=T - 9 * MINUTE)
    letter('as-long-as-one-is', name('one'), until=T + 14 * DAY + 9 * MINUTE)
    letter('longer', '!late', until=T + 15 * DAY)
    letter('another-version', '!version', v='9')
    letter('to-many', '!malformed', to=[name('one'), name('two')])
    letter('to-no-name', '!malformed', to='one')
    letter('no-key', '!malformed', key=None)
    letter('key-in-capitals', '!malformed', key=name('seal').upper())
    letter('no-size', '!malformed', size=None)
    letter('size-of-words', '!malformed', size='1000')
    letter('no-until', '!malformed', until=None)
    letter('twice', '!malformed', line='{"v":"0.1","to":"%s","to":"%s","until":%d,"key":"%s","size":9}' % (name('one'), name('two'), T + DAY, name('seal')))
    letter('no-object', '!malformed', line='[]')
    letter('no-json', '!malformed', line='{"v":"0.1"')

    def card(id, expected, now=T, **more):
        members = {'n': 1, 'seal': {'key': name('seal'), 'until': T + DAY}, **more}
        if not isinstance(expected, str):
            expected = '|'.join([expected[0], ' '.join(expected[1]), ' '.join(expected[2])])
        case('card.' + id, 'card', expected, text=text({k: v for k, v in members.items() if v is not None}), now=now)

    seal, one, two = name('seal'), name('one'), name('two')
    card('seal-alone', (seal, [], []))
    card('inbox', (seal, [one, two], []), inbox=[one, two])
    card('no-seal', '!closed', seal=None, inbox=[one])
    card('seal-that-has-ended', ('', [one], []), now=T + 2 * DAY, inbox=[one])
    card('seal-ended-by-another-clock', (seal, [], []), now=T + DAY + 9 * MINUTE)
    card('seal-without-key', '!malformed', seal={'until': T + DAY})
    card('seal-without-end', '!malformed', seal={'key': seal})
    card('inbox-that-is-no-name', '!malformed', inbox=['one'])
    card('inbox-that-is-no-list', '!malformed', inbox=one)
    at = [{'by': 'tcp', 'to': '192.0.2.7:7411'}, {'by': 'quic', 'to': 'x'}, {'by': 'tcp', 'to': '[2001:db8::7]:7411'}, {'by': 'tcp', 'to': 'node.example.org:443', 'since': 1}]
    card('at', (seal, [], ['192.0.2.7:7411', '[2001:db8::7]:7411', 'node.example.org:443']), at=at)
    for id, to in {'no-port': '192.0.2.7', 'port-zero': '192.0.2.7:0', 'port-too-high': '192.0.2.7:65536', 'port-of-words': 'a:b', 'no-host': ':80', 'six-without-brackets': '2001:db8::7:80',
                   'brackets-around-a-name': '[node]:80', 'space': 'a b:80', 'one-that-is-a-path': '../a:80'}.items():
        card('at-' + id, '!malformed', at=[{'by': 'tcp', 'to': to}])
    card('at-without-by', '!malformed', at=[{'to': '192.0.2.7:80'}])

    def path(id, expected, key=name('static'), now=T + HOUR, **more):
        members = {'v': '0.2', 'kind': 'path', 'from': name('node'), 'when': T, 'until': T + DAY, 'body': {'static': name('static')}, **more}
        case('path.' + id, 'path', expected, text=text({k: v for k, v in members.items() if v is not None}), key=key, now=now)

    path('good', name('node'))
    path('another-key', '!other', key=name('another'))
    path('ended', '!ended', now=T + 2 * DAY)
    path('ended-by-another-clock', name('node'), now=T + DAY + 9 * MINUTE)
    path('lasts-longer', '!late', until=T + 2 * DAY)
    path('said-ahead', '!late', when=T + DAY, until=T + 2 * DAY)
    path('said-ahead-by-another-clock', name('node'), when=T + HOUR + 9 * MINUTE)
    path('without-end', '!malformed', until=None)
    path('another-kind', '!malformed', kind='takes')
    path('without-static', '!malformed', body={})
    path('for-the-bus-inside-of-one', '!other', body={'static': name('static'), 'for': 'bus'})
    path('static-that-is-none', '!malformed', body={'static': 'abc'})

    chance = random.Random(20261227)
    nodes = [name(f'node {i}') for i in range(8)]

    def ways(id, self, home, inbox, own):
        case('way.' + id, 'way', ' '.join(way(self, home, inbox, own)), text='|'.join([self, home, ' '.join(inbox), ' '.join(own)]))

    ways('home-first', nodes[0], nodes[1], [nodes[2], nodes[3]], [nodes[4]])
    ways('nobody', nodes[0], '', [], [])
    ways('its-own-inbox', nodes[0], nodes[1], [nodes[1], nodes[2]], [])
    ways('the-one-that-asks', nodes[0], '', [nodes[0], nodes[2]], [nodes[0], nodes[4]])
    for i in range(20):
        some = lambda most: chance.sample(nodes, chance.randint(0, most))
        ways(f'by-chance-{i}', nodes[0], chance.choice(['', *nodes]), some(4), some(4))

    def forgetting(id, known, most):
        case('forgets.' + id, 'forgets', ' '.join(forgets(known, most)), text=''.join(f'{n} {s} {int(k)}\n' for n, s, k in known), now=most)

    forgetting('nobody', [(nodes[0], 0, False), (nodes[1], 90 * DAY, False)], 10)
    forgetting('silent', [(nodes[0], 90 * DAY + 1, False), (nodes[1], 90 * DAY + 1, True)], 10)
    forgetting('too-many', [(nodes[i], i * DAY, False) for i in range(5)], 3)
    forgetting('those-that-stay-count', [(nodes[i], i * DAY, i > 2) for i in range(5)], 3)
    forgetting('no-more-than-there-are', [(nodes[i], i * DAY, True) for i in range(5)], 3)
    for i in range(20):
        silences = chance.sample(range(0, 120), 12)
        forgetting(f'by-chance-{i}', [(name(f'known {k}'), s * DAY + k, chance.random() < .3) for k, s in enumerate(silences)], chance.randint(0, 12))

    secret = hashlib.sha256(b'openferry vectors: domain').digest()
    other = hashlib.sha256(b'openferry vectors: other domain').digest()
    for i, port in enumerate([7411, 1, 65535]):
        said = says(secret, port, bytes([i] * 8))
        case(f'says.{port}', 'says', said.hex(), key=secret.hex(), text=bytes([i] * 8).hex(), now=port)
        case(f'hears.{port}', 'hears', str(port), key=secret.hex(), text=said.hex())
        asks = says(secret, port, bytes([i] * 8), 1)
        case(f'says.{port}-and-asks', 'says', asks.hex(), key=secret.hex(), text=bytes([i] * 8).hex(), now=port + 65536)
        case(f'hears.{port}-and-asks', 'hears', f'{port}?', key=secret.hex(), text=asks.hex())
    good = says(secret, 7411, bytes(range(8)))
    changed = bytearray(good)
    changed[4] ^= 1
    turned = bytearray(good)
    turned[6] ^= 1
    case('hears.port-zero-asks', 'hears', '0?', key=secret.hex(), text=says(secret, 0, bytes(8), 1).hex())
    case('hears.port-zero', 'hears', '0', key=secret.hex(), text=says(secret, 0, bytes(8)).hex())
    for id, bytes_ in {'other-domain': says(other, 7411, bytes(range(8))), 'changed-port': bytes(changed), 'cut': good[:-1], 'longer': good + b'x', 'another-word': b'OFY2' + good[4:],
                       'made-to-ask': bytes(turned), 'asks-for-what-is-not-known': says(secret, 7411, bytes(8), 2), 'empty': b''}.items():
        case('hears.' + id, 'hears', 'nobody', key=secret.hex(), text=bytes_.hex())

    chance = bytes(range(40, 80))
    pairing = b'OFY1' + (7411).to_bytes(2, 'big') + bytes([1, 1]) + chance
    case('pairs.good', 'pairs', '7411', text=pairing.hex())
    case('pairs.where-nobody-can-come', 'pairs', '0', text=(pairing[:4] + bytes(2) + pairing[6:]).hex())
    for id, bytes_ in {'one-of-a-domain': good, 'asks-only': says(secret, 7411, bytes(8), 1), 'cut': pairing[:-1], 'another-word': b'OFY2' + pairing[4:], 'another-byte': pairing[:7] + b'\2' + pairing[8:],
                       'does-not-ask': pairing[:6] + b'\0' + pairing[7:]}.items():
        case('pairs.' + id, 'pairs', 'nobody', text=bytes_.hex())
    for i in range(8):
        a, b, x, y = (name(f'{w}{i}') for w in ('pairs', 'with', 'number', 'other number'))
        case(f'digits.{i}', 'digits', digits(a, x, b, y), text=f'{a} {x} {b} {y}')
        case(f'digits.{i}-from-the-other-side', 'digits', digits(a, x, b, y), text=f'{b} {y} {a} {x}')
    begins = next(i for i in range(1000) if digits(name('a'), name(f'n{i}'), name('b'), name('m')).startswith('0'))
    case('digits.six-of-them', 'digits', digits(name('a'), name(f'n{begins}'), name('b'), name('m')), text=f"{name('a')} {name(f'n{begins}')} {name('b')} {name('m')}")
    shared = hashlib.sha256(b'openferry vectors: line').digest()[:16]
    for a, b in ((name('one'), name('two')), (name('two'), name('one'))):
        case(f'by.{a[:4]}-to-{b[:4]}', 'by', hmac.new(shared, f'openferry pair\n{a}\n{b}\n'.encode(), hashlib.sha256).hexdigest(), key=shared.hex(), text=f'{a} {b}')
    small, great = sorted([name('one'), name('two')])
    for id, one, other in (('one-has-others', (small, 1, 0, 5), (great, 1, 1, 90)), ('the-other-has-others', (small, 1, 1, 90), (great, 1, 0, 5)), ('both-have-others', (small, 1, 0, 5), (great, 1, 0, 6)),
                           ('its-owner-is-elsewhere', (small, 0, 0, 5), (great, 1, 1, 6)), ('longer', (small, 1, 1, 5), (great, 1, 1, 6)), ('longer-is-the-first', (great, 1, 1, 7), (small, 1, 1, 6)),
                           ('at-once', (great, 1, 1, 6), (small, 1, 1, 6)), ('neither-has-a-key', (small, 0, 1, 5), (great, 0, 1, 6))):
        case('stays.' + id, 'stays', stays(one, other), text=' '.join(str(x) for x in (*one, *other)))
    me, other, third = name('one'), name('two'), name('three')
    for id, admin, lets, keeps, node, by in (
            ('owner', '', 1, 0, other, ''), ('owner-where-nobody-is-let-in', '', 0, 0, other, ''), ('a-stranger', '', 1, 0, third, ''), ('itself', '', 1, 0, me, ''),
            ('admin-of-no-domain', '', 0, 0, other, 'admin'), ('admin', other, 0, 0, other, 'admin'), ('admin-where-the-owner-is-let-in', other, 1, 0, other, 'admin'), ('admin-of-one-that-keeps-its-own', other, 1, 1, other, 'admin'),
            ('admin-of-another-node', me, 0, 0, other, 'admin'), ('admin-of-another-node-as-a-guest', me, 1, 0, other, 'admin'), ('owner-at-the-node-of-the-admin', other, 0, 0, other, ''),
            ('agent', other, 0, 0, other, 'agent:dev'), ('agent-as-a-guest', other, 1, 0, other, 'agent:dev'), ('agent-that-says-it-is-the-admin', other, 1, 0, other, 'agent:admin'), ('agent-without-a-name', '', 1, 0, other, 'agent:'),
            ('somebody-else', '', 1, 0, other, 'person')):
        given = (me, f'{me} {other}', admin, lets, keeps, node, by)
        case('seat.' + id, 'seat', seat(me, (me, other), admin, lets, keeps, node, by), text='|'.join(str(x) for x in given))
    made = {'node': name('one'), 'at': ['192.168.1.10:7411', '[fe80::1]:7411'], 'secret': shared.hex(), 'until': T + 5 * MINUTE}
    line = lambda id, expected, value: case('line.' + id, 'line', expected, text=value if isinstance(value, str) else carried(value), now=T)
    line('good', f"{made['node']}|{' '.join(made['at'])}|{made['secret']}|{made['until']}", made)
    line('with-a-member-that-is-not-known', f"{made['node']}|{' '.join(made['at'])}|{made['secret']}|{made['until']}", {**made, 'colour': 'red'})
    line('ended', '!ended', {**made, 'until': T - 11 * MINUTE})
    line('for-longer-than-one-is', '!late', {**made, 'until': T + DAY})
    for id, value in (('no-node', {**made, 'node': 'one'}), ('no-secret', {**made, 'secret': shared.hex()[:-2]}), ('nowhere', {**made, 'at': []}), ('no-object', b'[]'), ('no-line', 'https://example.org'), ('no-base64', 'openferry:{}')):
        line(id, '!malformed', value)
    for which in range(8):
        said = hashlib.sha256(f'openferry vectors: said {which}'.encode()).digest()[:12 if which < 2 else 32] + (b'' if which < 2 else bytes(range(100)))
        made = b'' if which < 2 else hashlib.sha256(f'openferry vectors: made {which}'.encode()).digest()
        case(f'keys.{which}', 'keys', keys(which, said, made).hex(), text=said.hex(), key=made.hex(), now=which)
    for i in range(3):
        shared, transcript = (hashlib.sha256(f'openferry vectors: {w} {i}'.encode()).digest() for w in ('shared', 'transcript'))
        case(f'token.{i}', 'token', token(shared, transcript).hex(), key=shared.hex(), text=transcript.hex())
    password, ident = hashlib.sha256(b'openferry vectors: check').hexdigest(), bytes(range(1, 13))

    def stun(id, datagram, at='192.0.2.7', port=4000, known=''):
        back = answered(datagram, at, port, known)
        where = f'[{at}]:{port}' if ':' in at else f'{at}:{port}'
        case('stun.' + id, 'stun', back.hex() if back else 'nobody', key=known, text=f'{datagram.hex()} {where}')

    plain, keyed = binding(ident), binding(ident, password)
    stun('asks-where-it-is', plain)
    stun('asks-where-it-is-by-ipv6', plain, '2001:db8::7', 65535)
    stun('a-check', keyed, known=password)
    stun('a-check-by-ipv6', keyed, '2001:db8::7', 7411, password)
    stun('a-check-of-another-secret', binding(ident, password + '0'), known=password)
    stun('a-check-with-another-name', binding(ident, password, username(password + '0')), known=password)
    stun('a-check-that-was-changed', keyed[:30] + bytes([keyed[30] ^ 1]) + keyed[31:], known=password)
    stun('a-check-of-what-is-not-known', keyed)
    stun('without-a-check-where-one-is-wanted', plain, known=password)
    stun('shorter-than-its-answer', message(0x0001, ident, b''))
    stun('an-answer', message(0x0101, ident, attribute(0x8022, b'openferry, asking for its address')))
    stun('another-cookie', plain[:4] + bytes(4) + plain[8:])
    stun('cut', plain[:-4])
    stun('says-more-than-there-is', message(0x0001, ident, attribute(0x8022, b'x' * 40)[:-8]))
    return out


def module(cases):
    def raw(value):
        return f'R"~~({value})~~"'
    rows = ''.join('    {' + ', '.join(f'.{n} = {c[n] if n == "now" else raw(c[n])}' for n in ('id', 'what', 'text', 'key', 'now', 'expected') if n in c) + '},\n' for c in cases)
    return f'''// Written by tools/vectors.py: what is given and what is to come of it (SPEC.md §11). Not to be edited.
export module openferry.vectors;

import std;

export namespace openferry {{

struct Vector {{
    std::string_view id, what, text, key;
    std::int64_t     now {{ 0 }};    // or the port, or how many are kept
    std::string_view expected;    // beginning with `!`: a fault
}};

inline constexpr Vector vectors[] = {{
{rows}}};

}}  // namespace openferry
'''


def main():
    here = pathlib.Path(__file__).resolve().parent.parent
    cases = vectors()
    files = {here / 'vectors.jsonl': ''.join(json.dumps(c, ensure_ascii=False) + '\n' for c in cases), here / 'src/vectors.cppm': module(cases)}
    stale = [f.name for f, value in files.items() if not f.exists() or f.read_text(encoding='utf-8') != value]
    if '--check' in sys.argv[1:]:
        sys.exit(f"stale: {', '.join(stale)}: run tools/vectors.py" if stale else 0)
    for file, value in files.items():
        file.write_text(value, encoding='utf-8', newline='\n')
    print(f'{len(cases)} vectors')


main()
