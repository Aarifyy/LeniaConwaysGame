#ifndef CREATURES_H
#define CREATURES_H

#include <map>
#include <span>
#include <string>
#include <vector>

// One kernel of a multi-kernel / multi-channel creature (e.g. fish, aquarium).
struct KernelParams
{
    std::vector<float> b;   // peak heights of the kernel rings
    float m{};              // growth centre
    float s{};              // growth width
    float h{ 1.f };         // weight of this kernel's growth
    float r{ 1.f };         // relative radius (kernel radius = R * r)
    int c0{};               // source channel
    int c1{};               // destination channel
};

struct Creature
{
    std::string name;
    int R{};                // kernel radius
    float T{ 1.f };         // time resolution (dt = 1 / T)

    // single kernel Lenia parameters (orbium, geminium, wanderer)
    float m{};
    float s{};
    std::vector<float> b;

    // multi kernel parameters (fish, aquarium, emitter, pacman)
    std::vector<KernelParams> kernels;

    // Larger than Life parameters (bosco only): birth range b1-b2, survival range s1-s2
    int b1{}, b2{}, s1{}, s2{};

    // size of the pattern
    int width{};
    int height{};
    int channels{ 1 };          // 3 for aquarium, emitter, pacman

    // flat 1D array of width * height * channels values (points at a constexpr std::array in Creatures.cpp)
    // single channel: cells[y * width + x]
    // multi channel:  cells[(channel * height + y) * width + x]
    std::span<const float> cells;
};

// Use like pattern().at("orbium"). Same keys as the tutorial: "bosco", "orbium", "geminium", "fish",
// "aquarium", "wanderer", "emitter", "pacman"
const std::map<std::string, Creature>& pattern();

#endif
