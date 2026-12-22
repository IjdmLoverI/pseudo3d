# pseudo3d

A small 3D maze in the Windows console, drawn with ray casting. Walk around with the keyboard.

![The maze seen from inside](docs/screenshot.png)

## Play

| Key | Action |
| --- | --- |
| W / S or Up / Down | walk forward / back |
| A / D or Left / Right | turn left / right |
| Q or Esc | quit |

Use a console window that is at least 120 columns wide and 41 rows high.

## Build

Needs Windows, CMake 3.16 or newer and a C++20 compiler (for example Visual Studio).

    cmake -B build
    cmake --build build --config Release

Run `build\Release\pseudo3d.exe`. The tests run with `ctest --test-dir build -C Release`.
A Windows build of every pull request is also made by GitHub Actions (see the Actions tab).

## How it works

The maze rules and the picture are in `src/maze.cpp` and have no console calls, so they have tests.
`src/main.cpp` only reads keys and writes the picture to the console.
`pseudo3d --frame` prints one picture as text; that is how the screenshot above was made.

## Credit and licence

This is based on the "Command Line FPS" tutorial by javidx9 (OneLoneCoder):
https://github.com/OneLoneCoder/Javidx9 (folder `ConsoleGameEngine/BiggerProjects/FirstPersonShooter`).
The code follows that tutorial, with fixes and tests added here.
It is not MIT. The tutorial code is under the OLC-3 licence, which applies here too; see `LICENSE`.

An early hobby project from 2023, tidied up in December 2026.
