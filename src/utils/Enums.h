#pragma once

#include <stdint.h>

#define SOUNDS
#define COOKIE_INITIALISED 42

namespace Cards {

    constexpr uint8_t Ace = 0;
    constexpr uint8_t Jack = 10;
    constexpr uint8_t Queen = 11;
    constexpr uint8_t King = 12;
    constexpr uint8_t NoCard = 98;

}

namespace Constants {

    constexpr uint8_t MaxNumberOfCards[] = { 0, 8, 7, 6, 5 };
    constexpr uint8_t CardCursor_Attack = 100;
    constexpr uint8_t CardCursor_Yield = 101;
    constexpr uint8_t CardCursor_Replenish = 102;
    constexpr uint8_t DealDelay = 8;
    constexpr uint8_t CardWidth = 40;
    constexpr uint8_t CardWidth_Half = 20;
    constexpr uint8_t NoSelection = 255;

    constexpr uint8_t AttackMax = 4;
    constexpr uint8_t AttackLength = 2 * 4;
    constexpr uint8_t AttackInterval = 10;

    constexpr uint8_t GameOver_Delay = 176 + 72;

    constexpr uint8_t Instructions_Pages = 17;     // src/utils/Instructions.h

}

enum class GameState : uint8_t {
    Splash_Init,
    Splash,
    Title_Init,
    Title,
    Instructions_Init,
    Instructions,
    NoOfPlayers_Init,
    NoOfPlayers,
    Game_Init,
    Game_NewHand,
    Game_Step0_AddCards,
    Game_Step1_Play,
    Game_Step2_Activate,
    Game_Step3_DealDamage_Init,
    Game_Step3_DealDamage_DeadEnemy,
    Game_Step4_SufferDamage,
    Game_Step5_EnemyDead,
    Game_SwapPlayers_Init,
    Game_SwapPlayers,
    Game_Over,
    Winner_Init,
    Winner,
};

enum class SoundEffect : uint8_t {
    Deal,
    EnemyDeath,
};

enum class CardSuit : uint8_t {
    Spades,
    Clubs,
    Diamonds,
    Hearts,
};

enum class DeckTypes : uint8_t {
    Castle,
    Tavern,
    Discard
};

enum class ButtonState : uint8_t {
    Enabled,
    Disabled,
    Highlighted
};

enum class Caption : uint8_t {
    AttackingTheEnemy,
    AttackOrYield,
    DiscardPoints,
    EnemyAttacked,
    EnemyDefeated,
    CardAddedToDiscard,
    CardAddedToYourHand,
    CardAddedToTavern,
    CardsAddedToTavern,
    YouDied,
    YouSurvived,
    YouSurvivedThisRound,
    None
};

// The places of things on the 128 x 128 screen, in its own pixels. The
// Pokitto's (220 x 176) are in original/src.

namespace Layout {

    // The play screen: a left column (the Castle, the discard pile, the
    // enemy, the captions and the hand) and the right panel (the Tavern,
    // the player, the legend and the buttons).
    constexpr int16_t Panel_X = 88;                 // the right panel, to the edge

    constexpr int16_t Card_W = 24;
    constexpr int16_t Card_H = 40;
    constexpr int16_t Stack_Step = 2;               // the cards under a pile's top card show by this much

    constexpr int16_t Label_Y = 1;                  // "Castle", "Discard", "Tavern"
    constexpr int16_t Decks_Y = 8;
    constexpr int16_t Castle_X = 2;
    constexpr int16_t Discard_X = 46;
    constexpr int16_t Tavern_X = 92;
    constexpr int16_t Count_Y = 50;                 // the number of cards in each pile, a pixel under it

    constexpr int16_t Stats_Y = 60;                 // the enemy's attack and health, on a line;
    constexpr int16_t Player_Stats_X = Panel_X + 2; // the player's, on two ..
    constexpr int16_t Player_Stats_Y = 58;          // .. above the legend
    constexpr int16_t Player_Number_X = Panel_X + 2;    // two players: "P1" by the Tavern's count

    constexpr int16_t Caption_Y = 67;               // a box of two lines
    constexpr int16_t Caption_W = Panel_X;
    constexpr int16_t Caption_H = 15;

    constexpr int16_t Hand_Y = 87;                  // the hand's cards, their tops ..
    constexpr int16_t Hand_Raise = 8;               // .. and how far a chosen card rises
    constexpr int16_t Hand_Width = Panel_X - 1;     // the cards fit in this width
    constexpr int16_t Hand_Spread = 8;              // this many or more: a pixel further apart, under the panel

    constexpr int16_t Legend_X = Panel_X + 1;       // the suits' powers (art/LegendPanel.png, 38 x 37)
    constexpr int16_t Legend_Y = 71;
    constexpr int16_t Legend_Row = 8;

    constexpr int16_t Button_X = Panel_X + 1;
    constexpr int16_t Button_Y1 = 109;              // the upper button and ..
    constexpr int16_t Button_Y2 = 119;              // .. the lower one

    // The attack's swooshes over the enemy (Pokitto x 30, y 15 or 60).
    constexpr int16_t Swoosh_X = Castle_X + 10;
    constexpr int16_t Swoosh_Y1 = Decks_Y + 2;
    constexpr int16_t Swoosh_Y2 = Decks_Y + 26;

    // The title screens: the Pokitto's 220 x 176 places across times 0.58,
    // down times 0.73 (the background is stretched to fill the taller screen).
    constexpr int16_t Crown_Y = 1;
    constexpr int16_t Title_Y = 60;
    constexpr int16_t Wreath_X = 14;
    constexpr int16_t Wreath_Y = 82;
    constexpr int16_t Banner_Y = 62;                // "Swap players", "You slayed the King!", the menu
    constexpr int16_t Sound_X = 98;
    constexpr int16_t Sound_Y = 117;

}

enum class EnemyKilledType : uint8_t {
    None,
    Tavern,
    Discard,
};

enum class Themes : uint8_t {
    Main,
    Winner
};

enum class SoundEffects : uint8_t {
    Both,
    Music,
    SFX,
    None
};

inline SoundEffects &operator++(SoundEffects &c ) {
    c = static_cast<SoundEffects>( (static_cast<uint8_t>(c) + 1) % 4 );
    return c;
}

inline SoundEffects operator++(SoundEffects &c, int ) {
    SoundEffects result = c;
    ++c;
    return result;
}

inline SoundEffects &operator--(SoundEffects &c ) {
    if (static_cast<uint8_t>(c) > 0) {
        c = static_cast<SoundEffects>( (static_cast<uint8_t>(c) - 1) % 4 );
    }
    else {
        c = static_cast<SoundEffects>( 3 );
    }
    return c;
}

inline SoundEffects operator--(SoundEffects &c, int ) {
    SoundEffects result = c;
    --c;
    return result;
}