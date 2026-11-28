#include "state.h"

DisplayMode computeMode(double distanceM, uint32_t msSinceLastFrame,
                        bool haveOwnFix, bool haveAnchorFrame) {
    if (!haveOwnFix || !haveAnchorFrame) return DisplayMode::NO_FIX;

    if (msSinceLastFrame > STALE_MS) return DisplayMode::STALE;

    if (distanceM <= PROXIMITY_M) return DisplayMode::PROXIMITY;

    return DisplayMode::LIVE_ARROW;
}
