#include "CHGamePlatform.h"

namespace CHGamePlatform {

    // -------------------------------------------------------------------------
    //  Buttons

    Buttons Core::buttons;
    uint32_t &Core::frameCount = chgame.frameCount;

    void Buttons::pollButtons() {

        const uint8_t now = chgame.buttons();
        static const uint8_t masks[NUM_BTN] = {
            LEFT_BUTTON, UP_BUTTON, RIGHT_BUTTON, DOWN_BUTTON, A_BUTTON, B_BUTTON, START_BUTTON | SELECT_BUTTON
        };

        for (uint8_t i = 0; i < NUM_BTN; i++) {

            if (now & masks[i]) {
                if (states[i] == 0xFFFF) states[i] = 0;
                if (states[i] < 0xFFFE) states[i]++;
            }
            else {
                states[i] = (states[i] != 0 && states[i] != 0xFFFF) ? 0xFFFF : 0;
            }

        }

    }


    // -------------------------------------------------------------------------
    //  Display

    static uint8_t toText(char *buffer, uint16_t value) {

        char tmp[6];
        uint8_t n = 0;

        do {
            tmp[n++] = '0' + (value % 10);
            value /= 10;
        } while (value > 0);

        for (uint8_t i = 0; i < n; i++) buffer[i] = tmp[n - 1 - i];
        buffer[n] = 0;
        return n;

    }

    void Display::printNumber(int16_t x, int16_t y, uint16_t value, uint8_t c) {

        char buffer[6];
        toText(buffer, value);
        text35(x, y, buffer, c);

    }

    void Display::printNumberRight(int16_t x, int16_t y, uint16_t value, uint8_t c) {

        char buffer[6];
        uint8_t n = toText(buffer, value);
        text35(x - n * 4 + 2, y, buffer, c);

    }

}


// -----------------------------------------------------------------------------
//  Random numbers

static uint32_t rndState = 0x9E3779B9;

void rndSeed(uint32_t seed) {

    rndState = seed != 0 ? seed : 0x9E3779B9;

}

int32_t rnd(int32_t lo, int32_t hi) {

    if (lo >= hi) return lo;

    uint32_t x = rndState;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rndState = x;

    return lo + (int32_t)(x % (uint32_t)(hi - lo));

}
