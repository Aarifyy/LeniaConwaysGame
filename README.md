# Cellular Automata: Game of Life & Lenia

C++ simulations of artificial life, built with SFML 3.

![Lenia demo](images/lenia.gif)

## Projects
### Conway's Game of Life
A simple artifical life form governed by 4 simple rules, this game is ran on a grid.
Rules: 
1. Death by underpopulation, if the surrounding cells of an alive cell is less than 2 then it will die. 
2. Death by overpopulation, if the surrouning cells of an alive cell is greater than 3 then it will die.
3. Survival, if the surrounding cells of an alive cell is 2 or 3 then this cell will live on to the next generation.
4. Birth, if an dead/empty cell has exactly 3 surrounding alive cells then a new cell will be born in that empty cell.

### Lenia
a continuous version of Game of Life where cells hold
values from 0 to 1 and update through a convolution kernel and growth
function, producing creatures that move.

## How it works
[3–4 short bullets in your own words: the grid, the kernel/convolution,
the growth function, drawing via a pixel buffer and one texture.]

## Performance
| Version | Grid | Time per step |
|---|---|---|
| Naive CPU | 256×256 | [x] ms |
(GPU versions coming: OpenMP, CUDA, HIP)

## Controls
- [Click: toggle cell]
- [Space: pause/play]

## Building
- Windows, Visual Studio 2022 or later
- SFML 3: [how you installed it]
- Open `Lenia/Lenia/Lenia.slnx` and build

## Credits
- Lenia: Bert Wang-Chak Chan, "Lenia: Biology of Artificial Life" (2019)