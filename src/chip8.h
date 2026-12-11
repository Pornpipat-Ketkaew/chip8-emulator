#pragma once

#include <array>
#include <cstdint>
#include <random>
#include <string>
#include <vector>

// "Quirks": small behaviours that differ between CHIP-8 machines. The original
// COSMAC VIP (1977), SUPER-CHIP on HP calculators (1991) and modern XO-CHIP
// each do these differently, and games expect the machine they were written for.
// Names follow Timendus' chip8-test-suite (its quirks ROM checks each one).
struct Quirks {
    bool vfReset = true;          // 8XY1/2/3 (OR, AND, XOR) set VF to 0
    bool memoryIncrement = true;  // FX55/FX65 leave I pointing after the last register
    bool displayWait = false;     // DXYN waits for the next 60 Hz frame (at most 1 draw per frame)
    bool clipping = true;         // sprites are cut off at the screen edge (else they wrap)
    bool shifting = false;        // 8XY6/8XYE shift VX itself and ignore VY
    bool jumping = false;         // BNNN jumps to XNN + VX instead of NNN + V0

    // Presets for the three common platforms (same as Octo and Timendus' test suite).
    static Quirks chip8();   // COSMAC VIP
    static Quirks schip();   // SUPER-CHIP, "modern" (as on HP48 SCHIP 1.1)
    static Quirks xochip();  // XO-CHIP / Octo

    bool operator==(const Quirks& other) const;
};

class Chip8 {
public:
    static constexpr int kMemorySize = 4096;
    static constexpr int kScreenWidth = 64;
    static constexpr int kScreenHeight = 32;
    static constexpr std::uint16_t kProgramStart = 0x200;
    static constexpr std::uint16_t kFontStart = 0x050;

    Chip8();

    // Copies a .ch8 program file into memory at 0x200.
    // Returns false (and prints why) if the file can't be loaded.
    bool loadRom(const std::string& path);
    // Copies program bytes into memory at 0x200. Returns false if empty or too big.
    bool loadProgram(const std::vector<std::uint8_t>& program);
    // Runs ONE instruction: fetch, decode, execute.
    void cycle();

    // Counts both timers down by 1. Must be called 60 times per second.
    void tickTimers();

    // Which quirks to emulate. Can be changed at any time, even while a game runs.
    void setQuirks(const Quirks& quirks) { quirks_ = quirks; }
    const Quirks& quirks() const { return quirks_; }

    // Writes one byte of memory (used to pick a platform in test ROMs, and by tests).
    void writeMemory(std::uint16_t address, std::uint8_t value) { memory_[address & 0xFFF] = value; }

    // Tells the emulator that keypad key 0x0..0xF was pressed or released.
    void setKey(int key, bool pressed);

    bool isSoundOn() const { return soundTimer_ > 0; }

    std::uint8_t readMemory(std::uint16_t address) const { return memory_[address]; }
    std::uint16_t pc() const { return pc_; }
    std::uint8_t v(int index) const { return v_[index & 0xF]; }
    std::uint16_t indexRegister() const { return i_; }
    std::uint8_t delayTimer() const { return delayTimer_; }
    std::uint8_t soundTimer() const { return soundTimer_; }
    const std::array<std::uint8_t, kScreenWidth * kScreenHeight>& display() const { return display_; }
    std::uint8_t stackPointer() const { return sp_; }
    std::uint16_t stackEntry(int index) const { return stack_[index & 0xF]; }

    // The 2-byte instruction stored at an address (used by the debugger).
    std::uint16_t opcodeAt(std::uint16_t address) const {
        return static_cast<std::uint16_t>((memory_[address & 0xFFF] << 8) | memory_[(address + 1) & 0xFFF]);
    }

    // Turns an opcode into readable assembly, e.g. 0x6A05 -> "LD VA, 0x05".
    // Uses the common mnemonics from Cowgod's CHIP-8 reference.
    static std::string disassemble(std::uint16_t opcode);

private:
    void executeArithmetic(std::uint8_t x, std::uint8_t y, std::uint8_t n);   // 8XYN
    void executeMisc(std::uint16_t opcode, std::uint8_t x, std::uint8_t nn);  // FXNN
    void drawSprite(std::uint8_t vx, std::uint8_t vy, std::uint8_t height);
    void unknownOpcode(std::uint16_t opcode) const;

    std::array<std::uint8_t, kMemorySize> memory_{};   // 4 KB of RAM
    std::array<std::uint8_t, 16> v_{};                 // registers V0..VF
    std::uint16_t i_ = 0;                              // index register
    std::uint16_t pc_ = kProgramStart;                 // program counter
    std::array<std::uint16_t, 16> stack_{};            // return addresses
    std::uint8_t sp_ = 0;                              // stack pointer
    std::uint8_t delayTimer_ = 0;
    std::uint8_t soundTimer_ = 0;
    std::array<std::uint8_t, kScreenWidth * kScreenHeight> display_{};  // 1 = pixel on
    std::array<bool, 16> keys_{};                      // keypad 0..F
    int waitingKey_ = -1;                              // used by FX0A (wait for key)
    Quirks quirks_{};
    bool drewThisFrame_ = false;                       // for the displayWait quirk
    std::mt19937 rng_{std::random_device{}()};         // random numbers for CXNN
};