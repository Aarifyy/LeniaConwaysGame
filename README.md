# Cellular Automata: Conway's Game of Life & Lenia

C++ simulations of artificial life, Windows and visuals built with SFML 3, Enhanced with CUDA.

## Project

This README contains information about the stages of implementing lenia starting from the basic Conway's Game of life. The lower you go the more interesting it will be and thank you for reading this!

If you want to run this and do not have an NVIDIA GPU (sorry to those with AMD Graphics) set useCuda in globals.h to false and use a smaller world size as computation wouldn't be as fast. note when changing worldSizes by changing the png file to a higher resolution image, you may need to change the scale as well so the creature is a suitable size in relative to the world as some behaviour is undefined when the creature and the world is disproportionate.

All creatures listed at the bottom of the creatures.cpp file should work except from bosco because it isnt supported, otherwise have fun messing around with the settings.

### Conway's Game of Life


![Conways demo](images/ConwaysGame.gif)

Gliders in the gif may seem to not be moving properly as the gif only got a frame for every 4 ticks that happened in the simulation (I think)

A simple artifical life form governed by 4 simple rules, this game is ran on a grid.
Rules: 
1. Death by underpopulation, if the surrounding cells of an alive cell is less than 2 then it will die. 
2. Death by overpopulation, if the surrouning cells of an alive cell is greater than 3 then it will die.
3. Survival, if the surrounding cells of an alive cell is 2 or 3 then this cell will live on to the next generation.
4. Birth, if an dead/empty cell has exactly 3 surrounding alive cells then a new cell will be born in that empty cell.

### Larger than Life
A generalised version of Conways game of life which uses a kernel, a kernel is used to apply convolution to a grid (learnt from https://www.youtube.com/watch?v=C_zFhWdM4ic) which explains convolution with a kernel, this is used usually for image processing but as the game of life is ran on a grid the same idea could be used. the kernal in the game of life uses a radius of 1 where theres 9 values with a centre value, If you make a 2d array of a 3x3 you could see that the radius is 1 as theres only 1 value from the centre to go out of the scope of the array.

The kernel used in ConwaysGame of life is = [[1, 1, 1]
                                            [ 1, 0, 1]
                                            [ 1, 1, 1]]

You can see that 0 is the centre and where the 1 is is describing the cells that surround it should be accounted for when calculating the weight or in the case of conways game the number of neighbouring cells that are alive.

 a kernel of radius 5, this means it has 121 cells, and the centre cell contributes to its weight unlike the kernal for Conways Game of life as the centre value is also 1 and not 0. A larger kernel Makes it more demanding as the convolution requires more steps and the output is pretty slow without clear any optimisations. The growth function is also different to the growth function of that in Conway's Game of life. This results in different and more complex life forms. below is a demo starting with random cells on a 256x256 grid.

![Ltl Demo](images/LargerThanLife.gif)

### Primordia (Lenia's Precursor)

Another generalised version of Conways game of life, which uses the original kernal of radius 1, but the growth function is different and this version supports multiple states. as more states are available I cant just use white and black cells but instead introduced cold and warm, where the colder colours represent the lower states like 0 and warm represents the max state, to get any state in between I first convert the colour from RGB to HSV to lerp the colours (hsv lerp gives it a more visual pattern unlike rgb lerp which interpolates straight from one colour to the other) from the cold colour to the warm colour. all cells usually die if the simulation only supports less than 7 states (found out by testing it by exhaustion), where at 7 states you will start to maintain the life (its mostly static) and beyond that you start to get more complex patterns up until a certain point where it just looks saturated, if you increase the states to like 150 it starts to look like crying obsidian (from minecraft) a little bit if you pick the right colours for warm and cold (extremely dark purple for cold and violet for warm). 

Optimised the reading and writing to the cells by instead of passing a vector by reference into a function to copy that to another vector to edit that and then after editing, copy that back to the cells I start by keeping 2 vectors at all times as initialising vectors and copying values around takes a toll. Instead of reading from a vector I read from a vector pointer which points at one of the vectors that contains the cells information to then switch the adress its pointing to every tick so no vectors are being created and discarded every frame.

![Primordia Demo](images/Primordia.gif)

### Lenia
a more advanced version of Primordia cells hold float values from 0 to 1 and update through a convolution kernel and growth function, producing creatures that move. the growth function and the initialisation of the kernal has been updated to use a kernal has been updated so that instead of using conditional statements its been changed to use a bell curve instead (like a normal distribution). Most creatures need specific bell curves to exist and this is done by changing the variables m and s parameters in the function. Heres a visual representation of this bell curve from Desmos and how it transforms with different parameters

![Bell Curve 1](images/BellCurve1.png)

right now it looks just like a normal distribution from statistics or some other place you might see a curve like this. m is used to change the position of the curve itself or its peak as you can see if i change m to be anything other than 0 the curve shifts so the peak is at the value of m

![Bell Curve M Representation](images/BellCurve2.png)

the other value s determines the width of the bell curve, where when s is approaching 0 the curve gets skinner (when the curve is 0 the curve dissapears in desmos but its actually undefined due to a divide by 0 error so s &ne; 0). when s is larger the curve gets fatter, none of these values m or s change the height of the peak its always at a height of 1 and nothing else (unless you set s to 0 which you cant really).

![Bell Curve S Representation](images/BellCurve3.png)

if the growth function was conditional statemens the graph would just look like a bunch of blocks going up and down which isnt a continuous graph. adding this function makes it continuous.

new files called Creatures.h and Creatures.cpp contain predefined creatures made by others and not me such as the popular Orbium. Within the Creatures class theres variables for starting cells and m and s for the growth functions. where you can set the chosen creature within the const variable at the top of the main.cpp file

Heres the Orbium

![Orbium](images/Orbium.gif)

if you've noticed the colours are extremely horrible or you might not tell but you will be after seeing the fix. After doing some research someone named Yuki Koyoma made a header only file called tinycolormap which allows you to interpolate values between colormaps. The previous way I was doing it was by converting my RGB color to HSV then using linear interpolation to lerp the colour from the cold colour to the warm colour based on a number from 0 - 1, I used the same colour pallete as virdis but didn't quite get the right colours, tinycolormap fixed this problem as you can tell based on the gif below.

![tinycolormapFix](images/OrbiumTinycolorMap.gif)

as you can see the transition between the colder colour to the warmer colors are so much better. Now in main.cpp you can define the colormapType to change the colors to get some better effects in. My HSV to RGB converter functions should stick around in case I need them some time. Heres another colour map being used called Inferno.

![InfernoColormapType](images/OrbiumInferno.gif)

I think it looks a lot better than Viridis in my opinion and really looks like the lenia that everyone knows big thanks to Yuki Koyoma credits will be at the bottom and you can find out more about the color map header file on their GitHub repo.

Used pocketfft (credits below), to do the fast fourier transform to do the convolutions more efficiently going form O(N^2) operations to O(NlogN) which is a drastic improvement in speed as the world space scales to higher sizes.

Added Multiring kernels so if you were to imagine it it would look like ripples in water were the height of the wave is like the weight that number has. This allows for more complex life forms like the Hydrogeminium

![Hydrogeminium](images/hydrogeminium.gif)

Added Multiple kernels, it would be pretty hard to imagine but lets say we had multiple multiring kernels, thats like dropping multiple pebbles into a lake to create multiple sources of ripples were each one is a kernel (unlike real ripples the kernels are just constant so think of it being a static image of ripples, I hope I'm not being confusing). now with each of these kernels we do a convolution on the world space or the cells whatever you want to call them add all the seperate outputs from each convolution and run it through the growth function to add that output to a total and finally find the mean which is done by dividing by the number of kernels. You then update the cells by the old cells + the mean growth multiplied by the update period. With multiple kernels you can make lifeforms like the fish. I wouldn't call this a fish but I'm not the one to judge or maybe its like a fish moving its entire fishtank.

![Fish](images/fish.gif)

Added Multiple Channels split into red green and blue, and during convolution each kernel would have its own source channel and output channel where they read a channel and edit another channel. This makes life forms much more advanced, here is a representation of a life form called the aquarium or Tessellatium either way you can't really find images of this on google as its so niche. My one looks better than the tutorials demo as I ran it on a 265x265 rather than a 64x64. I also introduced a global variable scale which I should've done a long time ago which allows to scale the organism to the correct size in relative to the world so it thrives properly rather than it doing some undefined stuff.

![Aquarium](images/aquarium.gif)

It's really looking like cellular life now with a couple of organisms here an there 

![AquariumLife](images/AquariumLifeForms.png)

## Asymptotic Upddate

This changes lenia from updating the world with more than just a growth function. Implemented the target function you can see the creature called the wanderer who uses 1 kernel, 1 channel but uses the target function for updates instead of the growth function, this target function isn't that much different to the growth function but simple changes makes big differences in lenia.

![Wanderer](images/wanderer.gif)

Back to multi channel and multi kernel lenia you can bring in the asymptotic update and have different channels use different update functions, the smooth glider gun takes advantage of this giving a creature that looks like it emits smaller creatures looking pretty similar to the gliders in larger than life.

![SmoothGliderGun](images/SmoothGliderGun.gif)

introducing something called soft clipping, which instead of snapping whatevers greater or less than one into either 1 or 0, the function works in a way as you approach +inf the function approaches 1, and -inf it approaches -1, but the graph is basically at 1 when x = 2, and -1 when x = -1, so the gradient is most dominant between x = -1 and x = 2. anyway a creature called pacman uses this soft clipping to achieve something that looks like a blob going around eating donuts.

![Pacman](images/pacman.gif)

That sums up most of the current creatures out there.

## How it works
I use SFML, for the window and the drawing. First I get a texture of a certain size, perfomance drops with larger textures as the texture determines the number of cells within the grid. For conways game of life a simple conditional statement is enough to get it running, but working towards lenia starting off with larger than life (check ltl-working tag) which generalises conways game of life by using convolution with kernels. Running the larger than life on a 256x256 grid was a little slow as the framerate cap was set to 60 but the ticks were happening much slower. Looking to use CUDA in order to speed up calculations and make it more efficient and fast.

## Performance
Benchmarked with the Tessellatium gyrans (aquarium) creature: 3 channels, 15 kernels, kernel radius 120 (scale 10). Release build, average time per simulation step with no rendering.

| Grid | CPU (pocketfft, 1 thread) | GPU (CUDA + cuFFT) | Speedup |
|---|---|---|---|
| 256×256 | 16.3 ms | 0.64 ms | **25×** |
| 512×512 | 101.8 ms | 3.39 ms | **30×** |
| 1024×1024 | 439.1 ms | 13.97 ms | **31×** |
| 2048×2048 | 3494 ms | 74.8 ms | **47×** |

At 1024×1024 the CPU manages about 2 steps per second, while the GPU runs at about 70, which is what makes the large smooth worlds possible. The GPU times include copying the world to the GPU and back every step, so there is still room to go faster by keeping everything on the GPU.

The GPU output matches the CPU: after 10 steps from the same start, the largest difference in any cell is under 1e-5 at every grid size, which is just floating point rounding.

Hardware: AMD Ryzen 7 8845HS (CPU), NVIDIA RTX 4050 Laptop GPU.

## Building
- Windows, Visual Studio 2022 or later
- SFML 3: Check https://www.sfml-dev.org/tutorials/3.1/getting-started/visual-studio/#creating-and-configuring-an-sfml-project all that is required is the window and graphic libraries
- Open `Lenia/Lenia/Lenia.slnx` and build or look through the tags to see previous versions like larger than life and primordia.

## Credits
- Lenia: Bert Wang-Chak Chan, "Lenia: Biology of Artificial Life" (2019)
- The guide to understanding the concepts: https://colab.research.google.com/github/OpenLenia/Lenia-Tutorial/blob/main/Tutorial_From_Conway_to_Lenia.ipynb
- tinycolormap: https://github.com/yuki-koyama/tinycolormap
- pocketfft: https://github.com/mreineck/pocketfft
## Study Credits
Credits to the videos and sites that helped me understand the tricky concepts
- 3Blue1Brown: Learning what convolution is, https://www.youtube.com/watch?v=KuXjwB4LzSA. Learning about Fourier Transform, https://www.youtube.com/watch?v=spUNpyF58BY.
