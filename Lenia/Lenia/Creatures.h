#ifndef CREATURES_H
#define CREATURES_H

#include <map>
#include <span>
#include <string>
#include <vector>

// How the potential U of a kernel turns into a change of its destination channel (tutorial: "Growth or target")
enum class UpdateFunc
{
    Growth,     // bell(U, m, s) * 2 - 1           added as A + dt * h * growth
    Target      // bell(U, m, s) - A               asymptotic update, A moves towards bell(U, m, s)
};

// How the new cell value is kept within 0 - 1 (tutorial: "Soft clip")
enum class ClipMode
{
    Hard,       // clamp(x, 0, 1)
    Soft        // 1 / (1 + exp(-4 * (x - 0.5)))   logistic sigmoid
};

// One kernel of a creature. Single kernel creatures (orbium, geminium, wanderer) have exactly one of these,
// reading from and writing to channel 0.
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

    // every Lenia creature's kernels, single kernel creatures included (empty for bosco)
    std::vector<KernelParams> kernels;

    // update function for each channel, one entry per channel, indexed by a kernel's destination channel c1
    std::vector<UpdateFunc> channelFuncs;

    ClipMode clip{ ClipMode::Hard };      // Soft for pacman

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
