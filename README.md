# Mini Drone Telemetry Decoder

A telemetry decoder written in C++ from scratch — no STL containers, no classes, no
libraries. Just pointers, bytes, and the arithmetic underneath.

I'm an embedded systems engineer, and I wanted to understand what actually happens when
a packet arrives over a radio link: how a decoder finds the start of a message in a
stream of noise, how it decides whether to trust what it just read, and what goes wrong
when it doesn't check carefully enough. Reaching for `std::vector` would have hidden all
of that. So I built it the hard way, one stage at a time.

## Ground rules

I set these at the start and kept to them:

- No `std::vector`, no classes
- Arrays passed as pointer + length — the function never knows how big the buffer is
  unless you tell it
- Outputs returned through references, with a `bool` return saying whether those outputs
  are safe to use

The constraints are the point. Passing a bare pointer means bounds checking is my job,
and that turned out to be where most of the real lessons were.

## The packet format

```
[0xAA] [ID] [LEN] [payload ...] [XOR checksum]
```

- `0xAA` — sync byte, marking a possible start
- `ID` — message type
- `LEN` — payload length in bytes
- checksum — XOR of `ID`, `LEN` and every payload byte; the sync byte is excluded

Total size is `4 + LEN`. Nothing is fixed-width, which is exactly why the decoder walks
it with a pointer instead of hardcoded offsets.

## The stages

Each file is standalone and builds on the one before it.

**Stage 1 — Text telemetry** (`Stage1.cpp`)
Parsing `ALT:120.5;SPD:35;BAT:87` by hand: find the delimiter, cut the field, split on
the colon, convert. A warm-up in string handling, and a reminder of how much work the
delimiters are doing.

**Stage 2 — Conversions and missing fields** (`Stage2.cpp`)
Unit conversion, battery range checks, and flags tracking which fields actually arrived.
The first stage where the question stops being "what does this say" and becomes "is what
this says usable".

**Stage 3 — Bytes and pointers** (`Stage3.cpp`)
Storing a packet as `uint8_t[]` and walking it with a pointer rather than an index. Also
where I learned that `std::cout << *p` prints a character, not a number, because
`uint8_t` is really `unsigned char`.

**Stage 4 — Reading the header** (`Stage4.cpp`)
Pulling the sync byte, ID and length out with pointer arithmetic, and driving the payload
loop from `LEN` rather than a hardcoded count. The format is variable-length; the code
has to be too.

**Stage 5 — Validation and integrity** (`Stage5.cpp`)
`readHeader()` with ordered bounds checks, plus the XOR checksum. This is the stage that
taught me the most, and the one I rewrote most often.

**Stage 6 — Bit flags** (`Stage6.cpp`)
Eight independent status flags packed into one byte. Test with `&`, set with `|=`, clear
with `&= ~`, named with `1 << n`. Plus reassembling a 16-bit value split across two
bytes, which is how any number above 255 travels over an 8-bit link.

**Stage 7 — Ring buffer** (`Stage7.cpp`)
A fixed-size FIFO with `head`, `tail` and `count`. Bytes arrive from an interrupt at
unpredictable times; the main loop consumes them when it can. The ring is what sits
between them. Nothing is ever moved or cleared — push and pop are one assignment each,
regardless of how full it is, which is what makes it cheap enough to run inside an
interrupt handler.

**Stage 8 — Stream decoder** (`Stage8.cpp`)
The payoff. Real radio data has no packet boundaries: noise, false sync bytes, and
truncated packets all mixed together. This scans the stream, treats every `0xAA` as a
hypothesis rather than a fact, tests it against the header checks and the checksum, and
only then consumes it. Rejected candidates cost one byte of progress, not a whole packet.

## What I actually learned

The interesting part of this project wasn't the code that worked. It was the code that
looked like it worked.

**Guards have to be ordered by what they make safe.** My first validation function
checked `remaining < 4 + data[2]` before confirming the buffer even had three bytes — so
the bounds check itself read out of bounds. Every check can only touch bytes an earlier
check has already proved exist. The length check comes first precisely because it reads
no packet data at all.

**Every field in a packet is a claim, not a fact.** `LEN` arrives over a radio link. It
can be corrupted, or hostile. The only number I actually know is true is the size of the
buffer I own, so that's what every claim gets measured against. When I corrupted `LEN`
from 2 to 3 in a test, the decoder swallowed the real checksum as payload and read the
next packet's sync byte in its place — one wrong byte moved the packet's boundary and
everything downstream was garbage.

**Undefined behaviour doesn't announce itself.** I once computed a checksum using a
length variable that was never assigned, because the validation that would have set it
had failed. The program didn't crash. It printed `205` at `-O0`, `63` at `-O2`, and `3`
under sanitizers — same source, three answers. That's the bug class that passes every
test on your desk and fails in the field.

**A sync byte is a candidate, not a guarantee.** `0xAA` is an ordinary byte value; one in
every 256 random bytes equals it. It shows up in payloads and in noise. That's why the
stream decoder advances only one byte when a candidate fails — the real packet might
start inside the garbage you just rejected.

**XOR has limits worth knowing.** It catches any single flipped bit. But I flipped bit 0
in two different payload bytes and watched the checksum come out unchanged — the errors
cancelled, and a corrupted packet passed as valid. Byte reordering slips through too.
Real protocols use a CRC. XOR survives in 8-bit radio work because it costs a few
instructions and no lookup table.

## Building

Every file is standalone:

```sh
g++ -std=c++17 -Wall -Wextra -Wpedantic -o stage8 Stage8.cpp
./stage8
```

All eight compile with zero warnings under `-Wall -Wextra -Wpedantic`, and run clean
under AddressSanitizer and UndefinedBehaviorSanitizer:

```sh
g++ -std=c++17 -fsanitize=address,undefined -o stage8 Stage8.cpp
./stage8
```

Sample output from the stream decoder, run against a stream containing two valid
packets, a false sync byte, and noise at both ends:

```
Packet at 2   ID = 1  LEN = 2  OK
Packet at 10  ID = 2  LEN = 1  OK

valid packets:  2
bad checksums:  0
bytes skipped:  5
```

## Limitations

This is a learning project, and it stops where the learning stopped.

- The stream is a hardcoded array, not a live UART feed
- The ring buffer and the stream decoder are separate files; wiring them together is the
  obvious next step
- XOR instead of CRC, with the weaknesses described above
- No unit tests — correctness was checked by hand, with sanitizers and by deliberately
  corrupting inputs

## Next

Feed the decoder from the ring buffer, so bytes arrive a few at a time and a packet can
span two reads. That's the case a real driver has to handle, and the one this version
sidesteps by having the whole stream in memory at once.
