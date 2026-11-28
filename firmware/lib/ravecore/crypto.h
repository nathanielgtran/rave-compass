#pragma once

#include <cstdint>

namespace ravecore {

struct CrewKey {
    uint8_t key[16];
    uint8_t salt[8];
};

// AES-128 single-block encrypt (FIPS-197).
// Used internally for CTR keystream generation.
// key : 16-byte AES key
// in  : 16-byte plaintext block
// out : 16-byte ciphertext block (may alias in if same pointer)
void aes128Encrypt(const uint8_t key[16], const uint8_t in[16], uint8_t out[16]);

// Build the 16-byte CTR nonce block:
//   salt[8] || extSeq[4, LE] || blockCtr[4, LE]
void buildCtrBlock(uint8_t block[16], const uint8_t salt[8],
                   uint32_t extSeq, uint32_t blockCtr);

// CTR encrypt/decrypt 12-byte frame payload (CTR is symmetric — same call).
// buf12 : bytes 0..11 of the packed position frame (modified in-place)
// seq   : wire uint16 sequence counter (zero-extended to uint32 internally)
// ck    : crew key + salt
void encryptFrame(uint8_t* buf12, uint16_t seq, const CrewKey& ck);
void decryptFrame(uint8_t* buf12, uint16_t seq, const CrewKey& ck);

}
