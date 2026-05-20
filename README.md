# TicTacToe LV2

Source code for a C++20 Tic-tac-toe game with terminal mode and SDL2 GUI mode.

## Repository Layout

```text
level-2/
  CMakeLists.txt
  assets/
  src/
  grader.py
  project-lv2.pdf
```

Only source files, assets, and documentation should be committed. Do not commit `build/`, `game.exe`, object files, logs, or other generated files because they depend on each machine's compiler paths and environment.

## Requirements

- CMake 3.16+
- C++20 compiler
- SDL2
- SDL2_ttf
- SDL2_mixer
- pkg-config

### Windows with MSYS2 UCRT64

Install [MSYS2](https://www.msys2.org/), open the **UCRT64** terminal, then run:

```sh
pacman -S --needed \
  mingw-w64-ucrt-x86_64-gcc \
  mingw-w64-ucrt-x86_64-cmake \
  mingw-w64-ucrt-x86_64-make \
  mingw-w64-ucrt-x86_64-pkgconf \
  mingw-w64-ucrt-x86_64-SDL2 \
  mingw-w64-ucrt-x86_64-SDL2_ttf \
  mingw-w64-ucrt-x86_64-SDL2_mixer
```

## Build

From the repository root:

```sh
cd level-2
cmake -S . -B build
cmake --build build
```

CMake copies `assets/` next to the compiled executable after building, so asset paths remain portable on another computer.

## Run

Terminal mode:

```sh
./build/game
```

SDL GUI mode:

```sh
./build/game --gui_flag
```

Show help:

```sh
./build/game --help
```

On Windows PowerShell, use:

```powershell
.\build\game.exe --gui_flag
```

## Upload to GitHub

Create an empty GitHub repository first, then run these commands from the repository root:

```sh
git init
git add README.md .gitignore level-2/CMakeLists.txt level-2/src level-2/assets level-2/grader.py level-2/project-lv2.pdf
git commit -m "Initial TicTacToe LV2 source release"
git branch -M main
git remote add origin https://github.com/<your-username>/<your-repo>.git
git push -u origin main
```

If `build/` or `game.exe` were already tracked before adding `.gitignore`, remove them from Git tracking once:

```sh
git rm -r --cached level-2/build
git rm --cached level-2/game.exe level-2/log.txt
git add .gitignore README.md
git commit -m "Ignore generated build files"
```

This only removes those generated files from the repository history going forward; it does not delete your local files.
