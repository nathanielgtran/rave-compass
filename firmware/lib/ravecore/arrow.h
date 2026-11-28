#pragma once

double relativeAngleDeg(double bearingToAnchorDeg, double headingDeg);

/*
 * Maps bearing minus heading to the nearest LED-ring pixel index in [0, numPixels).
 * Pixel 0 is device-forward; pixels increase clockwise.
 */
int arrowPixel(double bearingToAnchorDeg, double headingDeg, int numPixels);
