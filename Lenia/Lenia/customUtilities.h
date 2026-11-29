#ifndef CUSTOM_UTILITIES
#define CUSTOM_UTILITIES
std::array<float, 3> RGBtoHSV(const std::uint8_t red, std::uint8_t green, std::uint8_t blue);

std::array<std::uint8_t, 3> HSVtoRGB(float hue, float saturation, float brightness);

#endif