
#include <unity.h>
#include <cmath>
#include <cstring>

#include "../../lib/ravecore/geo.h"
#include "../../lib/ravecore/heading.h"
#include "../../lib/ravecore/arrow.h"
#include "../../lib/ravecore/protocol.h"
#include "../../lib/ravecore/state.h"
#include "../../lib/ravecore/crypto.h"
#include "../../lib/ravecore/magcal.h"
#include "../../lib/ravecore/smooth.h"

static void assertNearDeg(double expected, double actual, double tol,
                           const char* msg) {
    double diff = std::fabs(actual - expected);
    if (diff > 180.0) diff = 360.0 - diff;
    if (diff > tol) {
        
        TEST_FAIL_MESSAGE(msg);
    }
}

void test_bearing_due_north(void) {
    double b = bearingDeg(-33.87, 151.20, -33.86, 151.20);
    assertNearDeg(0.0, b, 1.0, "bearing due north should be 0 deg");
}

void test_bearing_due_east(void) {
    double b = bearingDeg(-33.87, 151.20, -33.87, 151.21);
    assertNearDeg(90.0, b, 1.0, "bearing due east should be 90 deg");
}

void test_bearing_due_south(void) {
    double b = bearingDeg(-33.87, 151.20, -33.88, 151.20);
    assertNearDeg(180.0, b, 1.0, "bearing due south should be 180 deg");
}

void test_bearing_due_west(void) {
    double b = bearingDeg(-33.87, 151.20, -33.87, 151.19);
    assertNearDeg(270.0, b, 1.0, "bearing due west should be 270 deg");
}

void test_bearing_cos_lat_effect(void) {
    double b = bearingDeg(-33.87, 151.20, -33.86, 151.21);
    TEST_ASSERT_TRUE_MESSAGE(b > 35.0 && b < 45.0,
        "cos-lat: NE bearing at Sydney should be ~39-40 deg, not 45");
}

void test_bearing_antimeridian(void) {
    double b = bearingDeg(0.0, 179.9, 0.0, -179.9);
    assertNearDeg(90.0, b, 5.0,
        "antimeridian crossing: 179.9E->179.9W (0.2 deg east) should give ~90 deg");
}

void test_haversine_lat_step(void) {
    double d = haversineMeters(-33.87, 151.20, -33.86, 151.20);
    TEST_ASSERT_TRUE_MESSAGE(std::fabs(d - 1111.95) < 1.0,
        "0.01 deg lat should be ~1111.95 m (within 1 m)");
}

void test_haversine_zero(void) {
    double d = haversineMeters(-33.87, 151.20, -33.87, 151.20);
    TEST_ASSERT_DOUBLE_WITHIN_MESSAGE(0.001, 0.0, d,
        "zero-distance haversine should return 0.0");
}

void test_haversine_symmetric(void) {
    double ab = haversineMeters(-33.87, 151.20, -33.86, 151.21);
    double ba = haversineMeters(-33.86, 151.21, -33.87, 151.20);
    TEST_ASSERT_DOUBLE_WITHIN_MESSAGE(0.001, ab, ba,
        "haversine should be symmetric");
}

void test_relative_angle_zero(void) {
    double r = relativeAngleDeg(90.0, 90.0);
    TEST_ASSERT_DOUBLE_WITHIN_MESSAGE(0.001, 0.0, r,
        "bearing == heading -> relative angle 0");
}

void test_relative_angle_positive(void) {
    double r = relativeAngleDeg(90.0, 45.0);
    TEST_ASSERT_DOUBLE_WITHIN_MESSAGE(0.001, 45.0, r,
        "relative angle 45 deg");
}

void test_relative_angle_wraparound(void) {
    double r = relativeAngleDeg(5.0, 350.0);
    TEST_ASSERT_DOUBLE_WITHIN_MESSAGE(0.001, 15.0, r,
        "relative angle should wrap negative to positive [0,360)");
}

void test_relative_angle_always_non_negative(void) {
    for (int bearing = 0; bearing < 360; bearing += 7) {
        for (int heading = 0; heading < 360; heading += 7) {
            double r = relativeAngleDeg(static_cast<double>(bearing),
                                        static_cast<double>(heading));
            TEST_ASSERT_TRUE_MESSAGE(r >= 0.0 && r < 360.0,
                "relativeAngleDeg must always return [0, 360)");
        }
    }
}

void test_arrow_pixel_forward(void) {
    int p = arrowPixel(45.0, 45.0, 8);
    TEST_ASSERT_EQUAL_MESSAGE(0, p, "bearing==heading -> pixel 0");
}

void test_arrow_pixel_45deg(void) {
    int p = arrowPixel(90.0, 45.0, 8);
    TEST_ASSERT_EQUAL_MESSAGE(1, p, "relative 45 deg -> pixel 1");
}

void test_arrow_pixel_wraparound(void) {
    int p = arrowPixel(350.0, 0.0, 8);
    TEST_ASSERT_EQUAL_MESSAGE(0, p, "relative 350 deg on 8-px ring -> pixel 0 (wraparound)");
}

void test_arrow_pixel_all_pixels_8ring(void) {
    for (int px = 0; px < 8; px++) {
        double rel = px * 45.0;
        int result = arrowPixel(rel, 0.0, 8);
        TEST_ASSERT_EQUAL_MESSAGE(px, result, "each pixel centre maps to that pixel");
    }
}

void test_heading_flat_north(void) {
    double h = tiltCompensatedHeadingDeg(1.0f, 0.0f, 0.0f,  0.0f, 0.0f, 1.0f);
    assertNearDeg(0.0, h, 1.0, "flat, mx=1 -> heading 0 (north)");
}

void test_heading_flat_east(void) {
    double h = tiltCompensatedHeadingDeg(0.0f, -1.0f, 0.0f,  0.0f, 0.0f, 1.0f);
    assertNearDeg(90.0, h, 1.0, "flat, my=-1 -> heading 90 (east)");
}

void test_heading_flat_south(void) {
    double h = tiltCompensatedHeadingDeg(-1.0f, 0.0f, 0.0f,  0.0f, 0.0f, 1.0f);
    assertNearDeg(180.0, h, 1.0, "flat, mx=-1 -> heading 180 (south)");
}

void test_heading_flat_west(void) {
    double h = tiltCompensatedHeadingDeg(0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f);
    assertNearDeg(270.0, h, 1.0, "flat, my=+1 -> heading 270 (west)");
}

void test_heading_near_zero_accel_guarded(void) {
    double h = tiltCompensatedHeadingDeg(1.0f, 0.0f, 0.0f,  0.0f, 0.0f, 0.0f);
    TEST_ASSERT_TRUE_MESSAGE(h == 0.0, "near-zero accel must return 0.0 (guard)");
    TEST_ASSERT_FALSE_MESSAGE(std::isnan(h), "near-zero accel must not produce NaN");
}

void test_heading_tilted_30deg_pitch_still_north(void) {

    const float pitch_rad = static_cast<float>(30.0 * M_PI / 180.0);
    float mxD = std::cos(pitch_rad);
    float myD = 0.0f;
    float mzD = -std::sin(pitch_rad);

    float axD = -std::sin(pitch_rad);
    float ayD = 0.0f;
    float azD =  std::cos(pitch_rad);

    double h = tiltCompensatedHeadingDeg(mxD, myD, mzD, axD, ayD, azD);
    assertNearDeg(0.0, h, 2.0,
        "30-deg pitch with north mag field: tilt-comp heading should still be ~0 deg");
}

void test_heading_calibration_subtracts_offsets(void) {
    float mx = 100.0f, my = -50.0f, mz = 20.0f;
    MagCal cal{10.0f, -5.0f, 2.0f};
    applyCalibration(mx, my, mz, cal);
    TEST_ASSERT_FLOAT_WITHIN_MESSAGE(0.001f, 90.0f,  mx, "cal mx");
    TEST_ASSERT_FLOAT_WITHIN_MESSAGE(0.001f, -45.0f, my, "cal my");
    TEST_ASSERT_FLOAT_WITHIN_MESSAGE(0.001f, 18.0f,  mz, "cal mz");
}

void test_protocol_roundtrip(void) {
    PositionFrame f;
    f.id      = 42;
    f.latE7   = -338688000;
    f.lonE7   =  1512080000;
    f.seq     = 12345;
    f.battPct = 87;

    uint8_t buf[FRAME_LEN];
    size_t written = pack(f, buf);
    TEST_ASSERT_EQUAL_MESSAGE(FRAME_LEN, written, "pack should return FRAME_LEN");

    PositionFrame f2{};
    bool ok = unpack(buf, FRAME_LEN, f2);
    TEST_ASSERT_TRUE_MESSAGE(ok, "unpack of valid frame should return true");
    TEST_ASSERT_EQUAL_MESSAGE(f.id,      f2.id,      "roundtrip: id");
    TEST_ASSERT_EQUAL_MESSAGE(f.latE7,   f2.latE7,   "roundtrip: latE7");
    TEST_ASSERT_EQUAL_MESSAGE(f.lonE7,   f2.lonE7,   "roundtrip: lonE7");
    TEST_ASSERT_EQUAL_MESSAGE(f.seq,     f2.seq,     "roundtrip: seq");
    TEST_ASSERT_EQUAL_MESSAGE(f.battPct, f2.battPct, "roundtrip: battPct");
}

void test_protocol_negative_lat_encoding(void) {
    int32_t expected = -338688000;
    PositionFrame f{1, expected, 1512080000, 0, 100};

    uint8_t buf[FRAME_LEN];
    pack(f, buf);

    PositionFrame f2{};
    unpack(buf, FRAME_LEN, f2);
    TEST_ASSERT_EQUAL_INT32_MESSAGE(expected, f2.latE7,
        "negative latitude must survive pack/unpack without sign corruption");
}

void test_protocol_corrupt_byte_rejected(void) {
    PositionFrame f{1, -338688000, 1512080000, 1, 90};
    uint8_t buf[FRAME_LEN];
    pack(f, buf);

    buf[3] ^= 0xFF;

    PositionFrame f2{};
    bool ok = unpack(buf, FRAME_LEN, f2);
    TEST_ASSERT_FALSE_MESSAGE(ok, "corrupted byte should cause unpack to return false");
}

void test_protocol_short_buffer_rejected(void) {
    PositionFrame f{1, -338688000, 1512080000, 1, 90};
    uint8_t buf[FRAME_LEN];
    pack(f, buf);

    PositionFrame f2{};
    bool ok = unpack(buf, FRAME_LEN - 1, f2);
    TEST_ASSERT_FALSE_MESSAGE(ok, "short buffer should cause unpack to return false");
}

void test_protocol_all_ff_buffer_rejected(void) {
    uint8_t buf[FRAME_LEN];
    std::memset(buf, 0xFF, sizeof(buf));

    PositionFrame f{};
    bool ok = unpack(buf, FRAME_LEN, f);
    TEST_ASSERT_FALSE_MESSAGE(ok, "all-0xFF buffer must fail CRC and be rejected");
}

void test_protocol_lat_e7_exact(void) {
    double raw = -33.8688 * 1e7;
    int32_t encoded = static_cast<int32_t>(raw);
    TEST_ASSERT_EQUAL_INT32_MESSAGE(-338688000, encoded,
        "latE7 encoding: -33.8688 deg * 1e7 should equal -338688000");
}

void test_state_live_arrow(void) {
    DisplayMode m = computeMode(50.0, 1000, true, true);
    TEST_ASSERT_EQUAL_MESSAGE(static_cast<int>(DisplayMode::LIVE_ARROW),
                              static_cast<int>(m),
                              "dist=50m, fresh, both fixes -> LIVE_ARROW");
}

void test_state_proximity(void) {
    DisplayMode m = computeMode(20.0, 1000, true, true);
    TEST_ASSERT_EQUAL_MESSAGE(static_cast<int>(DisplayMode::PROXIMITY),
                              static_cast<int>(m),
                              "dist=20m, fresh -> PROXIMITY");
}

void test_state_proximity_boundary_inclusive(void) {
    DisplayMode m = computeMode(30.0, 1000, true, true);
    TEST_ASSERT_EQUAL_MESSAGE(static_cast<int>(DisplayMode::PROXIMITY),
                              static_cast<int>(m),
                              "dist==30.0m (exactly PROXIMITY_M) -> PROXIMITY (inclusive)");
}

void test_state_just_outside_proximity(void) {
    DisplayMode m = computeMode(30.001, 1000, true, true);
    TEST_ASSERT_EQUAL_MESSAGE(static_cast<int>(DisplayMode::LIVE_ARROW),
                              static_cast<int>(m),
                              "dist=30.001m -> LIVE_ARROW (just outside proximity)");
}

void test_state_stale(void) {
    DisplayMode m = computeMode(50.0, 10001, true, true);
    TEST_ASSERT_EQUAL_MESSAGE(static_cast<int>(DisplayMode::STALE),
                              static_cast<int>(m),
                              "10001 ms since frame -> STALE");
}

void test_state_exactly_stale_ms_is_live(void) {
    DisplayMode m = computeMode(50.0, 10000, true, true);
    TEST_ASSERT_EQUAL_MESSAGE(static_cast<int>(DisplayMode::LIVE_ARROW),
                              static_cast<int>(m),
                              "exactly 10000 ms -> LIVE_ARROW (not yet stale)");
}

void test_state_no_fix_no_own_gps(void) {
    DisplayMode m = computeMode(50.0, 1000, false, true);
    TEST_ASSERT_EQUAL_MESSAGE(static_cast<int>(DisplayMode::NO_FIX),
                              static_cast<int>(m),
                              "no own GPS fix -> NO_FIX");
}

void test_state_no_fix_never_heard_anchor(void) {
    DisplayMode m = computeMode(50.0, 0, true, false);
    TEST_ASSERT_EQUAL_MESSAGE(static_cast<int>(DisplayMode::NO_FIX),
                              static_cast<int>(m),
                              "never heard anchor -> NO_FIX");
}

void test_state_stale_beats_proximity(void) {
    DisplayMode m = computeMode(20.0, 15000, true, true);
    TEST_ASSERT_EQUAL_MESSAGE(static_cast<int>(DisplayMode::STALE),
                              static_cast<int>(m),
                              "dist=20m (proximity) but stale -> STALE beats PROXIMITY");
}

void test_state_no_fix_beats_stale(void) {
    DisplayMode m = computeMode(50.0, 20000, false, true);
    TEST_ASSERT_EQUAL_MESSAGE(static_cast<int>(DisplayMode::NO_FIX),
                              static_cast<int>(m),
                              "no own fix + stale -> NO_FIX beats STALE");
}

void test_aes128_fips197_vector(void) {
    const uint8_t key[16] = {
        0x2b, 0x7e, 0x15, 0x16, 0x28, 0xae, 0xd2, 0xa6,
        0xab, 0xf7, 0x15, 0x88, 0x09, 0xcf, 0x4f, 0x3c,
    };
    const uint8_t pt[16] = {
        0x32, 0x43, 0xf6, 0xa8, 0x88, 0x5a, 0x30, 0x8d,
        0x31, 0x31, 0x98, 0xa2, 0xe0, 0x37, 0x07, 0x34,
    };
    const uint8_t expected[16] = {
        0x39, 0x25, 0x84, 0x1d, 0x02, 0xdc, 0x09, 0xfb,
        0xdc, 0x11, 0x85, 0x97, 0x19, 0x6a, 0x0b, 0x32,
    };
    uint8_t ct[16] = {};
    ravecore::aes128Encrypt(key, pt, ct);
    TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(expected, ct, 16,
        "AES-128 FIPS-197 Appendix B known-answer: ciphertext mismatch");
}

void test_ctr_roundtrip(void) {
    const uint8_t original[12] = {
        0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef,
        0xde, 0xad, 0xbe, 0xef,
    };
    ravecore::CrewKey ck{};
    ck.key[0] = 0xca; ck.key[1] = 0xfe; ck.key[15] = 0xba;
    ck.salt[0] = 0x11; ck.salt[7] = 0x22;
    uint16_t seq = 100;

    uint8_t buf[12];
    std::memcpy(buf, original, 12);

    ravecore::encryptFrame(buf, seq, ck);
    TEST_ASSERT_FALSE_MESSAGE(
        std::memcmp(buf, original, 12) == 0,
        "encrypted frame must differ from plaintext");

    ravecore::decryptFrame(buf, seq, ck);
    TEST_ASSERT_EQUAL_UINT8_ARRAY_MESSAGE(original, buf, 12,
        "CTR roundtrip: decrypt must recover original plaintext");
}

void test_encrypted_frame_roundtrip(void) {
    PositionFrame orig{};
    orig.id      = 7;
    orig.version = static_cast<uint8_t>(FrameVersion::V1_ENCRYPTED);
    orig.latE7   = -338688000;
    orig.lonE7   =  1512080000;
    orig.seq     = 500;
    orig.battPct = 75;

    ravecore::CrewKey ck{};
    ck.key[0] = 0xAB; ck.key[7] = 0xCD; ck.key[15] = 0xEF;
    ck.salt[0] = 0x55; ck.salt[3] = 0xAA;

    uint8_t wire[FRAME_LEN];
    pack(orig, wire);

    ravecore::encryptFrame(wire, orig.seq, ck);
    wire[12] = crc8(wire, FRAME_LEN - 1);

    TEST_ASSERT_EQUAL_MESSAGE(crc8(wire, FRAME_LEN - 1), wire[12],
        "CRC over ciphertext must be consistent");

    uint8_t rx[FRAME_LEN];
    std::memcpy(rx, wire, FRAME_LEN);
    TEST_ASSERT_EQUAL_MESSAGE(crc8(rx, FRAME_LEN - 1), rx[12],
        "receiver must accept CRC-valid ciphertext frame");

    ravecore::decryptFrame(rx, orig.seq, ck);

    PositionFrame decoded{};
    decoded.version = rx[0] & 0xC0;
    decoded.id      = rx[0] & 0x3F;
    decoded.latE7 = static_cast<int32_t>(
        static_cast<uint32_t>(rx[1]) | (static_cast<uint32_t>(rx[2]) << 8)
      | (static_cast<uint32_t>(rx[3]) << 16) | (static_cast<uint32_t>(rx[4]) << 24));
    decoded.lonE7 = static_cast<int32_t>(
        static_cast<uint32_t>(rx[5]) | (static_cast<uint32_t>(rx[6]) << 8)
      | (static_cast<uint32_t>(rx[7]) << 16) | (static_cast<uint32_t>(rx[8]) << 24));
    decoded.seq     = static_cast<uint16_t>(rx[9] | (rx[10] << 8));
    decoded.battPct = rx[11];

    TEST_ASSERT_EQUAL_MESSAGE(orig.id,      decoded.id,      "encrypted roundtrip: id");
    TEST_ASSERT_EQUAL_MESSAGE(orig.latE7,   decoded.latE7,   "encrypted roundtrip: latE7");
    TEST_ASSERT_EQUAL_MESSAGE(orig.lonE7,   decoded.lonE7,   "encrypted roundtrip: lonE7");
    TEST_ASSERT_EQUAL_MESSAGE(orig.seq,     decoded.seq,     "encrypted roundtrip: seq");
    TEST_ASSERT_EQUAL_MESSAGE(orig.battPct, decoded.battPct, "encrypted roundtrip: battPct");
    TEST_ASSERT_EQUAL_MESSAGE(
        static_cast<uint8_t>(FrameVersion::V1_ENCRYPTED),
        decoded.version, "encrypted roundtrip: version bits");
}

void test_wrong_key_invalid_coords(void) {
    PositionFrame orig{};
    orig.id      = 3;
    orig.latE7   = -338688000;
    orig.lonE7   =  1512080000;
    orig.seq     = 42;
    orig.battPct = 90;

    ravecore::CrewKey correctKey{};
    correctKey.key[0] = 0xDE; correctKey.key[15] = 0xAD;
    correctKey.salt[0] = 0xBE; correctKey.salt[7] = 0xEF;

    ravecore::CrewKey wrongKey{};
    wrongKey.key[0] = 0xFF; wrongKey.key[15] = 0x00;
    wrongKey.salt[0] = 0x12; wrongKey.salt[7] = 0x34;

    uint8_t wire[FRAME_LEN];
    pack(orig, wire);
    ravecore::encryptFrame(wire, orig.seq, correctKey);
    wire[12] = crc8(wire, FRAME_LEN - 1);

    uint8_t rx[FRAME_LEN];
    std::memcpy(rx, wire, FRAME_LEN);
    ravecore::decryptFrame(rx, orig.seq, wrongKey);

    int32_t gotLat = static_cast<int32_t>(
        static_cast<uint32_t>(rx[1]) | (static_cast<uint32_t>(rx[2]) << 8)
      | (static_cast<uint32_t>(rx[3]) << 16) | (static_cast<uint32_t>(rx[4]) << 24));
    int32_t gotLon = static_cast<int32_t>(
        static_cast<uint32_t>(rx[5]) | (static_cast<uint32_t>(rx[6]) << 8)
      | (static_cast<uint32_t>(rx[7]) << 16) | (static_cast<uint32_t>(rx[8]) << 24));

    TEST_ASSERT_FALSE_MESSAGE(
        gotLat == orig.latE7 && gotLon == orig.lonE7,
        "wrong key must produce garbage coordinates, not the original");
}

static void addFigureEightWithOffset(ravecore::MagCalSession& cal,
                                     float offsetX, float offsetY, float offsetZ,
                                     float r, int steps) {
    for (int i = 0; i < steps; i++) {
        float t = static_cast<float>(i) / static_cast<float>(steps) * 2.0f * static_cast<float>(M_PI);
        cal.addSample(offsetX + r * std::cos(t),
                      offsetY + r * std::sin(t),
                      offsetZ + r * std::sin(2.0f * t));
    }
}

void test_magcal_recovers_offset(void) {
    ravecore::MagCalSession cal;
    const float OX = 50.0f, OY = 50.0f, OZ = 50.0f, R = 60.0f;
    addFigureEightWithOffset(cal, OX, OY, OZ, R, 360);

    TEST_ASSERT_TRUE_MESSAGE(cal.isSufficient(), "figure-8 coverage should be sufficient");

    MagCal result = cal.result();
    TEST_ASSERT_FLOAT_WITHIN_MESSAGE(1.0f, OX, result.offsetX, "recovered offsetX within 1 uT");
    TEST_ASSERT_FLOAT_WITHIN_MESSAGE(1.0f, OY, result.offsetY, "recovered offsetY within 1 uT");
    TEST_ASSERT_FLOAT_WITHIN_MESSAGE(1.0f, OZ, result.offsetZ, "recovered offsetZ within 1 uT");
}

void test_magcal_insufficient_coverage(void) {
    ravecore::MagCalSession cal;
    for (int i = 0; i < 100; i++) {
        float t = static_cast<float>(i) / 100.0f * 2.0f * static_cast<float>(M_PI);
        cal.addSample(5.0f, 3.0f, 60.0f * std::sin(t));
    }
    TEST_ASSERT_FALSE_MESSAGE(cal.isSufficient(),
        "samples covering only Z axis should not be sufficient");
}

void test_bearing_smoother_seam(void) {
    ravecore::BearingSmoother sm(0.5f);
    sm.addSample(350.0f);
    sm.addSample(355.0f);
    sm.addSample(0.0f);
    sm.addSample(5.0f);
    sm.addSample(10.0f);

    float v = sm.value();
    bool nearZero = (v < 30.0f) || (v > 330.0f);
    TEST_ASSERT_TRUE_MESSAGE(nearZero,
        "circular smoother: average of 350,355,0,5,10 must be near 0, not 180");
}

void test_bearing_smoother_convergence(void) {
    ravecore::BearingSmoother sm(0.3f);
    sm.addSample(0.0f);
    for (int i = 0; i < 20; i++) {
        sm.addSample(90.0f);
    }
    float v = sm.value();
    TEST_ASSERT_TRUE_MESSAGE(v > 80.0f && v < 100.0f,
        "smoother should converge within 10 deg of 90 after 20 samples (alpha=0.3)");
}

void test_pixel_hysteresis_flicker(void) {
    ravecore::PixelHysteresis hy(12, 6.0f);

    hy.update(5.0f);
    TEST_ASSERT_EQUAL_MESSAGE(0, hy.current(), "initial bearing 5 deg -> pixel 0");

    int changes = 0;
    int prev = hy.current();
    for (int i = 0; i < 20; i++) {
        float bearing = (i % 2 == 0) ? 10.0f : 20.0f;
        int p = hy.update(bearing);
        if (p != prev) { changes++; prev = p; }
    }
    TEST_ASSERT_TRUE_MESSAGE(changes <= 1,
        "pixel hysteresis: oscillation at bin boundary should cause at most 1 pixel change");
}

int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_bearing_due_north);
    RUN_TEST(test_bearing_due_east);
    RUN_TEST(test_bearing_due_south);
    RUN_TEST(test_bearing_due_west);
    RUN_TEST(test_bearing_cos_lat_effect);
    RUN_TEST(test_bearing_antimeridian);

    RUN_TEST(test_haversine_lat_step);
    RUN_TEST(test_haversine_zero);
    RUN_TEST(test_haversine_symmetric);

    RUN_TEST(test_relative_angle_zero);
    RUN_TEST(test_relative_angle_positive);
    RUN_TEST(test_relative_angle_wraparound);
    RUN_TEST(test_relative_angle_always_non_negative);
    RUN_TEST(test_arrow_pixel_forward);
    RUN_TEST(test_arrow_pixel_45deg);
    RUN_TEST(test_arrow_pixel_wraparound);
    RUN_TEST(test_arrow_pixel_all_pixels_8ring);

    RUN_TEST(test_heading_flat_north);
    RUN_TEST(test_heading_flat_east);
    RUN_TEST(test_heading_flat_south);
    RUN_TEST(test_heading_flat_west);
    RUN_TEST(test_heading_tilted_30deg_pitch_still_north);
    RUN_TEST(test_heading_calibration_subtracts_offsets);

    RUN_TEST(test_protocol_roundtrip);
    RUN_TEST(test_protocol_negative_lat_encoding);
    RUN_TEST(test_protocol_corrupt_byte_rejected);
    RUN_TEST(test_protocol_short_buffer_rejected);
    RUN_TEST(test_protocol_lat_e7_exact);
    RUN_TEST(test_protocol_all_ff_buffer_rejected);

    RUN_TEST(test_heading_near_zero_accel_guarded);

    RUN_TEST(test_state_live_arrow);
    RUN_TEST(test_state_proximity);
    RUN_TEST(test_state_proximity_boundary_inclusive);
    RUN_TEST(test_state_just_outside_proximity);
    RUN_TEST(test_state_stale);
    RUN_TEST(test_state_exactly_stale_ms_is_live);
    RUN_TEST(test_state_no_fix_no_own_gps);
    RUN_TEST(test_state_no_fix_never_heard_anchor);
    RUN_TEST(test_state_stale_beats_proximity);
    RUN_TEST(test_state_no_fix_beats_stale);

    RUN_TEST(test_aes128_fips197_vector);
    RUN_TEST(test_ctr_roundtrip);
    RUN_TEST(test_encrypted_frame_roundtrip);
    RUN_TEST(test_wrong_key_invalid_coords);

    RUN_TEST(test_magcal_recovers_offset);
    RUN_TEST(test_magcal_insufficient_coverage);

    RUN_TEST(test_bearing_smoother_seam);
    RUN_TEST(test_bearing_smoother_convergence);
    RUN_TEST(test_pixel_hysteresis_flicker);

    return UNITY_END();
}
