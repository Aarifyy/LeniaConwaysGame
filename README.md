# Cellular Automata: Conway's Game of Life & Lenia

C++ simulations of artificial life, built with SFML 3.

## Projects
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
A generalised version of Conways game of life which uses a kernel of radius 5, this means it has 121 cells, and the centre cell contributes to its weight unlike the kernal for Conways Game of life. Makes it more demanding as the convolution requires more steps and the output is pretty slow without clear any optimisations. The growth function is also different to the growth function of that in Conway's Game of life. This results in different and more complex life forms. below is a demo starting with random cells on a 256x256 grid.

![Ltl Demo](images/LargerThanLife.gif)

### Primordia

Another generalised version of Conways game of life, which uses the original kernal of radius 1, but the growth function is different and this version supports multiple states. as more states are available I cant just use white and black cells but instead introduced cold and warm, where the colder colours represent the lower states like 0 and warm represents the max state, to get any state in between I first convert the colour from RGB to HSV to lerp the colours (hsv lerp gives it a more visual pattern unlike rgb lerp which interpolates straight from one colour to the other) from the cold colour to the warm colour. all cells usually die if the simulation only supports less than 7 states (found out by testing it by exhaustion), where at 7 states you will start to maintain the life (its mostly static) and beyond that you start to get more complex patterns up until a certain point where it just looks saturated, if you increase the states to like 150 it starts to look like crying obsidian (from minecraft) a little bit if you pick the right colours for warm and cold (extremely dark purple for cold and violet for warm). 

Optimised the reading and writing to the cells by instead of passing a vector by reference into a function to copy that to another vector to edit that and then after editing, copy that back to the cells I start by keeping 2 vectors at all times as initialising vectors and copying values around takes a toll. Instead of reading from a vector I read from a vector pointer which points at one of the vectors that contains the cells information to then switch the adress its pointing to every tick so no vectors are being created and discarded every frame.

![Primordia Demo](images/Primordia.gif)

### Lenia
a continuous version of Game of Life where cells hold
values from 0 to 1 and update through a convolution kernel and growth
function, producing creatures that move.

[IN PRODUCTION]

## How it works
I use SFML, for the window and the drawing. First I get a texture of a certain size, perfomance drops with larger textures as the texture determines the number of cells within the grid. For conways game of life a simple conditional statement is enough to get it running, but working towards lenia starting off with larger than life (check ltl-working tag) which generalises conways game of life by using convolution with kernels. Running the larger than life on a 256x256 grid was a little slow as the framerate cap was set to 60 but the ticks were happening much slower. Looking to use CUDA in order to speed up calculations and make it more efficient and fast.

## Performance
This is for when the lenia side is finished and as I introduce more pixels the program will slow down and will require optimisations and some GPU programming.

| Version | Grid | Time per step |
|---|---|---|
| Naive CPU | 256×256 | [x] ms |
(GPU versions coming: OpenMP, CUDA, HIP)

## Building
- Windows, Visual Studio 2022 or later
- SFML 3: Check https://www.sfml-dev.org/tutorials/3.1/getting-started/visual-studio/#creating-and-configuring-an-sfml-project all that is required is the window and graphic libraries
- Open `Lenia/Lenia/Lenia.slnx` and build or look through the tags to see previous versions like larger than life and primordia.

## Credits
- Lenia: Bert Wang-Chak Chan, "Lenia: Biology of Artificial Life" (2019)
- The guide to understanding the concepts: https://colab.research.google.com/github/OpenLenia/Lenia-Tutorial/blob/main/Tutorial_From_Conway_to_Lenia.ipynb
