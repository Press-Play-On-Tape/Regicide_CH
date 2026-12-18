#pragma once

// The art: every sprite is a PNG in art/, built into Sprites.h / Sprites.cpp
// by scripts/make_art.py. The sets the game picks from by number are here
// (Images.cpp), in the original's order.

#include "Sprites.h"

namespace Images {


    extern const uint8_t * const Suits_Coloured[];          // by CardSuit: Spades, Clubs, Diamonds, Hearts
    extern const uint8_t * const Suits_Coloured_Rot[];
    extern const uint8_t * const Suits_Disabled[];
    extern const uint8_t * const Jacks[];
    extern const uint8_t * const Queens[];
    extern const uint8_t * const Kings[];
    extern const uint8_t * const Buttons[];                 // by ButtonState: Enabled, Disabled, Highlighted
    extern const uint8_t * const Swooshes[];

    extern const uint8_t * const NumberOfPlayers_Digits[];

}
