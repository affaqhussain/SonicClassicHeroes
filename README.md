# Sonic Classic Heroes

[![build](https://github.com/affaqhussain/SonicClassicHeroes/actions/workflows/build.yml/badge.svg)](https://github.com/affaqhussain/SonicClassicHeroes/actions/workflows/build.yml)
![C++14](https://img.shields.io/badge/C%2B%2B-14-blue)
![SFML](https://img.shields.io/badge/SFML-2.5%2B-green)

A 2D side-scrolling platformer in C++ and SFML, built as an Object-Oriented Programming course project.
Three heroes share one health bar, three zones have their own physics, and a boss drills away the floor.

| Labyrinth Zone | Ice Cap Zone |
|---|---|
| ![Labyrinth](docs/screenshots/labyrinth.png) | ![Ice Cap](docs/screenshots/icecap.png) |
| **Death Egg Zone** | **Boss fight** |
| ![Death Egg](docs/screenshots/deathegg.png) | ![Boss](docs/screenshots/boss.png) |

## Features
- Switch between three characters: speed, 7-second team flight and wall-breaking punch
- Follower AI for the two inactive characters
- Per-zone physics: normal, slippery ice and low gravity
- Four enemy types and a multi-phase boss
- Collapsing floors, spikes, springs, one-way platforms and bottomless pits
- Save and continue, top-ten leaderboard, options menu and a cheat code
- Levels stored as editable text grids

## Design

| Concept | Where |
|---|---|
| Inheritance and polymorphism | `Entity > Enemy > FlyingEnemy > BeeBot` |
| Template method | `Enemy::update()` calls the virtual `behave()` |
| Composition over inheritance | `Character` owns `Ability` objects (flight, punch) |
| State pattern | one `GameState` subclass per screen |
| Factory | `Level::create()` |
| Templates and RAII | `EntityList<T>` owns and frees its entities |

No global variables; game objects receive the services they need by reference.

![UML class diagram](docs/uml.png)

## Build

```bash
sudo apt install g++ cmake libsfml-dev      # Ubuntu / WSL
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/game
```

On Windows, install SFML 2.6 and pass `-DSFML_DIR=<SFML>/lib/cmake/SFML` to the first `cmake` command.
SFML 3 is not supported. To run the game, add the files listed in [Data/ASSETS.md](Data/ASSETS.md).

## Controls
| Key | Action |
|---|---|
| Arrows | Move; Down rolls |
| Space / Up | Jump; press again as Tails to fly |
| X | Punch (Knuckles) |
| Z | Switch character |
| Esc / Enter | Pause |

## Project layout
    src/     C++ sources and headers
    Data/    level files and original art and music
    docs/    class diagram and screenshots

## Credits and legal
Developed with AI assistance (Claude).
This is a non-commercial, educational fan project. Sonic the Hedgehog and related characters are
trademarks of SEGA, which is not affiliated with and does not endorse this project.
SEGA sprites and audio are not distributed here; they appear only in the screenshots.
The code is under the [MIT License](LICENSE).
