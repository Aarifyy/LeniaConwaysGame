#ifndef GLOBALS_H
#define GLOBALS_H
#include <vector>
#include <complex>
#include <array>
#include <iostream>
#include <cstdlib>
#include <math.h>
#include <algorithm>
#include <utility>

#include <SFML/Graphics.hpp>
#include <cufft.h>

//#include "Creatures.h"
#include "tinycolormap.h"
#include "pocketfft_hdronly.h"
#include "cudaFunctions.h"


//------------------------CONSTANTS-------------------------------------------------------
//add a convolution with a kernal, size of k should always be (2r + 1)^2
//Creature thats going to be placed at the start of the program
const Creature& creature{ pattern().at("geminium") };
const float scale{ 5.f };
const int radius{ static_cast<int>(round(creature.R * scale)) };
const int kernelSize{ (2 * radius + 1) * (2 * radius + 1) };
const float updateFrequency{ creature.T };

bool useCuda{ true };

constexpr std::string_view pngFile{ "assets/1024white.png" };
constexpr int frameRateLimit{ 120 };
inline constexpr tinycolormap::ColormapType colormapType{ tinycolormap::ColormapType::Viridis }; //change colour map here, check tinycolormap repo for other types link to it will be in README
//----------------------------------------------------------------------------------------
#endif