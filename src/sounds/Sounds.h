#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer.
//
//  The original streamed its two themes from the SD card
//  (original/music/Regic_01.raw, the title; Regic_02.raw, the win) and played
//  two sampled effects (original/src/music/Tone_00.raw, Tone_01.raw). CHGame
//  plays one note at a time, so the themes are melodies written for it, and
//  each effect is a step table shaped like the sample it replaces.
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    // Tone_00, a card dealt or discarded: a quick flick.
    AUDIO_STEPS(DEAL) = { AUDIO_STEP(2600, 1500, 24), AUDIO_REST(10), AUDIO_STEP(1900, 1100, 18) };

    // Tone_01, the attack on the enemy: a blow and a falling groan.
    AUDIO_STEPS(ENEMY_DEATH) = { AUDIO_STEP(1400, 500, 40), AUDIO_STEP(700, 260, 60), AUDIO_STEP(520, 180, 120) };

    // In the order of SoundEffect (src/utils/Enums.h).
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(DEAL, 1),
        AUDIO_EFFECT(ENEMY_DEATH, 3),
    };

    // The title theme: (MIDI note, length) pairs, 0 = a rest. D minor, a
    // slow court dance.
    static const uint8_t THEME_NOTES[] = {
        86,3, 89,1, 88,2, 86,2, 85,2, 86,2, 88,4,
        89,3, 91,1, 93,2, 91,2, 89,2, 88,2, 86,4,
        93,3, 94,1, 93,2, 91,2, 89,2, 91,2, 93,4,
        91,2, 89,2, 88,2, 85,2, 86,6, 0,4,
    };

    static const audio::Melody THEME = { THEME_NOTES, sizeof(THEME_NOTES) / 2, 130, 18 };

    // The win: a fanfare in D major (it repeats, as the original's did).
    static const uint8_t WINNER_NOTES[] = {
        86,1, 86,1, 86,1, 93,4, 0,1, 90,1, 93,1, 98,6, 0,2,
        97,2, 95,2, 93,2, 95,2, 97,2, 98,6, 0,6,
    };

    static const audio::Melody WINNER = { WINNER_NOTES, sizeof(WINNER_NOTES) / 2, 120, 14 };

}
