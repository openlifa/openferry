// Written by tools/vectors.py: what is given and what is to come of it (SPEC.md §11). Not to be edited.
export module openferry.vectors;

import std;

export namespace openferry {

struct Vector {
    std::string_view id, what, text, key;
    std::int64_t     now { 0 };    // or the port, or how many are kept
    std::string_view expected;    // beginning with `!`: a fault
};

inline constexpr Vector vectors[] = {
    {.id = R"~~(letter.good)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":1000})~~", .now = 1790000000000, .expected = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724)~~"},
    {.id = R"~~(letter.member-that-is-not-known)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":1000,"colour":{"red":1}})~~", .now = 1790000000000, .expected = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724)~~"},
    {.id = R"~~(letter.as-large-as-one-is)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":262144})~~", .now = 1790000000000, .expected = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724)~~"},
    {.id = R"~~(letter.larger)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":262145})~~", .now = 1790000000000, .expected = R"~~(!size)~~"},
    {.id = R"~~(letter.empty)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":0})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(letter.ended)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1789913600000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":1000})~~", .now = 1790000000000, .expected = R"~~(!ended)~~"},
    {.id = R"~~(letter.ended-by-another-clock)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1789999460000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":1000})~~", .now = 1790000000000, .expected = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724)~~"},
    {.id = R"~~(letter.as-long-as-one-is)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1791210140000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":1000})~~", .now = 1790000000000, .expected = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724)~~"},
    {.id = R"~~(letter.longer)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1791296000000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":1000})~~", .now = 1790000000000, .expected = R"~~(!late)~~"},
    {.id = R"~~(letter.another-version)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"9","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":1000})~~", .now = 1790000000000, .expected = R"~~(!version)~~"},
    {.id = R"~~(letter.to-many)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":["71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1"],"until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":1000})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(letter.to-no-name)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"one","until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":1000})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(letter.no-key)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1790086400000,"size":1000})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(letter.key-in-capitals)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1790086400000,"key":"547C6F7A6813F28CEF834700D14085D87A90BA0CF3B232E20C0755C55EF46190","size":1000})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(letter.no-size)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190"})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(letter.size-of-words)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":"1000"})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(letter.no-until)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":1000})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(letter.twice)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1","to":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","to":"45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1","until":1790086400000,"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","size":9})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(letter.no-object)~~", .what = R"~~(letter)~~", .text = R"~~([])~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(letter.no-json)~~", .what = R"~~(letter)~~", .text = R"~~({"v":"0.1")~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.seal-alone)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000}})~~", .now = 1790000000000, .expected = R"~~(547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190||)~~"},
    {.id = R"~~(card.inbox)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"inbox":["71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724","45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1"]})~~", .now = 1790000000000, .expected = R"~~(547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|)~~"},
    {.id = R"~~(card.no-seal)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"inbox":["71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724"]})~~", .now = 1790000000000, .expected = R"~~(!closed)~~"},
    {.id = R"~~(card.seal-that-has-ended)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"inbox":["71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724"]})~~", .now = 1790172800000, .expected = R"~~(|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|)~~"},
    {.id = R"~~(card.seal-ended-by-another-clock)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000}})~~", .now = 1790086940000, .expected = R"~~(547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190||)~~"},
    {.id = R"~~(card.seal-without-key)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"until":1790086400000}})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.seal-without-end)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190"}})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.inbox-that-is-no-name)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"inbox":["one"]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.inbox-that-is-no-list)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"inbox":"71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724"})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.at)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"by":"tcp","to":"192.0.2.7:7411"},{"by":"quic","to":"x"},{"by":"tcp","to":"[2001:db8::7]:7411"},{"by":"tcp","to":"node.example.org:443","since":1}]})~~", .now = 1790000000000, .expected = R"~~(547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190||192.0.2.7:7411 [2001:db8::7]:7411 node.example.org:443)~~"},
    {.id = R"~~(card.at-no-port)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"by":"tcp","to":"192.0.2.7"}]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.at-port-zero)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"by":"tcp","to":"192.0.2.7:0"}]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.at-port-too-high)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"by":"tcp","to":"192.0.2.7:65536"}]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.at-port-of-words)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"by":"tcp","to":"a:b"}]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.at-no-host)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"by":"tcp","to":":80"}]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.at-six-without-brackets)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"by":"tcp","to":"2001:db8::7:80"}]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.at-brackets-around-a-name)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"by":"tcp","to":"[node]:80"}]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.at-space)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"by":"tcp","to":"a b:80"}]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.at-one-that-is-a-path)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"by":"tcp","to":"../a:80"}]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(card.at-without-by)~~", .what = R"~~(card)~~", .text = R"~~({"n":1,"seal":{"key":"547c6f7a6813f28cef834700d14085d87a90ba0cf3b232e20c0755c55ef46190","until":1790086400000},"at":[{"to":"192.0.2.7:80"}]})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(path.good)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790000000000,"until":1790086400000,"body":{"static":"d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5"}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790003600000, .expected = R"~~(9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570)~~"},
    {.id = R"~~(path.another-key)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790000000000,"until":1790086400000,"body":{"static":"d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5"}})~~", .key = R"~~(e92f41f4711fac2e4f556e0c0ce193081c24a4af4a9c91be308896754960970a)~~", .now = 1790003600000, .expected = R"~~(!other)~~"},
    {.id = R"~~(path.ended)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790000000000,"until":1790086400000,"body":{"static":"d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5"}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790172800000, .expected = R"~~(!ended)~~"},
    {.id = R"~~(path.ended-by-another-clock)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790000000000,"until":1790086400000,"body":{"static":"d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5"}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790086940000, .expected = R"~~(9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570)~~"},
    {.id = R"~~(path.lasts-longer)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790000000000,"until":1790172800000,"body":{"static":"d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5"}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790003600000, .expected = R"~~(!late)~~"},
    {.id = R"~~(path.said-ahead)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790086400000,"until":1790172800000,"body":{"static":"d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5"}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790003600000, .expected = R"~~(!late)~~"},
    {.id = R"~~(path.said-ahead-by-another-clock)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790004140000,"until":1790086400000,"body":{"static":"d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5"}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790003600000, .expected = R"~~(9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570)~~"},
    {.id = R"~~(path.without-end)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790000000000,"body":{"static":"d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5"}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790003600000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(path.another-kind)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"takes","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790000000000,"until":1790086400000,"body":{"static":"d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5"}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790003600000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(path.without-static)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790000000000,"until":1790086400000,"body":{}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790003600000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(path.for-the-bus-inside-of-one)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790000000000,"until":1790086400000,"body":{"static":"d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5","for":"bus"}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790003600000, .expected = R"~~(!other)~~"},
    {.id = R"~~(path.static-that-is-none)~~", .what = R"~~(path)~~", .text = R"~~({"v":"0.2","kind":"path","from":"9cecc5d55e3c419a4bc127c873682696a5c47a63a83362ce6294d91a63c1f570","when":1790000000000,"until":1790086400000,"body":{"static":"abc"}})~~", .key = R"~~(d74abb0ff3786c1f625380e22ae66353cf55c3b7a9ebb0167cb4648c30045ce5)~~", .now = 1790003600000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(way.home-first)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261|edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef|e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~", .expected = R"~~(7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~"},
    {.id = R"~~(way.nobody)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|||)~~", .expected = R"~~()~~"},
    {.id = R"~~(way.its-own-inbox)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261|7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4|)~~", .expected = R"~~(7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4)~~"},
    {.id = R"~~(way.the-one-that-asks)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842||7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4|7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~", .expected = R"~~(edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~"},
    {.id = R"~~(way.by-chance-0)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842||86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4)~~", .expected = R"~~(86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4)~~"},
    {.id = R"~~(way.by-chance-1)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6|7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6|e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~", .expected = R"~~(86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~"},
    {.id = R"~~(way.by-chance-2)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6|42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9|)~~", .expected = R"~~(86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9)~~"},
    {.id = R"~~(way.by-chance-3)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef|42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9|1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~", .expected = R"~~(cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93)~~"},
    {.id = R"~~(way.by-chance-4)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261||7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4)~~", .expected = R"~~(7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4)~~"},
    {.id = R"~~(way.by-chance-5)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93||e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~", .expected = R"~~(1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93 e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~"},
    {.id = R"~~(way.by-chance-6)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93|edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93|cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9)~~", .expected = R"~~(1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9)~~"},
    {.id = R"~~(way.by-chance-7)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93|1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70 7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93 e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~", .expected = R"~~(1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~"},
    {.id = R"~~(way.by-chance-8)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261||e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~", .expected = R"~~(7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~"},
    {.id = R"~~(way.by-chance-9)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6|86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6|e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70 86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~", .expected = R"~~(86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~"},
    {.id = R"~~(way.by-chance-10)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261|42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93)~~", .expected = R"~~(7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93)~~"},
    {.id = R"~~(way.by-chance-11)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4||7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93)~~", .expected = R"~~(edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93)~~"},
    {.id = R"~~(way.by-chance-12)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261|42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9|edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~", .expected = R"~~(7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~"},
    {.id = R"~~(way.by-chance-13)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef|86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261|86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~", .expected = R"~~(cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261)~~"},
    {.id = R"~~(way.by-chance-14)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9|cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~", .expected = R"~~(7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~"},
    {.id = R"~~(way.by-chance-15)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93 7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842)~~", .expected = R"~~(edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6 1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93)~~"},
    {.id = R"~~(way.by-chance-16)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93|42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93|cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842)~~", .expected = R"~~(1a46bfda8f2c44ba5e269e09fe064e327002a211a4ee818c61096ce9d7cf6b93 42355aa3f44a9c803c90fa2e7689671a6c9597de66f0d19826fc929a4f63efc9 7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef)~~"},
    {.id = R"~~(way.by-chance-17)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef|7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70|86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6)~~", .expected = R"~~(cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70 86b13d9490fa15633970579e306f617debc28e5d883fe0a1025dfe10e60254e6)~~"},
    {.id = R"~~(way.by-chance-18)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70||)~~", .expected = R"~~(e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~"},
    {.id = R"~~(way.by-chance-19)~~", .what = R"~~(way)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842|7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261|cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4|)~~", .expected = R"~~(7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4)~~"},
    {.id = R"~~(forgets.nobody)~~", .what = R"~~(forgets)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 0 0
7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 7776000000 0
)~~", .now = 10, .expected = R"~~()~~"},
    {.id = R"~~(forgets.silent)~~", .what = R"~~(forgets)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 7776000001 0
7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 7776000001 1
)~~", .now = 10, .expected = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842)~~"},
    {.id = R"~~(forgets.too-many)~~", .what = R"~~(forgets)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 0 0
7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 86400000 0
edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 172800000 0
cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 259200000 0
e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70 345600000 0
)~~", .now = 3, .expected = R"~~(cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70)~~"},
    {.id = R"~~(forgets.those-that-stay-count)~~", .what = R"~~(forgets)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 0 0
7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 86400000 0
edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 172800000 0
cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 259200000 1
e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70 345600000 1
)~~", .now = 3, .expected = R"~~(7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4)~~"},
    {.id = R"~~(forgets.no-more-than-there-are)~~", .what = R"~~(forgets)~~", .text = R"~~(7d06ba4cafd3e6ce9f72b0fd233b2b3f3b30bbf8007af6484f0bddc5d2832842 0 1
7c9a79db0fb3957d5573e11566549bfa1aae5a8b82fdb329c447303951e2e261 86400000 1
edf5b219b77cf973c7b235c6270beb6a603f05277b6008fdc7f4a96204a147a4 172800000 1
cc9645095fca4de47ba414924b7d19b78cbd911ebcdcd063d18450da625a5aef 259200000 1
e0eec099a9e2b0796e7f3c14f92f798957c7955ee8c3ceb8eaceb384a7df8a70 345600000 1
)~~", .now = 3, .expected = R"~~()~~"},
    {.id = R"~~(forgets.by-chance-0)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 3369600000 1
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 3456000001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 3024000002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 3888000003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 5270400004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 8985600005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 9244800006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 1728000007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 9676800008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 7257600009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 7776000010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 1814400011 0
)~~", .now = 3, .expected = R"~~(072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e)~~"},
    {.id = R"~~(forgets.by-chance-1)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 5097600000 1
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 3801600001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 9676800002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 6048000003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 3542400004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 6220800005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 8121600006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 3369600007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 2505600008 1
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 3628800009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 1900800010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 9849600011 0
)~~", .now = 9, .expected = R"~~(296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08)~~"},
    {.id = R"~~(forgets.by-chance-2)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 1900800000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 1814400001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 3888000002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 172800003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 8121600004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 3369600005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 5443200006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 7603200007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 6998400008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 4147200009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 86400010 1
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 6048000011 1
)~~", .now = 6, .expected = R"~~(3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e)~~"},
    {.id = R"~~(forgets.by-chance-3)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 2505600000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 4147200001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 5529600002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 2764800003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 7430400004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 5 1
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 1814400006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 1123200007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 6134400008 1
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 6393600009 1
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 691200010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 3628800011 0
)~~", .now = 1, .expected = R"~~(072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699)~~"},
    {.id = R"~~(forgets.by-chance-4)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 3369600000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 8553600001 1
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 2246400002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 1987200003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 2073600004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 432000005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 2937600006 1
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 3974400007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 3196800008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 5875200009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 3456000010 1
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 1296000011 0
)~~", .now = 12, .expected = R"~~()~~"},
    {.id = R"~~(forgets.by-chance-5)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 10195200000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 3196800001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 518400002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 864000003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 4492800004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 6739200005 1
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 1123200006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 8208000007 1
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 2764800008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 9 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 777600010 1
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 1900800011 0
)~~", .now = 0, .expected = R"~~(072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699)~~"},
    {.id = R"~~(forgets.by-chance-6)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 8899200000 1
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 10195200001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 1900800002 1
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 7776000003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 2419200004 1
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 3456000005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 9763200006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 5788800007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 3801600008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 8640000009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 7689600010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 2160000011 0
)~~", .now = 9, .expected = R"~~(072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5)~~"},
    {.id = R"~~(forgets.by-chance-7)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 4752000000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 8208000001 1
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 3110400002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 259200003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 4492800004 1
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 8899200005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 2505600006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 1900800007 1
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 4665600008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 3196800009 1
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 9072000010 1
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 5788800011 1
)~~", .now = 12, .expected = R"~~(0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2)~~"},
    {.id = R"~~(forgets.by-chance-8)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 2505600000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 3456000001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 8899200002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 9676800003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 9590400004 1
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 3196800005 1
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 6652800006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 9417600007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 432000008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 9331200009 1
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 1468800010 1
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 10108800011 0
)~~", .now = 9, .expected = R"~~(296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2)~~"},
    {.id = R"~~(forgets.by-chance-9)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 6048000000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 3974400001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 8812800002 1
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 9849600003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 4924800004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 691200005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 9158400006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 8294400007 1
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 1987200008 1
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 7516800009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 950400010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 518400011 0
)~~", .now = 4, .expected = R"~~(072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699)~~"},
    {.id = R"~~(forgets.by-chance-10)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 345600000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 777600001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 5270400002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8812800003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 1296000004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 7689600005 1
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 3542400006 1
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 6393600007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 5961600008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 1900800009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 5529600010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 6220800011 0
)~~", .now = 4, .expected = R"~~(296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e)~~"},
    {.id = R"~~(forgets.by-chance-11)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 691200000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 259200001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 1296000002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 864000003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 7776000004 1
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 9590400005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 3715200006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 7171200007 1
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 8640000008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 6220800009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 10022400010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 7516800011 0
)~~", .now = 6, .expected = R"~~(0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e)~~"},
    {.id = R"~~(forgets.by-chance-12)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 2505600000 1
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 7862400001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 7430400002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8812800003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 1641600004 1
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 8294400005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 691200006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 345600007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 172800008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 9244800009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 3456000010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 1382400011 0
)~~", .now = 12, .expected = R"~~(072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5)~~"},
    {.id = R"~~(forgets.by-chance-13)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 6393600000 1
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 3974400001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 5097600002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 3456000003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 5011200004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 9331200005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 6652800006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 9244800007 1
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 2332800008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 5702400009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 5616000010 1
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 1209600011 0
)~~", .now = 6, .expected = R"~~(072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5)~~"},
    {.id = R"~~(forgets.by-chance-14)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 4320000000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 1641600001 1
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 2246400002 1
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8380800003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 9590400004 1
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 518400005 1
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 7430400006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 1555200007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 9676800008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 6220800009 1
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 1123200010 1
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 1900800011 0
)~~", .now = 8, .expected = R"~~(4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699)~~"},
    {.id = R"~~(forgets.by-chance-15)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 2678400000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 2419200001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 7430400002 1
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8640000003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 259200004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 9417600005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 9936000006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 7344000007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 5616000008 1
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 1296000009 1
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 2505600010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 8467200011 1
)~~", .now = 9, .expected = R"~~(0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2)~~"},
    {.id = R"~~(forgets.by-chance-16)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 691200000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 9936000001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 432000002 1
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 2246400003 1
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 2073600004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 2937600005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 8640000006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 7430400007 1
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 9676800008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 3542400009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 10108800010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 5184000011 0
)~~", .now = 7, .expected = R"~~(072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e)~~"},
    {.id = R"~~(forgets.by-chance-17)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 7689600000 1
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 5875200001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 8985600002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 3024000003 1
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 8467200004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 5702400005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 6652800006 1
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 5616000007 1
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 8208000008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 5529600009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 5356800010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 8294400011 0
)~~", .now = 6, .expected = R"~~(072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e)~~"},
    {.id = R"~~(forgets.by-chance-18)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 2160000000 1
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 5529600001 1
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 1987200002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 7257600003 1
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 6825600004 1
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 6480000005 0
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 4665600006 0
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 9936000007 0
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 6048000008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 3801600009 1
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 5270400010 0
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 7603200011 1
)~~", .now = 11, .expected = R"~~(3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56)~~"},
    {.id = R"~~(forgets.by-chance-19)~~", .what = R"~~(forgets)~~", .text = R"~~(ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699 5184000000 0
072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 6048000001 0
3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 9849600002 0
55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 2332800003 0
53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 7862400004 0
0cb30d00d3b204c512279da391d57a45afc0857f78b70a685004e4059d5a93c2 3542400005 1
4e9c29dfe6044436dca264c68dc0b39a89727465667802bad749b9c247a17c08 1555200006 1
3782440dbcfc28e3a92811ce3644f446f5d64ad345f20cff7e3ccdf0e5864f56 6307200007 1
e3100acecf0996aba97dbecb74844bb28a26da384695d23c9d26213e4669fb3e 1468800008 0
8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 7776000009 0
a4f8ee1ebf29b6a3fc9d4bbbbcce7f3bb72cd57750b75bb62dd94c89f6816c81 9590400010 1
296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 9331200011 0
)~~", .now = 5, .expected = R"~~(072fecf6b64beebb878395e93b71817c7cf51b29e301f569dfc40fde854309f5 296b436bb97f14eb6c0465938548c7338bd26914ec8f3ff1f9244e252397d821 3094671e448b8d7fbb91e912c85715ea03b8ffc8483772be2a8458eae803f239 53b91926208197a82ee687075a57449c6e7c24e64d3f89d146b01744234171aa 55f5c0a359a01fbd7cc9cf5b41038f1e045d2c436226e876bc36e985c7b006f2 8eb94eda2cbed80272ad6d5cf8103a10a83f65b3329056574a5d9ba0a773a1e5 ec092238073614d134f8e6a143b7107fa5e976f52fc5aa68013a5b625fe44699)~~"},
    {.id = R"~~(says.7411)~~", .what = R"~~(says)~~", .text = R"~~(0000000000000000)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .now = 7411, .expected = R"~~(4f4659311cf3000000000000000000004ec89d815d93325a7219c822525f925308745b6a0c835d01bd6929612367a4d6)~~"},
    {.id = R"~~(hears.7411)~~", .what = R"~~(hears)~~", .text = R"~~(4f4659311cf3000000000000000000004ec89d815d93325a7219c822525f925308745b6a0c835d01bd6929612367a4d6)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(7411)~~"},
    {.id = R"~~(says.7411-and-asks)~~", .what = R"~~(says)~~", .text = R"~~(0000000000000000)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .now = 72947, .expected = R"~~(4f4659311cf30100000000000000000038f71952bb27778dd774d883ec8b05671ba070dd0104c3b20c4e46de24207e91)~~"},
    {.id = R"~~(hears.7411-and-asks)~~", .what = R"~~(hears)~~", .text = R"~~(4f4659311cf30100000000000000000038f71952bb27778dd774d883ec8b05671ba070dd0104c3b20c4e46de24207e91)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(7411?)~~"},
    {.id = R"~~(says.1)~~", .what = R"~~(says)~~", .text = R"~~(0101010101010101)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .now = 1, .expected = R"~~(4f46593100010000010101010101010152549f52c067401d92b10a73247fd327cb4589e32480682c2cf5cf82cc19fddd)~~"},
    {.id = R"~~(hears.1)~~", .what = R"~~(hears)~~", .text = R"~~(4f46593100010000010101010101010152549f52c067401d92b10a73247fd327cb4589e32480682c2cf5cf82cc19fddd)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(1)~~"},
    {.id = R"~~(says.1-and-asks)~~", .what = R"~~(says)~~", .text = R"~~(0101010101010101)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .now = 65537, .expected = R"~~(4f4659310001010001010101010101019567b752343e2e297b5722d62990d3da6a318addd6998c4da8bd03cb01d52d91)~~"},
    {.id = R"~~(hears.1-and-asks)~~", .what = R"~~(hears)~~", .text = R"~~(4f4659310001010001010101010101019567b752343e2e297b5722d62990d3da6a318addd6998c4da8bd03cb01d52d91)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(1?)~~"},
    {.id = R"~~(says.65535)~~", .what = R"~~(says)~~", .text = R"~~(0202020202020202)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .now = 65535, .expected = R"~~(4f465931ffff00000202020202020202d942d46d02a6bdf28f54df33e9ce054ed4630ef2c7aae7d4ff3ebc6d57bb89e0)~~"},
    {.id = R"~~(hears.65535)~~", .what = R"~~(hears)~~", .text = R"~~(4f465931ffff00000202020202020202d942d46d02a6bdf28f54df33e9ce054ed4630ef2c7aae7d4ff3ebc6d57bb89e0)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(65535)~~"},
    {.id = R"~~(says.65535-and-asks)~~", .what = R"~~(says)~~", .text = R"~~(0202020202020202)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .now = 131071, .expected = R"~~(4f465931ffff010002020202020202029b005ee934baabc1057665307589fcfb5f283aad7ec42d81f8afec8669b056bc)~~"},
    {.id = R"~~(hears.65535-and-asks)~~", .what = R"~~(hears)~~", .text = R"~~(4f465931ffff010002020202020202029b005ee934baabc1057665307589fcfb5f283aad7ec42d81f8afec8669b056bc)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(65535?)~~"},
    {.id = R"~~(hears.port-zero-asks)~~", .what = R"~~(hears)~~", .text = R"~~(4f465931000001000000000000000000ad1fc52c6cc5fcb974a198725b3a3480235a18c51489109dc41b5d2412ff875a)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(0?)~~"},
    {.id = R"~~(hears.port-zero)~~", .what = R"~~(hears)~~", .text = R"~~(4f46593100000000000000000000000090abd43a48acb5b19302657b0035cf44b3452e1d1d5574484e71441b50d37766)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(0)~~"},
    {.id = R"~~(hears.other-domain)~~", .what = R"~~(hears)~~", .text = R"~~(4f4659311cf300000001020304050607984010833a9e063f49ca50f887d61fba8bde590ab842a8e93c0649847a57fcf2)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(hears.changed-port)~~", .what = R"~~(hears)~~", .text = R"~~(4f4659311df30000000102030405060729e4e1fb1f22b807b4b6a05aa818f2972b5f6f4f71a5e03cb05aa7f23de267b4)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(hears.cut)~~", .what = R"~~(hears)~~", .text = R"~~(4f4659311cf30000000102030405060729e4e1fb1f22b807b4b6a05aa818f2972b5f6f4f71a5e03cb05aa7f23de267)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(hears.longer)~~", .what = R"~~(hears)~~", .text = R"~~(4f4659311cf30000000102030405060729e4e1fb1f22b807b4b6a05aa818f2972b5f6f4f71a5e03cb05aa7f23de267b478)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(hears.another-word)~~", .what = R"~~(hears)~~", .text = R"~~(4f4659321cf30000000102030405060729e4e1fb1f22b807b4b6a05aa818f2972b5f6f4f71a5e03cb05aa7f23de267b4)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(hears.made-to-ask)~~", .what = R"~~(hears)~~", .text = R"~~(4f4659311cf30100000102030405060729e4e1fb1f22b807b4b6a05aa818f2972b5f6f4f71a5e03cb05aa7f23de267b4)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(hears.asks-for-what-is-not-known)~~", .what = R"~~(hears)~~", .text = R"~~(4f4659311cf302000000000000000000ec5986a97890b3a42648fa5b2c1820ec5079d15f3b5a4b753a091b1236cc88f1)~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(hears.empty)~~", .what = R"~~(hears)~~", .text = R"~~()~~", .key = R"~~(10526d1f787865568293af4a7c276bf6d1ed2448863d3ae5b3c4faf549e06054)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(pairs.good)~~", .what = R"~~(pairs)~~", .text = R"~~(4f4659311cf3010128292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f)~~", .expected = R"~~(7411)~~"},
    {.id = R"~~(pairs.where-nobody-can-come)~~", .what = R"~~(pairs)~~", .text = R"~~(4f4659310000010128292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f)~~", .expected = R"~~(0)~~"},
    {.id = R"~~(pairs.one-of-a-domain)~~", .what = R"~~(pairs)~~", .text = R"~~(4f4659311cf30000000102030405060729e4e1fb1f22b807b4b6a05aa818f2972b5f6f4f71a5e03cb05aa7f23de267b4)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(pairs.asks-only)~~", .what = R"~~(pairs)~~", .text = R"~~(4f4659311cf30100000000000000000038f71952bb27778dd774d883ec8b05671ba070dd0104c3b20c4e46de24207e91)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(pairs.cut)~~", .what = R"~~(pairs)~~", .text = R"~~(4f4659311cf3010128292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(pairs.another-word)~~", .what = R"~~(pairs)~~", .text = R"~~(4f4659321cf3010128292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(pairs.another-byte)~~", .what = R"~~(pairs)~~", .text = R"~~(4f4659311cf3010228292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(pairs.does-not-ask)~~", .what = R"~~(pairs)~~", .text = R"~~(4f4659311cf3000128292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f)~~", .expected = R"~~(nobody)~~"},
    {.id = R"~~(digits.0)~~", .what = R"~~(digits)~~", .text = R"~~(acd50059fd658a0965612381b1684af418c27e2fba422d2025f13e3e0611d6a2 52df65e846a30edcd196e5a0d7974b8ff6a5f2fec26b0adbb25edd5120e5dcb3 f6fa7add4bf458b12f5ed2c2733c4ff794ffa54b91c9566444d246ecf075adc8 44df79c69234dd8d6a9930dfc5947d8f27f9d56867bb5b9b1f8d0e9f4b96d4c4)~~", .expected = R"~~(197164)~~"},
    {.id = R"~~(digits.0-from-the-other-side)~~", .what = R"~~(digits)~~", .text = R"~~(f6fa7add4bf458b12f5ed2c2733c4ff794ffa54b91c9566444d246ecf075adc8 44df79c69234dd8d6a9930dfc5947d8f27f9d56867bb5b9b1f8d0e9f4b96d4c4 acd50059fd658a0965612381b1684af418c27e2fba422d2025f13e3e0611d6a2 52df65e846a30edcd196e5a0d7974b8ff6a5f2fec26b0adbb25edd5120e5dcb3)~~", .expected = R"~~(197164)~~"},
    {.id = R"~~(digits.1)~~", .what = R"~~(digits)~~", .text = R"~~(665407edb51cd9925bde66f776bb1d109c9e8625e656fcafcba6991d7a10cbde 845b3b63ff56b9fc71a54ddeed19d203dcaa6b73f4fcc7882bd78f368062e75a 500ec8ae89e338084d4e784f310a8754c08120f5468c29c11a580329c4149e92 d08c0f21b30541e777179a384b5ed52c401e7be98bf04e5708a8e5081a6ef196)~~", .expected = R"~~(933571)~~"},
    {.id = R"~~(digits.1-from-the-other-side)~~", .what = R"~~(digits)~~", .text = R"~~(500ec8ae89e338084d4e784f310a8754c08120f5468c29c11a580329c4149e92 d08c0f21b30541e777179a384b5ed52c401e7be98bf04e5708a8e5081a6ef196 665407edb51cd9925bde66f776bb1d109c9e8625e656fcafcba6991d7a10cbde 845b3b63ff56b9fc71a54ddeed19d203dcaa6b73f4fcc7882bd78f368062e75a)~~", .expected = R"~~(933571)~~"},
    {.id = R"~~(digits.2)~~", .what = R"~~(digits)~~", .text = R"~~(9cb428c8a3709b5a94456eaad686981efd9050a9c89ff22240158ee2d74f97dc 2c4c8fb6ce06b7ac696dd3a54b272dfb248bb1800ad1e05c4789697cee03d8b1 7d1d3ac0938a3883ae4806542b7423cceeeb89dfaa45e7f74c41d906affaadc4 6d8e9fa73ae35e727333e4f41e06158369f2158c18ca29029f171722af856f51)~~", .expected = R"~~(209845)~~"},
    {.id = R"~~(digits.2-from-the-other-side)~~", .what = R"~~(digits)~~", .text = R"~~(7d1d3ac0938a3883ae4806542b7423cceeeb89dfaa45e7f74c41d906affaadc4 6d8e9fa73ae35e727333e4f41e06158369f2158c18ca29029f171722af856f51 9cb428c8a3709b5a94456eaad686981efd9050a9c89ff22240158ee2d74f97dc 2c4c8fb6ce06b7ac696dd3a54b272dfb248bb1800ad1e05c4789697cee03d8b1)~~", .expected = R"~~(209845)~~"},
    {.id = R"~~(digits.3)~~", .what = R"~~(digits)~~", .text = R"~~(b084a72bc26b324c93dd526c5c90ffe805d2fbb6d94eabb8c0ffae3753b9969c 90aa59a9e7400879d08752d2f0c1e6bd3207bfd0b2692ea37f3f86cde1052a80 28ec05b49779801f87edec8ca1de61a8db889ae77bec7bb8457bccce2cc7e56b 8cf3922e31e324a2708cb22f6cf7e2e80e93a22a9b984459db46288e6185fa4e)~~", .expected = R"~~(664845)~~"},
    {.id = R"~~(digits.3-from-the-other-side)~~", .what = R"~~(digits)~~", .text = R"~~(28ec05b49779801f87edec8ca1de61a8db889ae77bec7bb8457bccce2cc7e56b 8cf3922e31e324a2708cb22f6cf7e2e80e93a22a9b984459db46288e6185fa4e b084a72bc26b324c93dd526c5c90ffe805d2fbb6d94eabb8c0ffae3753b9969c 90aa59a9e7400879d08752d2f0c1e6bd3207bfd0b2692ea37f3f86cde1052a80)~~", .expected = R"~~(664845)~~"},
    {.id = R"~~(digits.4)~~", .what = R"~~(digits)~~", .text = R"~~(9db12873bac646799907efda11cc9572805abc1faf2905f2a0dd6907d422603f fc4501da9670e166fca86e45dcc69241bcdb8f48e7ef3a6de2eaa09d4af726fd ed7401bd28ac9cfc6b0283df71a52c3f9fe02d716cff353d92e7c9d17787546f e4ddd8ed9d363fd20e6d7e868d1c42911d5c36161e5d53a0982aa2e834cf45ef)~~", .expected = R"~~(025821)~~"},
    {.id = R"~~(digits.4-from-the-other-side)~~", .what = R"~~(digits)~~", .text = R"~~(ed7401bd28ac9cfc6b0283df71a52c3f9fe02d716cff353d92e7c9d17787546f e4ddd8ed9d363fd20e6d7e868d1c42911d5c36161e5d53a0982aa2e834cf45ef 9db12873bac646799907efda11cc9572805abc1faf2905f2a0dd6907d422603f fc4501da9670e166fca86e45dcc69241bcdb8f48e7ef3a6de2eaa09d4af726fd)~~", .expected = R"~~(025821)~~"},
    {.id = R"~~(digits.5)~~", .what = R"~~(digits)~~", .text = R"~~(de855d28aa5e2d5b5a62c1ecf33ab91af4d0271e0edc9e046d6158ab4902a14a 1028d0073e86995897e76727e15a733ee599493fbb8bae76c86e06515f8a4945 b9d809ed4c217c7ec2e5d85bb67d8dc233245e8c8c4503fec0285e9138fd0779 73aea04d6bb02fb7c052854928791dcc4c212883521674ab4fd510386c277b2a)~~", .expected = R"~~(867957)~~"},
    {.id = R"~~(digits.5-from-the-other-side)~~", .what = R"~~(digits)~~", .text = R"~~(b9d809ed4c217c7ec2e5d85bb67d8dc233245e8c8c4503fec0285e9138fd0779 73aea04d6bb02fb7c052854928791dcc4c212883521674ab4fd510386c277b2a de855d28aa5e2d5b5a62c1ecf33ab91af4d0271e0edc9e046d6158ab4902a14a 1028d0073e86995897e76727e15a733ee599493fbb8bae76c86e06515f8a4945)~~", .expected = R"~~(867957)~~"},
    {.id = R"~~(digits.6)~~", .what = R"~~(digits)~~", .text = R"~~(b296d348e71bcf5aa92354d8dd0b1cd52b5cc5c2336fe812a1d984d6573cc1ca 3b247b89b42bccafa5df6361f83f014ab3bd2fb1c17d3cbf36ddf46a013d0094 4686947afd4913a6ad03b1f08fe38e94d7c3978c0ef76e4bafe7553b55a3766d a69b63e0133aa52fe21121360eebddecde94f2bafc265c873995874148423088)~~", .expected = R"~~(743083)~~"},
    {.id = R"~~(digits.6-from-the-other-side)~~", .what = R"~~(digits)~~", .text = R"~~(4686947afd4913a6ad03b1f08fe38e94d7c3978c0ef76e4bafe7553b55a3766d a69b63e0133aa52fe21121360eebddecde94f2bafc265c873995874148423088 b296d348e71bcf5aa92354d8dd0b1cd52b5cc5c2336fe812a1d984d6573cc1ca 3b247b89b42bccafa5df6361f83f014ab3bd2fb1c17d3cbf36ddf46a013d0094)~~", .expected = R"~~(743083)~~"},
    {.id = R"~~(digits.7)~~", .what = R"~~(digits)~~", .text = R"~~(f98cb3ec655e522d597b7db3559c8b476b7af9222346fa07bd3ac60dab53bfb0 03cbcd7e7b00ccea205482cbc3d60e8ce1ac8fbf15099c3737c5b054b9fd658c 524d69aff7ae2ef431039bea1a2ebc29237baa023425ace11702e2731110640a f97eec088ab6c918f29c4263d54d05d18e1cf244433d42b59294948241e8c36d)~~", .expected = R"~~(537031)~~"},
    {.id = R"~~(digits.7-from-the-other-side)~~", .what = R"~~(digits)~~", .text = R"~~(524d69aff7ae2ef431039bea1a2ebc29237baa023425ace11702e2731110640a f97eec088ab6c918f29c4263d54d05d18e1cf244433d42b59294948241e8c36d f98cb3ec655e522d597b7db3559c8b476b7af9222346fa07bd3ac60dab53bfb0 03cbcd7e7b00ccea205482cbc3d60e8ce1ac8fbf15099c3737c5b054b9fd658c)~~", .expected = R"~~(537031)~~"},
    {.id = R"~~(digits.six-of-them)~~", .what = R"~~(digits)~~", .text = R"~~(a65578bfc941e9cf89fae589ca135f7270acd5a205fe9b2b553a8d31e7761a28 06f6f2703c603bb76cf84d95f423586220d3288fc0856e9b0accbc229214e1e4 a588e90d664274ee7eee35771319791a4ecdbf472877cd2820e21ab9dc104242 dd1a0cfb17e557e1541b7f4eb47f15172c1a58c204f093df92328d3578d1910b)~~", .expected = R"~~(032268)~~"},
    {.id = R"~~(by.71cc-to-45ae)~~", .what = R"~~(by)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1)~~", .key = R"~~(82c1da9555c58c5066b9199bfafd756b)~~", .expected = R"~~(92cd5ff39bbdabcb4e5e6261b3b9ba708c8ef701f2200735ddcd53ff1f42ea87)~~"},
    {.id = R"~~(by.45ae-to-71cc)~~", .what = R"~~(by)~~", .text = R"~~(45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1 71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724)~~", .key = R"~~(82c1da9555c58c5066b9199bfafd756b)~~", .expected = R"~~(4927b40e342d8d5cfaf43ffdd9258fc4bc610619f817eb166c0051f833101e9a)~~"},
    {.id = R"~~(stays.one-has-others)~~", .what = R"~~(stays)~~", .text = R"~~(45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1 1 0 5 71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 1 1 90)~~", .expected = R"~~(one)~~"},
    {.id = R"~~(stays.the-other-has-others)~~", .what = R"~~(stays)~~", .text = R"~~(45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1 1 1 90 71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 1 0 5)~~", .expected = R"~~(other)~~"},
    {.id = R"~~(stays.both-have-others)~~", .what = R"~~(stays)~~", .text = R"~~(45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1 1 0 5 71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 1 0 6)~~", .expected = R"~~(neither)~~"},
    {.id = R"~~(stays.its-owner-is-elsewhere)~~", .what = R"~~(stays)~~", .text = R"~~(45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1 0 0 5 71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 1 1 6)~~", .expected = R"~~(neither)~~"},
    {.id = R"~~(stays.longer)~~", .what = R"~~(stays)~~", .text = R"~~(45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1 1 1 5 71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 1 1 6)~~", .expected = R"~~(other)~~"},
    {.id = R"~~(stays.longer-is-the-first)~~", .what = R"~~(stays)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 1 1 7 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1 1 1 6)~~", .expected = R"~~(one)~~"},
    {.id = R"~~(stays.at-once)~~", .what = R"~~(stays)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 1 1 6 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1 1 1 6)~~", .expected = R"~~(other)~~"},
    {.id = R"~~(stays.neither-has-a-key)~~", .what = R"~~(stays)~~", .text = R"~~(45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1 0 1 5 71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 0 1 6)~~", .expected = R"~~(neither)~~"},
    {.id = R"~~(seat.owner)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1||1|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|)~~", .expected = R"~~(owner)~~"},
    {.id = R"~~(seat.owner-where-nobody-is-let-in)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1||0|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|)~~", .expected = R"~~(none)~~"},
    {.id = R"~~(seat.a-stranger)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1||1|0|90af47020e8ccd35fc29184ad7204e8e7ed00483d22ff91d9b5782fbd30f3b9d|)~~", .expected = R"~~(none)~~"},
    {.id = R"~~(seat.itself)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1||1|0|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|)~~", .expected = R"~~(none)~~"},
    {.id = R"~~(seat.admin-of-no-domain)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1||0|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|admin)~~", .expected = R"~~(none)~~"},
    {.id = R"~~(seat.admin)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|0|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|admin)~~", .expected = R"~~(admin)~~"},
    {.id = R"~~(seat.admin-where-the-owner-is-let-in)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|1|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|admin)~~", .expected = R"~~(admin)~~"},
    {.id = R"~~(seat.admin-of-one-that-keeps-its-own)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|1|1|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|admin)~~", .expected = R"~~(none)~~"},
    {.id = R"~~(seat.admin-of-another-node)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|0|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|admin)~~", .expected = R"~~(none)~~"},
    {.id = R"~~(seat.admin-of-another-node-as-a-guest)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|1|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|admin)~~", .expected = R"~~(guest)~~"},
    {.id = R"~~(seat.owner-at-the-node-of-the-admin)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|0|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|)~~", .expected = R"~~(none)~~"},
    {.id = R"~~(seat.agent)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|0|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|agent:dev)~~", .expected = R"~~(none)~~"},
    {.id = R"~~(seat.agent-as-a-guest)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|1|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|agent:dev)~~", .expected = R"~~(guest)~~"},
    {.id = R"~~(seat.agent-that-says-it-is-the-admin)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|1|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|agent:admin)~~", .expected = R"~~(guest)~~"},
    {.id = R"~~(seat.agent-without-a-name)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1||1|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|agent:)~~", .expected = R"~~(none)~~"},
    {.id = R"~~(seat.somebody-else)~~", .what = R"~~(seat)~~", .text = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724 45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1||1|0|45ae4b9fa0360ddf13efb2d8f2eb8d32eb59a6dac3be8dc85837cf26ed511fd1|person)~~", .expected = R"~~(none)~~"},
    {.id = R"~~(line.good)~~", .what = R"~~(line)~~", .text = R"~~(openferry:eyJub2RlIjoiNzFjY2U5NjZiNjhjYjMzZTU0ODUxYjg4ZmJiY2IyYzE2YmViY2JiN2MwNWM1ZjhiNjFlZGU4NTAwY2NjMjcyNCIsImF0IjpbIjE5Mi4xNjguMS4xMDo3NDExIiwiW2ZlODA6OjFdOjc0MTEiXSwic2VjcmV0IjoiODJjMWRhOTU1NWM1OGM1MDY2YjkxOTliZmFmZDc1NmIiLCJ1bnRpbCI6MTc5MDAwMDMwMDAwMH0)~~", .now = 1790000000000, .expected = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|192.168.1.10:7411 [fe80::1]:7411|82c1da9555c58c5066b9199bfafd756b|1790000300000)~~"},
    {.id = R"~~(line.with-a-member-that-is-not-known)~~", .what = R"~~(line)~~", .text = R"~~(openferry:eyJub2RlIjoiNzFjY2U5NjZiNjhjYjMzZTU0ODUxYjg4ZmJiY2IyYzE2YmViY2JiN2MwNWM1ZjhiNjFlZGU4NTAwY2NjMjcyNCIsImF0IjpbIjE5Mi4xNjguMS4xMDo3NDExIiwiW2ZlODA6OjFdOjc0MTEiXSwic2VjcmV0IjoiODJjMWRhOTU1NWM1OGM1MDY2YjkxOTliZmFmZDc1NmIiLCJ1bnRpbCI6MTc5MDAwMDMwMDAwMCwiY29sb3VyIjoicmVkIn0)~~", .now = 1790000000000, .expected = R"~~(71cce966b68cb33e54851b88fbbcb2c16bebcbb7c05c5f8b61ede8500ccc2724|192.168.1.10:7411 [fe80::1]:7411|82c1da9555c58c5066b9199bfafd756b|1790000300000)~~"},
    {.id = R"~~(line.ended)~~", .what = R"~~(line)~~", .text = R"~~(openferry:eyJub2RlIjoiNzFjY2U5NjZiNjhjYjMzZTU0ODUxYjg4ZmJiY2IyYzE2YmViY2JiN2MwNWM1ZjhiNjFlZGU4NTAwY2NjMjcyNCIsImF0IjpbIjE5Mi4xNjguMS4xMDo3NDExIiwiW2ZlODA6OjFdOjc0MTEiXSwic2VjcmV0IjoiODJjMWRhOTU1NWM1OGM1MDY2YjkxOTliZmFmZDc1NmIiLCJ1bnRpbCI6MTc4OTk5OTM0MDAwMH0)~~", .now = 1790000000000, .expected = R"~~(!ended)~~"},
    {.id = R"~~(line.for-longer-than-one-is)~~", .what = R"~~(line)~~", .text = R"~~(openferry:eyJub2RlIjoiNzFjY2U5NjZiNjhjYjMzZTU0ODUxYjg4ZmJiY2IyYzE2YmViY2JiN2MwNWM1ZjhiNjFlZGU4NTAwY2NjMjcyNCIsImF0IjpbIjE5Mi4xNjguMS4xMDo3NDExIiwiW2ZlODA6OjFdOjc0MTEiXSwic2VjcmV0IjoiODJjMWRhOTU1NWM1OGM1MDY2YjkxOTliZmFmZDc1NmIiLCJ1bnRpbCI6MTc5MDA4NjQwMDAwMH0)~~", .now = 1790000000000, .expected = R"~~(!late)~~"},
    {.id = R"~~(line.no-node)~~", .what = R"~~(line)~~", .text = R"~~(openferry:eyJub2RlIjoib25lIiwiYXQiOlsiMTkyLjE2OC4xLjEwOjc0MTEiLCJbZmU4MDo6MV06NzQxMSJdLCJzZWNyZXQiOiI4MmMxZGE5NTU1YzU4YzUwNjZiOTE5OWJmYWZkNzU2YiIsInVudGlsIjoxNzkwMDAwMzAwMDAwfQ)~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(line.no-secret)~~", .what = R"~~(line)~~", .text = R"~~(openferry:eyJub2RlIjoiNzFjY2U5NjZiNjhjYjMzZTU0ODUxYjg4ZmJiY2IyYzE2YmViY2JiN2MwNWM1ZjhiNjFlZGU4NTAwY2NjMjcyNCIsImF0IjpbIjE5Mi4xNjguMS4xMDo3NDExIiwiW2ZlODA6OjFdOjc0MTEiXSwic2VjcmV0IjoiODJjMWRhOTU1NWM1OGM1MDY2YjkxOTliZmFmZDc1IiwidW50aWwiOjE3OTAwMDAzMDAwMDB9)~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(line.nowhere)~~", .what = R"~~(line)~~", .text = R"~~(openferry:eyJub2RlIjoiNzFjY2U5NjZiNjhjYjMzZTU0ODUxYjg4ZmJiY2IyYzE2YmViY2JiN2MwNWM1ZjhiNjFlZGU4NTAwY2NjMjcyNCIsImF0IjpbXSwic2VjcmV0IjoiODJjMWRhOTU1NWM1OGM1MDY2YjkxOTliZmFmZDc1NmIiLCJ1bnRpbCI6MTc5MDAwMDMwMDAwMH0)~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(line.no-object)~~", .what = R"~~(line)~~", .text = R"~~(openferry:W10)~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(line.no-line)~~", .what = R"~~(line)~~", .text = R"~~(https://example.org)~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
    {.id = R"~~(line.no-base64)~~", .what = R"~~(line)~~", .text = R"~~(openferry:{})~~", .now = 1790000000000, .expected = R"~~(!malformed)~~"},
};

}  // namespace openferry
