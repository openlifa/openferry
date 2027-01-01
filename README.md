# openferry

*I know who you are; how does what I say get to you* — wherever you are, whether or not you are there now, and whoever is
in between: letters that are kept until they are fetched, and paths between two nodes that know each other by name.

A standard of [OpenLifa](https://github.com/openlifa), beneath [openanet](https://github.com/openlifa/openanet) and above
nothing but [openself](https://github.com/openlifa/openself), whose signed statements it carries.

[![CI](https://github.com/openlifa/openferry/actions/workflows/ci.yml/badge.svg)](https://github.com/openlifa/openferry/actions/workflows/ci.yml)
[![spec](https://img.shields.io/badge/spec-0.1%20draft-blue)](SPEC.md)
[![code](https://img.shields.io/badge/code-Apache--2.0-green)](LICENSE)
[![text](https://img.shields.io/badge/text-CC%20BY--SA%204.0-lightgrey)](LICENSE-SPEC)

```
 one's node ──► a node that keeps letters for the other ◄── the other's node, when it is there
     └──────── or a path: direct, over TCP or datagrams, or through a node both reach ────────┘
```

Every node is a whole network: one computer alone, a home, an office, a rented server. There is no list of all, no node
everybody begins with, and none that has to be there. Who carries a letter sees to whom it goes, and not from whom or what.

| Path | What it holds |
|---|---|
| [SPEC.md](SPEC.md) | the specification (normative): nodes, letters, paths over TCP, datagrams and relays, contacts, finding one's own on a link |
| [vectors.jsonl](vectors.jsonl) | what is given and what is to come of it, for an implementation in any language |
| [src/](src/) | the words and bounds as a C++ module, `openferry` (`openlifa.openferry = "0.2.0"`), and the check of an implementation, `openferry.conformance` |
| [tools/vectors.py](tools/vectors.py) | writes the vectors |

An implementation: [oferry](https://github.com/luban-os/oferry).

## What it is not

- Not a search: somebody one has not met is not found.
- Not a measure of trust, and not a permission: to know somebody lets them write, and nothing else.

## Build and test

```bash
mcpp test
python3 -I tools/vectors.py --check
```

## License

The code is [Apache-2.0](LICENSE), the specification's text [CC BY-SA 4.0](LICENSE-SPEC).
