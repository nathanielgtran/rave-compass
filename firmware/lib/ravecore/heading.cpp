#include "heading.h"
#include <cmath>

static constexpr double RAD_TO_DEG = 180.0 / M_PI;

void applyCalibration(float& mx, float& my, float& mz, const MagCal& cal) {
    mx -= cal.offsetX;
    my -= cal.offsetY;
    mz -= cal.offsetZ;
}

double tiltCompensatedHeadingDeg(float mx, float my, float mz,
                                  float ax, float ay, float az) {
    double gMag = std::sqrt((double)ax * ax + (double)ay * ay + (double)az * az);
    if (gMag < 1e-9) {
        return 0.0;
    }

    double axN = ax / gMag;
    double ayN = ay / gMag;
    double azN = az / gMag;

    double sinPitch = -axN;
    if (sinPitch >  1.0) sinPitch =  1.0;
    if (sinPitch < -1.0) sinPitch = -1.0;

    double pitch = std::asin(sinPitch);
    double roll  = std::atan2(ayN, azN);

    double cosPitch = std::cos(pitch);
    double sinPitchVal = std::sin(pitch);
    double cosRoll  = std::cos(roll);
    double sinRoll  = std::sin(roll);

    double mxH = (double)mx * cosPitch  + (double)mz * sinPitchVal;
    double myH = (double)mx * sinRoll * sinPitchVal
               + (double)my * cosRoll
               - (double)mz * sinRoll  * cosPitch;

    double heading = std::atan2(-myH, mxH) * RAD_TO_DEG;

    if (heading < 0.0) heading += 360.0;
    return heading;
}
