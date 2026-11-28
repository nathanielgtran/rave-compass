#include "arrow.h"
#include <cmath>

double relativeAngleDeg(double bearingToAnchorDeg, double headingDeg) {
    double rel = bearingToAnchorDeg - headingDeg;

    rel = std::fmod(rel, 360.0);
    if (rel < 0.0) rel += 360.0;
    return rel;
}

int arrowPixel(double bearingToAnchorDeg, double headingDeg, int numPixels) {
    if (numPixels <= 0) return 0;

    double rel = relativeAngleDeg(bearingToAnchorDeg, headingDeg);

    double pixelWidth = 360.0 / numPixels;
    int pixel = static_cast<int>(std::floor((rel + pixelWidth * 0.5) / pixelWidth));

    return pixel % numPixels;
}
