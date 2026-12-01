#include <iostream>
#include <algorithm>
#include <array>
#include "customUtilities.h"

std::array<float, 3> RGBtoHSV(const std::uint8_t red, std::uint8_t green, std::uint8_t blue)
{
    float r{ static_cast<float>(red) / 255.f };
    float g{ static_cast<float>(green) / 255.f };
    float b{ static_cast<float>(blue) / 255.f };

    std::array<float, 3> hsv{};
    float max{ std::max({r,g,b}) };
    float min{ std::min({r,g,b}) };
    float d{ max - min };

    if (d == 0)
        hsv[0] = 0;
    else if (r == max)
        hsv[0] = 60 * ((static_cast<float>(g) - static_cast<float>(b)) / d);
    else if (g == max)
        hsv[0] = 60 * ((static_cast<float>(b) - static_cast<float>(r)) / d + 2);
    else if (b == max)
        hsv[0] = 60 * ((static_cast<float>(r) - static_cast<float>(g)) / d + 4);

    if (hsv[0] < 0)
        hsv[0] += 360;

    hsv[1] = (max == 0) ? 0 : d / max;
    hsv[2] = max;

    return hsv;
}

std::array<std::uint8_t, 3> HSVtoRGB(float hue, float saturation, float brightness)
{
    std::array<float, 3> tempRgb{};
    float c{ brightness * saturation };
    float x{ c * (1 - std::abs(std::fmod(hue / 60.f, 2.f) - 1)) };
    float m{ brightness - c };

    if (0 <= hue && hue <= 60)
        tempRgb = { c, x, 0.f };
    else if (60 < hue && hue <= 120)
        tempRgb = { x, c, 0.f };
    else if (120 < hue && hue <= 180)
        tempRgb = { 0, c, x };
    else if (180 < hue && hue <= 240)
        tempRgb = { 0, x, c };
    else if (240 < hue && hue <= 300)
        tempRgb = { x, 0, c };
    else if (300 < hue && hue <= 360)
        tempRgb = { c, 0, x };

    tempRgb = { 255 * (tempRgb[0] + m), 255 * (tempRgb[1] + m), 255 * (tempRgb[2] + m) };
    std::array<std::uint8_t, 3> rgb{ static_cast<std::uint8_t>(std::round(tempRgb[0])), static_cast<std::uint8_t>(std::round(tempRgb[1])), static_cast<std::uint8_t>(std::round(tempRgb[2])) };
    return rgb;
}