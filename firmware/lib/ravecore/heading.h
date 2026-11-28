#pragma once

#include <cstdint>

struct MagCal {
    float offsetX;
    float offsetY;
    float offsetZ;
};

/*
 * applyCalibration — subtract hard-iron offsets from raw magnetometer readings.
 * Modifies mx, my, mz in-place.
 */
void applyCalibration(float& mx, float& my, float& mz, const MagCal& cal);

/*
 * tiltCompensatedHeadingDeg — heading of the device's X-axis relative to
 * magnetic north, in degrees [0, 360).
 *
 * mx, my, mz : calibrated magnetometer values (arbitrary units, same scale)
 * ax, ay, az : raw accelerometer values (arbitrary units, gravity direction
 *              is what matters — absolute magnitude is normalised internally)
 *
 * Returns heading in [0, 360). North = 0, East = 90.
 * Undefined (returns 0.0) if ax == ay == az == 0 (degenerate accel input).
 */
double tiltCompensatedHeadingDeg(float mx, float my, float mz,
                                  float ax, float ay, float az);
