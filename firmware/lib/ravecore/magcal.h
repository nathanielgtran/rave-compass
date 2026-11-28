#pragma once

#include "heading.h"

namespace ravecore {

/*
 * MagCalSession — stateful accumulator for hard-iron calibration.
 *
 * Usage:
 *   MagCalSession cal;
 *
 *   while (collecting) cal.addSample(mx, my, mz);
 *   if (cal.isSufficient()) store(cal.result());
 *   else show_error();
 */
class MagCalSession {
public:

    explicit MagCalSession(float rangeThreshold = 20.0f);

    void addSample(float x, float y, float z);

    bool isSufficient() const;

    MagCal result() const;

    void reset();

private:
    float minX_, maxX_;
    float minY_, maxY_;
    float minZ_, maxZ_;
    float threshold_;
    bool  hasData_;
};

}
