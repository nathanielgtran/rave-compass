#pragma once

#include <cstdint>

namespace ravecore {

/*
 * BearingSmoother — EMA on circular bearing via sin/cos accumulation.
 *
 * alpha in (0, 1]: higher = faster response, less smoothing.
 * alpha = 1.0 means no smoothing (raw passthrough).
 */
class BearingSmoother {
public:
    explicit BearingSmoother(float alpha = 0.2f);

    void addSample(float bearingDeg);

    float value() const;

    bool isValid() const;

    void reset();

private:
    float alpha_;
    float sinAcc_;
    float cosAcc_;
    bool  valid_;
};

/*
 * PixelHysteresis — commit pixel change only when bearing crosses margin degrees
 * past the bin boundary.
 *
 * numPixels: LED ring size (e.g. 12).
 * margin   : degrees past the adjacent bin boundary required to commit (default 6.0).
 */
class PixelHysteresis {
public:
    explicit PixelHysteresis(int numPixels = 12, float margin = 6.0f);

    int update(float bearingDeg);

    int current() const;

    void reset();

private:
    int   numPixels_;
    float margin_;
    int   current_;
    bool  valid_;
};

}
