#pragma once

// -----------------------------------------------------------------------------
//  The parts of the Pokitto library Regicide used, rebuilt on CHGame's.
//
//  The Pokitto drew on 220 x 176; CHGame's screen is 128 x 128. A card game
//  shrunk by one scale would leave its cards and lettering too small to
//  read, so the screens are laid out again for 128 x 128 (the places are in
//  Layout, src/utils/Enums.h) and everything here draws in the screen's own
//  pixels. The words the Pokitto drew as pictures are written in CHGame's
//  3 x 5 font.
// -----------------------------------------------------------------------------

#include <Arduino.h>
#include <CHGame.h>

#define BTN_LEFT    0
#define BTN_UP      1
#define BTN_RIGHT   2
#define BTN_DOWN    3
#define BTN_A       4
#define BTN_B       5
#define BTN_C       6
#define NUM_BTN     7

namespace CHGamePlatform {

    // The Pokitto's buttons: a count of the frames each has been held
    // (0 = up, 1 = went down this poll, 0xFFFF = came up this poll).
    class Buttons {

        public:

            void pollButtons();

            bool pressed(uint8_t b) const                   { return states[b] == 1; }
            bool released(uint8_t b) const                  { return states[b] == 0xFFFF; }

        private:

            uint16_t states[NUM_BTN] = {};

    };

    struct Core {

        static Buttons buttons;
        static uint32_t &frameCount;

    };

    class Display {

        public:

            static void clear(uint8_t c = 0)                { gfx_clear(c); }

            // A sprite (src/images/Sprites.h) at a place on the screen; mirrored.
            static void drawBitmap(int16_t x, int16_t y, const uint8_t *image) { sprite4(image, x, y); }
            static void drawBitmapFlipH(int16_t x, int16_t y, const uint8_t *image) { sprite4(image, x, y, nullptr, 256, SPR_FLIP_H); }

            static void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t c) { gfx_fillRect(x, y, w, h, c); }
            static void drawFastVLine(int16_t x, int16_t y, int16_t h, uint8_t c) { gfx_vline(x, y, h, c); }

            // Text in the 3 x 5 font (capitals, lower case, figures).
            static int16_t print(int16_t x, int16_t y, const char *s, uint8_t c) { return text35(x, y, s, c); }
            static int16_t width(const char *s)             { return text35Width(s); }
            static void printCentred(int16_t cx, int16_t y, const char *s, uint8_t c) { text35(cx - (text35Width(s) + 1) / 2, y, s, c); }

            // A number in the 3 x 5 font; right-aligned: its last figure ends at x.
            static void printNumber(int16_t x, int16_t y, uint16_t value, uint8_t c);
            static void printNumberRight(int16_t x, int16_t y, uint16_t value, uint8_t c);

    };

}

// The game's random numbers, as the Pokitto's random() gave them (an
// xorshift here: newlib's rand() costs flash).
void rndSeed(uint32_t seed);
int32_t rnd(int32_t lo, int32_t hi);        // lo .. hi - 1

using PC = CHGamePlatform::Core;
using PD = CHGamePlatform::Display;
using PB = CHGamePlatform::Buttons;
