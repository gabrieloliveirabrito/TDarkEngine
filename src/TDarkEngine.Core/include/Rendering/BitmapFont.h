#pragma once

#include <cstdint>

namespace TDarkEngine::Rendering::Font {
    inline constexpr int kGlyphWidth = 5;
    inline constexpr int kGlyphHeight = 7;

    inline constexpr uint8_t kDigit0[7] = {0b01110, 0b10001, 0b10011, 0b10101, 0b11001, 0b10001, 0b01110};
    inline constexpr uint8_t kDigit1[7] = {0b00100, 0b01100, 0b00100, 0b00100, 0b00100, 0b00100, 0b01110};
    inline constexpr uint8_t kDigit2[7] = {0b01110, 0b10001, 0b00001, 0b00010, 0b00100, 0b01000, 0b11111};
    inline constexpr uint8_t kDigit3[7] = {0b11110, 0b00001, 0b00001, 0b01110, 0b00001, 0b00001, 0b11110};
    inline constexpr uint8_t kDigit4[7] = {0b00010, 0b00110, 0b01010, 0b10010, 0b11111, 0b00010, 0b00010};
    inline constexpr uint8_t kDigit5[7] = {0b11111, 0b10000, 0b11110, 0b00001, 0b00001, 0b10001, 0b01110};
    inline constexpr uint8_t kDigit6[7] = {0b00110, 0b01000, 0b10000, 0b11110, 0b10001, 0b10001, 0b01110};
    inline constexpr uint8_t kDigit7[7] = {0b11111, 0b00001, 0b00010, 0b00100, 0b01000, 0b01000, 0b01000};
    inline constexpr uint8_t kDigit8[7] = {0b01110, 0b10001, 0b10001, 0b01110, 0b10001, 0b10001, 0b01110};
    inline constexpr uint8_t kDigit9[7] = {0b01110, 0b10001, 0b10001, 0b01111, 0b00001, 0b00010, 0b01100};
    inline constexpr uint8_t kLetterF[7] = {0b11111, 0b10000, 0b10000, 0b11110, 0b10000, 0b10000, 0b10000};
    inline constexpr uint8_t kLetterP[7] = {0b11110, 0b10001, 0b10001, 0b11110, 0b10000, 0b10000, 0b10000};
    inline constexpr uint8_t kLetterS[7] = {0b01111, 0b10000, 0b10000, 0b01110, 0b00001, 0b00001, 0b11110};
    inline constexpr uint8_t kColon[7] = {0b00000, 0b00100, 0b00100, 0b00000, 0b00100, 0b00100, 0b00000};
    inline constexpr uint8_t kSpace[7] = {0, 0, 0, 0, 0, 0, 0};
    inline constexpr uint8_t kDot[7] = {0b00000, 0b00000, 0b00000, 0b00000, 0b00000, 0b00110, 0b00110};
    inline constexpr uint8_t kMinus[7] = {0b00000, 0b00000, 0b00000, 0b01110, 0b00000, 0b00000, 0b00000};

    inline const uint8_t* GetGlyph(char c) {
        switch (c) {
            case '0': return kDigit0;
            case '1': return kDigit1;
            case '2': return kDigit2;
            case '3': return kDigit3;
            case '4': return kDigit4;
            case '5': return kDigit5;
            case '6': return kDigit6;
            case '7': return kDigit7;
            case '8': return kDigit8;
            case '9': return kDigit9;
            case 'F': return kLetterF;
            case 'P': return kLetterP;
            case 'S': return kLetterS;
            case ':': return kColon;
            case '.': return kDot;
            case '-': return kMinus;
            case ' ': return kSpace;
            default: return nullptr;
        }
    }

    inline bool IsPixelOn(const uint8_t* glyph, int row, int col) {
        return glyph && (glyph[row] & (1u << (4 - col))) != 0;
    }
}
