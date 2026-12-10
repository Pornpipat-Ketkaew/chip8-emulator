// One test per quirk: the same program behaves differently on each platform.
#include <gtest/gtest.h>

#include <cstdint>
#include <initializer_list>
#include <vector>

#include "chip8.h"

namespace {

Chip8 makeChip8(std::initializer_list<std::uint16_t> opcodes, const Quirks& quirks) {
    std::vector<std::uint8_t> bytes;
    for (std::uint16_t op : opcodes) {
        bytes.push_back(static_cast<std::uint8_t>(op >> 8));
        bytes.push_back(static_cast<std::uint8_t>(op & 0xFF));
    }
    Chip8 chip8;
    chip8.setQuirks(quirks);
    EXPECT_TRUE(chip8.loadProgram(bytes));
    return chip8;
}

void run(Chip8& chip8, int cycles) {
    for (int i = 0; i < cycles; ++i) chip8.cycle();
}

Quirks with(bool Quirks::*field, bool value) {
    Quirks q;
    q.*field = value;
    return q;
}

}  // namespace

TEST(Quirks, PresetsMatchTheTestSuite) {
    EXPECT_EQ(Quirks::chip8(), (Quirks{true, true, true, true, false, false}));
    EXPECT_EQ(Quirks::schip(), (Quirks{false, false, false, true, true, true}));
    EXPECT_EQ(Quirks::xochip(), (Quirks{false, true, false, false, false, false}));
}

TEST(Quirks, VfResetOnlyWhenEnabled) {
    // VF = 5, V0 = 1, V1 = 2, then V0 |= V1
    for (bool on : {true, false}) {
        Chip8 chip8 = makeChip8({0x6F05, 0x6001, 0x6102, 0x8011}, with(&Quirks::vfReset, on));
        run(chip8, 4);
        EXPECT_EQ(chip8.v(0), 3);
        EXPECT_EQ(chip8.v(0xF), on ? 0 : 5);
    }
}

TEST(Quirks, MemoryIncrementMovesI) {
    // I = 0x300, save V0..V2
    for (bool on : {true, false}) {
        Chip8 chip8 = makeChip8({0xA300, 0xF255}, with(&Quirks::memoryIncrement, on));
        run(chip8, 2);
        EXPECT_EQ(chip8.indexRegister(), on ? 0x303 : 0x300);
    }
}

TEST(Quirks, ShiftingUsesVxOrVy) {
    // V0 = 0x04, V1 = 0x10, V0 = V1 >> 1 (or V0 >> 1 with the quirk)
    for (bool on : {true, false}) {
        Chip8 chip8 = makeChip8({0x6004, 0x6110, 0x8016}, with(&Quirks::shifting, on));
        run(chip8, 3);
        EXPECT_EQ(chip8.v(0), on ? 0x02 : 0x08);
    }
}

TEST(Quirks, JumpingUsesVxOrV0) {
    // V0 = 0x10, V2 = 0x20, then B220
    for (bool on : {true, false}) {
        Chip8 chip8 = makeChip8({0x6010, 0x6220, 0xB220}, with(&Quirks::jumping, on));
        run(chip8, 3);
        EXPECT_EQ(chip8.pc(), on ? 0x240 : 0x230);
    }
}

TEST(Quirks, ClippingCutsOrWrapsSprites) {
    // Draw the "0" glyph (4 px wide) at x = 62: two columns fit, two are past the edge.
    for (bool on : {true, false}) {
        Chip8 chip8 = makeChip8({0x603E, 0x6100, 0xA050, 0xD015}, with(&Quirks::clipping, on));
        run(chip8, 4);
        const auto& screen = chip8.display();
        EXPECT_EQ(screen[62], 1);
        EXPECT_EQ(screen[0], on ? 0 : 1);  // wrapped to the left edge only without clipping
    }
}

TEST(Quirks, DisplayWaitAllowsOneDrawPerFrame) {
    // Two draws in a row. With the quirk, the second waits for the next frame.
    Chip8 chip8 = makeChip8({0xA050, 0xD005, 0xD005}, with(&Quirks::displayWait, true));
    run(chip8, 5);
    EXPECT_EQ(chip8.pc(), 0x204);  // still waiting on the second DXYN
    chip8.tickTimers();            // a new 60 Hz frame
    run(chip8, 1);
    EXPECT_EQ(chip8.pc(), 0x206);
}
