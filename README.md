# Boggle

A C++ implementation of the classic word game **Boggle**, featuring a graphical board, a human vs. computer game mode, and an exhaustive word-search algorithm that lets the computer find every valid word left on the board after the player's turn.

![Language](https://img.shields.io/badge/language-C%2B%2B-blue)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Visual%20Studio-lightgrey)

## Overview

Boggle is played on a 4x4 grid of lettered dice. Players form words by tracing a path through adjacent letters (horizontally, vertically, or diagonally), without reusing a letter cube within the same word. Words must be at least four letters long.

This implementation supports:

- **Human turn** — enter words one at a time; each word is validated against the dictionary, checked for a valid path on the board, and scored.
- **Computer turn** — once the player is done, the computer performs an exhaustive depth-first search over the board to find every remaining valid word the player missed, scoring accordingly.
- **Custom or random boards** — choose to lay out your own letters, or let the game randomize a standard set of Boggle cubes.
- **Visual board** — cubes, live scoreboards, and highlighted letter paths are rendered in a graphics window as words are traced.

## How It Works

- **Board setup:** Standard 4x4 Boggle dice faces are shuffled and placed on the grid (or the player supplies their own 16 letters).
- **Word validation:** A word is accepted if it's in the dictionary, is at least 4 letters long, hasn't been used yet, and can be traced as a path of adjacent cubes on the board (implemented via backtracking/recursion).
- **Scoring:** Words score based on length — a 4-letter word is worth 1 point, a 5-letter word 2 points, and so on.
- **Computer search:** The computer recursively explores every possible path on the board, using prefix-checking against the dictionary (`containsPrefix`) to prune the search early, then records any new valid word the player didn't already claim.

## Getting Started

### Prerequisites

- Windows with **Visual Studio 2022**
- The included `StanfordCPPLib-vs2022` library (bundled in this repo) — provides the `Grid`, `Set`, `Vector`, `Lexicon`, and graphics (`GWindow`, `gobjects`, etc.) support used throughout the project.

### Build & Run

1. Open `Boggle.sln` in Visual Studio 2022.
2. Set `Boggle` as the startup project (if not already set).
3. Build and run (F5). A graphics window will open with game instructions in the console.

### Project Structure

```
├── Boggle.sln                     # Visual Studio solution
├── Boggle/                        # Main project (build config, resources)
├── src/
│   ├── Boggle.cpp                 # Game logic: setup, turns, word/path validation, scoring
│   ├── gboggle.cpp / gboggle.h    # Graphics layer: board, cubes, scoreboard rendering
├── StanfordCPPLib-vs2022/         # Bundled support library (Grid, Set, Lexicon, graphics, etc.)
└── Demo/                          # Prebuilt sample executable
```

## Gameplay

1. Choose whether to enter your own 16 letters or let the game randomize a standard cube set.
2. Enter words you can find on the board (empty input ends your turn).
3. Watch the computer sweep the board for every word you missed.
4. Compare final scores and play again.

## Acknowledgments

Built on top of the [Stanford C++ Library](https://github.com/stepp/cppdoc), which provides the collection classes (`Grid`, `Set`, `Vector`, `Lexicon`) and lightweight graphics library (`GWindow`, `gobjects`) used for the board rendering and dictionary lookups.
