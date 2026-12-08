# Contributing

Thanks for taking the time to help. Bug reports, test ROMs that show wrong behaviour, and small pull requests are all welcome.

## Reporting a bug

Open an issue with the **Bug report** template. The most useful reports include the ROM name (or file), whether you used the desktop or web version, and what you expected to see.

## Development setup

See [Building](README.md#building) in the README. In short:

```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
ctest --test-dir build --output-on-failure
```

## Making a change

1. Fork the repository and create a branch from `main`.
2. Keep the emulator core (`src/chip8.cpp`) free of SDL and platform code, so it stays testable.
3. Add or update a test in `tests/chip8_tests.cpp` for every behaviour change.
4. Make sure the build and all tests pass, then open a pull request and fill in the template.

## Style

- C++17, 4-space indentation, `camelCase` functions and `camelCase_` members as in the existing code.
- One logical change per commit, with a short imperative message such as `Fix carry flag in 8XY4`.
- Add a line under `[Unreleased]` in [CHANGELOG.md](CHANGELOG.md) for anything a user would notice.

By contributing, you agree that your contribution is licensed under the [MIT License](LICENSE) and that you follow the [Code of Conduct](CODE_OF_CONDUCT.md).
