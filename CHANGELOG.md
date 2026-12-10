# Changelog

All notable changes to this project are documented here.
The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the project uses [Semantic Versioning](https://semver.org/).

## [Unreleased]

### Added
- CodeQL security scanning on every push and weekly; results are in the Security tab.

## [1.2.0] - 2026-12-08

### Added
- Debugger on the web page: pause, step one instruction at a time, and inspect the registers, stack and a live disassembly around the program counter.
- `Chip8::disassemble`, which turns an opcode such as `D015` into `DRW V0, V1, 5`, with 3 new unit tests (27 in total).
- Six CC0 games from the CHIP-8 Archive built into the web version, with a game picker.
- Speed control (instructions per frame) and an on-screen keypad for phones.

### Changed
- Redesigned the web page as a tool layout: toolbar, screen, keypad and debugger panel.
- The README now states the exact instruction count: 34 of 35, with `0NNN` intentionally not implemented.

## [1.1.0] - 2026-11-12

### Added
- WebAssembly build with Emscripten, deployed to GitHub Pages so the emulator runs in the browser with no download.

### Changed
- The main loop is now a `runFrame()` function, so the desktop loop and `emscripten_set_main_loop` share the same code.

## [1.0.0] - 2026-11-12

### Added
- CHIP-8 interpreter core: memory, registers, stack, timers and 34 of the 35 instructions, following the original COSMAC VIP behaviour.
- SDL2 front end: 64×32 display, 16-key keypad mapped to the keyboard, and a 440 Hz beep.
- Drag and drop a `.ch8` file onto the window or the `.exe` to load it, with clear pop-up messages for errors.
- GoogleTest unit tests and GitHub Actions CI on Linux and Windows.
- Windows release package with the required DLLs and a free game, built automatically for every version tag.

[Unreleased]: https://github.com/Pornpipat-Ketkaew/chip8-emulator/compare/v1.2.0...HEAD
[1.2.0]: https://github.com/Pornpipat-Ketkaew/chip8-emulator/compare/v1.1.0...v1.2.0
[1.1.0]: https://github.com/Pornpipat-Ketkaew/chip8-emulator/compare/v1.0.0...v1.1.0
[1.0.0]: https://github.com/Pornpipat-Ketkaew/chip8-emulator/releases/tag/v1.0.0
