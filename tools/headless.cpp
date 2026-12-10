// Runs a ROM with no window and prints the screen as text.
// Used to check test ROMs (for example Timendus' chip8-test-suite) by hand and in CI.
//
//   chip8_headless ROM [--preset chip8|schip|xochip] [--frames N] [--ipf N] [--poke ADDR=VALUE]
//
// --poke writes one byte before starting. The quirks test ROM reads address 0x1FF
// to pick a platform without its menu (1 = CHIP-8, 2 = SUPER-CHIP modern, 3 = XO-CHIP).
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>

#include "chip8.h"

namespace {

std::uint32_t screenHash(const Chip8& chip8) {
    std::uint32_t hash = 2166136261u;  // FNV-1a: a simple, stable fingerprint
    for (std::uint8_t pixel : chip8.display()) {
        hash = (hash ^ pixel) * 16777619u;
    }
    return hash;
}

}  // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "usage: chip8_headless ROM [--preset chip8|schip|xochip] [--frames N] [--ipf N] [--poke ADDR=VALUE]\n";
        return 2;
    }
    Chip8 chip8;
    if (!chip8.loadRom(argv[1])) return 1;

    int frames = 120;
    int ipf = 15;
    for (int i = 2; i + 1 < argc; i += 2) {
        const std::string flag = argv[i];
        const char* value = argv[i + 1];
        if (flag == "--preset") {
            if (std::strcmp(value, "schip") == 0) chip8.setQuirks(Quirks::schip());
            else if (std::strcmp(value, "xochip") == 0) chip8.setQuirks(Quirks::xochip());
            else chip8.setQuirks(Quirks::chip8());
        } else if (flag == "--frames") {
            frames = std::atoi(value);
        } else if (flag == "--ipf") {
            ipf = std::atoi(value);
        } else if (flag == "--poke") {
            const char* eq = std::strchr(value, '=');
            if (eq == nullptr) return 2;
            chip8.writeMemory(static_cast<std::uint16_t>(std::strtoul(value, nullptr, 0)),
                              static_cast<std::uint8_t>(std::strtoul(eq + 1, nullptr, 0)));
        }
    }

    for (int frame = 0; frame < frames; ++frame) {
        for (int i = 0; i < ipf; ++i) chip8.cycle();
        chip8.tickTimers();
    }

    for (int y = 0; y < Chip8::kScreenHeight; ++y) {
        for (int x = 0; x < Chip8::kScreenWidth; ++x) {
            std::cout << (chip8.display()[y * Chip8::kScreenWidth + x] ? '#' : '.');
        }
        std::cout << '\n';
    }
    std::printf("screen hash: %08x\n", screenHash(chip8));
    return 0;
}
