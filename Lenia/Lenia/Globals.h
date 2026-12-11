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
#include "Creatures.h"
#include "tinycolormap.h"
#include "pocketfft_hdronly.h"

//------------------------CONSTANTS-------------------------------------------------------
//add a convolution with a kernal, size of k should always be (2r + 1)^2
const Creature& creature{ pattern().at("geminium") };
const int radius{ creature.R };
const int kernelSize{ (2 * radius + 1) * (2 * radius + 1) };
const float updateFrequency{ creature.T };
const int rings{ static_cast<int>(creature.b.size()) };


inline constexpr tinycolormap::ColormapType colormapType{ tinycolormap::ColormapType::Inferno }; //change colour map here, check tinycolormap repo for other types link to it will be in README
//----------------------------------------------------------------------------------------
#endif