#pragma once

#include <cstdint>

enum class DisplayMode {
    LIVE_ARROW,
    PROXIMITY,
    STALE,
    NO_FIX,
};

constexpr double   PROXIMITY_M  = 30.0;
constexpr uint32_t STALE_MS     = 10000;

/*
 * computeMode — determine current display mode from sensor inputs.
 *
 * distanceM        : haversine distance to anchor in metres
 * msSinceLastFrame : milliseconds since the last valid anchor frame was decoded
 * haveOwnFix       : true if the token's own GNSS has a valid fix
 * haveAnchorFrame  : true if at least one anchor frame has ever been received
 *                    (even if now stale)
 *
 * Precedence (highest first):
 *   1. NO_FIX     — !haveOwnFix OR !haveAnchorFrame
 *   2. STALE      — msSinceLastFrame > STALE_MS
 *   3. PROXIMITY  — distanceM <= PROXIMITY_M
 *   4. LIVE_ARROW — otherwise
 */
DisplayMode computeMode(double distanceM, uint32_t msSinceLastFrame,
                        bool haveOwnFix, bool haveAnchorFrame);
