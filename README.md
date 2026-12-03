# Dogflow

A small arcade game written in C with [raylib](https://www.raylib.com/).
Dogs fall from the sky — move the dog bed with your mouse to catch them before they hit the ground.

## How to play

Start a game from the main menu (**Play**). Dogs fall from the sky — catch them in the bed.

| Input | Action |
|-------|--------|
| Mouse, or `←`/`→` (`A`/`D`) | Move the dog bed |
| `Esc` / `P` | Pause / resume |
| `↑`/`↓` + `Enter`, or mouse click | Choose menu items |
| `R` | Restart from the game-over screen |

- Each dog you catch is worth **100 points**.
- Each dog you miss costs **1 life**. You start with **3 lives** (max 5). The game ends when you run out.
- Every **1000 points** a bone falls. Catch it for **+1 life**, or **+300 points** if your lives are already full.
- Every **500 points** the **level** goes up: dogs spawn more often and fall faster.
- Your best score is saved to `highscore.dat` and shown in the menu and HUD.
- The game pauses automatically when the window loses focus.

Screens: main menu → How to Play → playing → pause menu (Resume / Restart / Main Menu) →
game over (score, best score, level, time played; Play Again / Main Menu).

Gameplay values (speeds, lives, points, difficulty curve) live in `src/defines.h`.

## Building

### Quick build (macOS / Linux, raylib installed system-wide)

Install raylib (`brew install raylib` on macOS), then from the project root:

```sh
# Release
clang -std=c17 -O2 -DNDEBUG -isystem /opt/homebrew/include src/*.c \
      -L/opt/homebrew/lib -lraylib -o dogflow

# Debug: warnings as errors + sanitizers
clang -std=c17 -g -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Werror \
      -fsanitize=address,undefined -fno-omit-frame-pointer \
      -isystem /opt/homebrew/include src/*.c \
      -L/opt/homebrew/lib -lraylib -o dogflow
```

On Linux, adjust the include/library paths (or use `pkg-config --cflags --libs raylib`).

### premake (raylib-quickstart)

The project was started from [raylib-quickstart](https://github.com/raylib-extras/raylib-quickstart),
which builds raylib from source with premake. Its `build/` folder is not committed; copy it from the
quickstart, then:

```sh
cd build
./premake5.osx gmake2   # premake5 gmake2 on Linux, premake5.exe vs2022 on Windows
cd ..
make
```

Output goes to `bin/`.

### Running

Run the game **from the project root** — assets are loaded from `resources/` relative to the working directory:

```sh
./dogflow
```

## Project structure

```
src/
  main.c          Window setup, main loop, module init/shutdown
  game.c/.h       Screens (menu, help, playing, paused, game over), rules, difficulty, HUD
  defines.h       Screen size, file paths and gameplay constants
  dogs.c/.h       Falling dogs: fixed-size pool, spawn, update, draw
  bone.c/.h       Bonus bone that grants extra lives
  bed.c/.h        Mouse/keyboard-controlled bed and catch detection
  score.c/.h      Score and lives
  highscore.c/.h  Best score, saved to highscore.dat
  menu.c/.h       Reusable keyboard + mouse menu widget
  popup.c/.h      Floating "+100" / "LEVEL 2!" texts
  gamestate.c/.h  Which screen is active
resources/        Textures (dog sprite sheet, bone, bed)
include/          Third-party helper headers
CLAUDE.md         C coding guidelines for this project
```

Each module that draws owns its texture through `XxxInit()` / `XxxShutdown()`. Entity modules report
what happened (e.g. dogs caught/missed), and `game.c` applies the game rules.
