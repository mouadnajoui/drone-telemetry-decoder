// Stage 8 - Stream decoder
//
// Real radio data has no packet boundaries: noise, false sync bytes and
// partial packets are mixed in. Every 0xAA is a CANDIDATE, not a packet.
// Each candidate is tested by the header checks and then the checksum.

#include <iostream>
#include <cstdint>

using namespace std;

bool readHeader(const uint8_t* data, size_t remaining, uint8_t& id, uint8_t& len) {
    if (remaining < 4) return false;            // enough for a minimal packet?
    if (data[0] != 0xAA) return false;          // right sync byte?
    if (remaining < 4u + data[2]) return false; // enough for the CLAIMED length?

    id  = data[1];
    len = data[2];
    return true;
}

uint8_t computeChecksum(const uint8_t* data, uint8_t len) {
    uint8_t sum = 0;
    for (size_t n = 1; n < 3u + len; ++n) {
        sum ^= data[n];
    }
    return sum;
}

int main() {
    uint8_t stream[] = {
        0x12, 0x34,                          // noise
        0xAA, 0x01, 0x02, 0x04, 0xD2, 0xD5,  // valid packet
        0xAA, 0xFF,                          // false sync
        0xAA, 0x02, 0x01, 0x2A, 0x29,        // valid packet
        0x77                                 // noise
    };

    size_t count = sizeof(stream) / sizeof(stream[0]);

    size_t i = 0;
    int goodPackets = 0;
    int badChecksums = 0;
    int bytesSkipped = 0;

    while (i < count) {
        uint8_t id, len;

        if (readHeader(&stream[i], count - i, id, len)) {
            uint8_t sum      = computeChecksum(&stream[i], len);
            uint8_t received = stream[i + 3 + len];

            if (sum == received) {
            cout << "Packet at " << i
                 << "  ID = "    << +id
                 << "  LEN = "   << +len
                     << "  OK" << endl;

                goodPackets++;

                i += 4 + len;   // consume the whole packet
                continue;
            } else {
                badChecksums++;
            }
        }

        i++ ;   
        bytesSkipped++;                 // no packet here, try the next byte
    }

    cout << endl;
    cout << "valid packets:  " << goodPackets  << endl;
    cout << "bad checksums:  " << badChecksums << endl;
    cout << "bytes skipped:  " << bytesSkipped << endl;

    return 0;
}
