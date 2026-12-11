# CHIP-8 Emulator

[![CI](https://github.com/Pornpipat-Ketkaew/chip8-emulator/actions/workflows/ci.yml/badge.svg)](https://github.com/Pornpipat-Ketkaew/chip8-emulator/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/Pornpipat-Ketkaew/chip8-emulator)](https://github.com/Pornpipat-Ketkaew/chip8-emulator/releases/latest)
[![Web version](https://github.com/Pornpipat-Ketkaew/chip8-emulator/actions/workflows/pages.yml/badge.svg)](https://pornpipat-ketkaew.github.io/chip8-emulator/)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

A CHIP-8 emulator written from scratch in modern C++17, with SDL2 for graphics, keyboard input and sound.

CHIP-8 is a simple virtual computer from the 1970s. This project emulates its CPU, memory, display, keypad and timers, so it can run original CHIP-8 programs and games.

**▶ [Play it in your browser](https://pornpipat-ketkaew.github.io/chip8-emulator/)** (no download needed) · **[Download for Windows](https://github.com/Pornpipat-Ketkaew/chip8-emulator/releases/latest)**

![Demo: Br8kout running in the emulator](docs/demo.gif)

![The web version paused in the debugger: registers, stack and the disassembled instructions around the program counter](docs/web-debugger.png)

## Features

- **34 of the 35 CHIP-8 instructions** (`0NNN`, which runs native 1802 machine code, is intentionally skipped, like in most emulators)
- **Switchable quirks** for the three common platforms: CHIP-8 (COSMAC VIP), SUPER-CHIP and XO-CHIP, as presets or one by one in the web page
- 64×32 monochrome display with XOR sprite drawing and collision detection
- 16-key hexadecimal keypad mapped to the PC keyboard (works with any keyboard layout)
- 60 Hz delay and sound timers, with a 440 Hz beep
- Safe against broken programs: memory access is bounded, stack overflow/underflow is caught, and oversized ROMs are rejected
- **34 unit tests** (GoogleTest) for instructions, flags, timers, keys, each quirk, the disassembler and edge cases
- **Passes the community [CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite)** (opcodes, flags and quirks on all three platforms), checked in CI by comparing the final screen of each test ROM (see [Test ROM results](#test-rom-results))
- **Runs in the browser**: compiled to WebAssembly with Emscripten and published on GitHub Pages
- **Built-in debugger on the web page**: pause, step one instruction at a time, and watch the registers, stack and a live disassembly (`Chip8::disassemble` turns opcodes like `D015` into `DRW V0, V1, 5`)
- Six free games to pick from, a speed control (instructions per frame), and an on-screen keypad for phones
- **Automated with GitHub Actions**: tests on Linux, macOS and Windows for every push (warnings are errors), a run under AddressSanitizer and UBSan, a line-coverage check of the core (at least 90%), Windows release packages for every version tag, and automatic deployment of the web version

## How it works

The emulator core (`src/chip8.cpp`) is pure C++ with no graphics code, so it can be unit tested on its own. The SDL front end (`src/main.cpp`) only handles the window, keyboard and speaker. The same front end also builds for the web: on the desktop a normal loop calls `runFrame()`, while in the browser `emscripten_set_main_loop` calls it 60 times per second so the page never freezes.

Each frame (60 times per second), the main loop:

1. Reads keyboard events and updates the keypad.
2. Runs 10 CPU cycles (the web version lets you change this with the Speed menu). Each cycle **fetches** a 2-byte opcode from memory at the program counter, **decodes** it into its parts (X, Y, N, NN, NNN), and **executes** it.
3. Ticks the delay and sound timers.
4. Draws the 64×32 display to the window and turns the beep on or off.

```
chip8-emulator/
├── src/
│   ├── chip8.h / chip8.cpp   # emulator core: CPU, memory, display, timers, keypad
│   └── main.cpp              # SDL2 window, input, rendering and sound (desktop + web)
├── tests/
│   └── chip8_tests.cpp       # GoogleTest unit tests
├── web/
│   ├── shell.html            # web page: toolbar, keypad, debugger (talks to C++ with Module.ccall)
│   └── games/                # six CC0 games from the CHIP-8 Archive, built into the web version
├── .github/workflows/
│   ├── ci.yml                # build + test on Linux and Windows
│   ├── release.yml           # Windows zip on every version tag
│   └── pages.yml             # deploy the web version to GitHub Pages
└── CMakeLists.txt
```

## Download and play (Windows)

1. Download the latest `chip8-emulator-...-windows.zip` from the [Releases page](https://github.com/Pornpipat-Ketkaew/chip8-emulator/releases).
2. Unzip it anywhere.
3. Drag a `.ch8` game file (for example `roms/br8kout.ch8`) onto `chip8.exe`.

If Windows shows "Windows protected your PC", click **More info → Run anyway**. This appears because the program is not code-signed.

## Building

You need a C++17 compiler, CMake 3.24+, Ninja and SDL2. GoogleTest is downloaded automatically by CMake.

**Windows (MSYS2 UCRT64 terminal):**

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja mingw-w64-ucrt-x86_64-SDL2
```

**Ubuntu / Debian:**

```bash
sudo apt-get install build-essential cmake ninja-build libsdl2-dev
```

**Then build and run the tests:**

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build
```

## Usage

```bash
./build/chip8 path/to/program.ch8            # COSMAC VIP quirks (default)
./build/chip8 path/to/program.ch8 schip      # SUPER-CHIP quirks
./build/chip8 path/to/program.ch8 xochip     # XO-CHIP / Octo quirks
```

`chip8_headless` runs a program with no window and prints the screen as text, which is handy for test ROMs:

```bash
./build/chip8_headless 5-quirks.ch8 --preset chip8 --poke 0x1FF=1 --frames 600 --ipf 30
```

## Test ROM results

Results with [Timendus' chip8-test-suite v4.3](https://github.com/Timendus/chip8-test-suite/releases/tag/v4.3). CI downloads the ROMs (they are GPL-licensed, so they are not stored here) and checks that each final screen matches the one recorded below, so a change that breaks one fails the build.

| Test ROM | CHIP-8 | SUPER-CHIP | XO-CHIP |
| --- | --- | --- | --- |
| 1 · CHIP-8 logo | ✅ | | |
| 2 · IBM logo | ✅ | | |
| 3 · Corax+ opcodes | ✅ | | |
| 4 · Flags | ✅ | | |
| 5 · Quirks (vF reset, memory, display wait, clipping, shifting, jumping) | ✅ all 6 | ✅ all 6 | ✅ all 6 |

| Quirk | CHIP-8 (VIP) | SUPER-CHIP | XO-CHIP |
| --- | --- | --- | --- |
| vF reset (AND/OR/XOR set VF = 0) | on | off | off |
| Memory (FX55/FX65 move I) | on | off | on |
| Display wait (one draw per frame) | on | off | off |
| Clipping (no wrap at the edge) | on | on | off |
| Shifting (8XY6/8XYE use VX) | off | on | off |
| Jumping (BXNN uses VX) | off | on | off |

SUPER-CHIP's high-resolution mode (128×64, `00FE`/`00FF`) is not emulated yet, so only its quirks apply.

The web version comes with six games from the CHIP-8 Archive (see `web/games/CREDITS.md`). Free test programs and public-domain games can be found in the [CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite) and the [CHIP-8 Archive](https://github.com/JohnEarnest/chip8Archive).

## Controls

The CHIP-8 keypad is mapped to the left side of the keyboard:

```
CHIP-8 keypad      Keyboard
1 2 3 C            1 2 3 4
4 5 6 D            Q W E R
7 8 9 E            A S D F
A 0 B F            Z X C V
```

Press **Esc** to quit.

## Design notes

- **Core and front end are separate.** `Chip8` knows nothing about windows, sound or the browser. Input comes in through `loadProgram`, `setKey` and `cycle`, and output goes out through `display()` and `isSoundOn()`. That is why the tests can run the CPU directly, and why the same core powers the desktop app, the web page and the debugger.
- **Quirks as data.** Where CHIP-8 variants disagree (shift instructions, `FX55`/`FX65` and the index register, `BNNN`, clipping, VF after logic, waiting for the display), the behaviour comes from a small `Quirks` struct with presets that match Octo and the test suite. The desktop app defaults to the 1977 COSMAC VIP; each built-in web game uses the settings its author chose in the CHIP-8 Archive.
- **Fail safely.** A broken or hostile ROM can't read or write outside the 4 KB of memory, overflow the 16-level stack, or crash the app: these cases are caught and reported instead.
- **One frame function.** `runFrame()` does input, CPU cycles, timers and drawing once. The desktop build calls it in a loop; the web build hands it to the browser with `emscripten_set_main_loop`.

## Roadmap

- [x] Quirk settings so SUPER-CHIP and XO-CHIP programs run correctly
- [ ] SUPER-CHIP high resolution (128×64) and scrolling
- [ ] Breakpoints and memory view in the debugger
- [ ] Save and load state

Ideas and bug reports are welcome in the [issues](https://github.com/Pornpipat-Ketkaew/chip8-emulator/issues).

## Contributing

Pull requests are welcome. Please read [CONTRIBUTING.md](CONTRIBUTING.md) first, and see [CHANGELOG.md](CHANGELOG.md) for what changed in each version. Security problems: see [SECURITY.md](SECURITY.md).

## References

- [Guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/) by Tobias V. Langhoff
- [CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite) by Timendus

## License

[MIT](LICENSE) © 2026 Pornpipat Ketkaew. The bundled games are CC0, see [`web/games/CREDITS.md`](web/games/CREDITS.md).
