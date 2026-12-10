// Golden-screen tests with Timendus' chip8-test-suite (https://github.com/Timendus/chip8-test-suite).
// The ROMs are GPL-licensed, so they are not stored in this repository: CI downloads
// them and sets CHIP8_TEST_ROMS to their folder. Without it, these tests are skipped.
//
// Each expected hash is the screen after the ROM finished, checked by eye first:
// every line of the result screen shows a tick (see docs/test-roms.md).
#include <gtest/gtest.h>

#include <cstdint>
#include <cstdlib>
#include <ostream>
#include <string>

#include "chip8.h"

namespace {

std::uint32_t screenHash(const Chip8& chip8) {
    std::uint32_t hash = 2166136261u;  // FNV-1a, same as tools/headless.cpp
    for (std::uint8_t pixel : chip8.display()) hash = (hash ^ pixel) * 16777619u;
    return hash;
}

struct RomCase {
    const char* name;
    const char* file;
    Quirks quirks;
    int platform;  // value for address 0x1FF (quirks ROM menu), 0 = none
    std::uint32_t expected;
};

void PrintTo(const RomCase& c, std::ostream* os) { *os << c.file; }

class TestSuiteRom : public ::testing::TestWithParam<RomCase> {};

}  // namespace

TEST_P(TestSuiteRom, ShowsAllTicks) {
    const char* folder = std::getenv("CHIP8_TEST_ROMS");
    if (folder == nullptr) GTEST_SKIP() << "Set CHIP8_TEST_ROMS to run the test-suite ROMs";

    const RomCase& c = GetParam();
    Chip8 chip8;
    chip8.setQuirks(c.quirks);
    ASSERT_TRUE(chip8.loadRom(std::string(folder) + "/" + c.file));
    if (c.platform != 0) chip8.writeMemory(0x1FF, static_cast<std::uint8_t>(c.platform));

    for (int frame = 0; frame < 600; ++frame) {
        for (int i = 0; i < 30; ++i) chip8.cycle();
        chip8.tickTimers();
    }
    EXPECT_EQ(screenHash(chip8), c.expected);
}

INSTANTIATE_TEST_SUITE_P(
    Timendus, TestSuiteRom,
    ::testing::Values(RomCase{"ChipLogo", "1-chip8-logo.ch8", Quirks::chip8(), 0, 0x2c968a81},
                      RomCase{"IbmLogo", "2-ibm-logo.ch8", Quirks::chip8(), 0, 0xf488fec5},
                      RomCase{"CoraxOpcodes", "3-corax+.ch8", Quirks::chip8(), 0, 0x1a4fae7e},
                      RomCase{"Flags", "4-flags.ch8", Quirks::chip8(), 0, 0xcb36bb7a},
                      RomCase{"QuirksChip8", "5-quirks.ch8", Quirks::chip8(), 1, 0x42b162e9},
                      RomCase{"QuirksSuperChip", "5-quirks.ch8", Quirks::schip(), 2, 0xbe0fd30f},
                      RomCase{"QuirksXoChip", "5-quirks.ch8", Quirks::xochip(), 3, 0xb42634cf}),
    [](const ::testing::TestParamInfo<RomCase>& info) { return std::string(info.param.name); });
