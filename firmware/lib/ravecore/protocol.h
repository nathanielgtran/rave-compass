#pragma once

#include <cstddef>
#include <cstdint>

constexpr float  RADIO_FREQ_MHZ      = 918.0f;
constexpr int    RADIO_SF            = 8;
constexpr float  RADIO_BW_KHZ        = 250.0f;
constexpr int    RADIO_CR_DENOM      = 5;
constexpr int    RADIO_TX_DBM        = 22;
constexpr int    RADIO_RATE_HZ       = 1;
constexpr int    RADIO_PREAMBLE_SYM  = 16;

// Version encoded in top 2 bits of the on-wire id byte.
// Bottom 6 bits carry the device identifier [0, 63].
//   V0_PLAINTEXT (0x00) — plaintext payload for bench / field validation
//   V1_ENCRYPTED (0x40) — AES-128-CTR encrypted payload (see crypto.h)
enum class FrameVersion : uint8_t {
    V0_PLAINTEXT = 0x00,
    V1_ENCRYPTED = 0x40,
};

struct PositionFrame {
    uint8_t  id;
    int32_t  latE7;
    int32_t  lonE7;
    uint16_t seq;
    uint8_t  battPct;
    uint8_t  version;
};

// Total serialised length including CRC byte.
constexpr size_t FRAME_LEN = 13;

/*
 * pack — serialise a PositionFrame into buf (must be >= FRAME_LEN bytes).
 * Appends CRC8 at buf[12]. Returns FRAME_LEN on success.
 */
size_t pack(const PositionFrame& frame, uint8_t* buf);

/*
 * unpack — deserialise buf into frame. Validates CRC and minimum length.
 * Returns true on success, false if buf is too short or CRC fails.
 */
bool unpack(const uint8_t* buf, size_t len, PositionFrame& frame);

uint8_t crc8(const uint8_t* data, size_t len);
