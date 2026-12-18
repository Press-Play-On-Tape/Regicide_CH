#pragma once

// -----------------------------------------------------------------------------
//  The "How to play" pages.
//
//  The Pokitto showed 16 pictures of text from its SD card
//  (original/instructions/Instruction_*.png). Here the words are kept as text
//  and written in the 3 x 5 font, wrapped to the screen's width as they are
//  drawn (Game::renderInstructions()), so edit them freely:
//
//    - a line starting with # is a heading (drawn in yellow);
//    - \n ends a line; an empty line is a small gap;
//    - a page holds 14 lines of up to 31 characters. The host test
//      (scripts/host_test/run.sh) reports any page that runs over.
//
//  The 3 x 5 font has no suit symbols, so the suits are named.
//  Constants::Instructions_Pages (src/utils/Enums.h) is the number of pages.
// -----------------------------------------------------------------------------

namespace Instructions {

    static const char * const Pages[] = {

        // 1
        "A sinister corruption has spread throughout the four great kingdoms, "
        "blackening the hearts of once loved Kings and Queens and those that protect them.\n"
        "\n"
        "As brave adventurers you must work together to overthrow the corrupt monarchs, "
        "purge them of their darkness and add them to your ranks so that life can be "
        "brought to the land once more.",

        // 2
        "Regicide is a co-operative game where players work together to defeat 12 "
        "powerful enemies.\n"
        "\n"
        "Players take turns to play cards to the table to attack the enemy and, once "
        "enough damage is dealt, the enemy is defeated.\n"
        "\n"
        "But beware! Each turn the enemy strikes back. Players must discard cards to "
        "satisfy the damage and if they can't, everyone loses!",

        // 3
        "#The Castle\n"
        "The Castle deck holds the 12 enemies you must defeat: the shuffled Kings, "
        "then the Queens and finally the Jacks on top.\n"
        "\n"
        "The top card is turned over to reveal your current enemy. Below the deck are "
        "its attack and health.",

        // 4
        "#The Tavern\n"
        "The Tavern deck holds the rest of the cards. When it's your turn you can "
        "replenish your hand from this deck.\n"
        "\n"
        "As play goes on and the deck dwindles, you can replenish it from the cards "
        "discarded by the players.\n"
        "\n"
        "Replenishing your hand and the deck is described later.",

        // 5
        "On their turn a player plays cards from their hand in an attempt to kill the "
        "current enemy.\n"
        "\n"
        "The values on the cards decide the damage, while the suit gives a special power.\n"
        "\n"
        "Each turn has four steps:\n"
        "1) Play a card\n"
        "2) Activate power\n"
        "3) Deal damage\n"
        "4) Suffer damage",

        // 6
        "#Step 1: Play a card\n"
        "Play a card from your hand to attack the enemy. The number on the card is the "
        "attack value: play a 7 and the attack value is 7.\n"
        "\n"
        "As you will see in Step 2, Activate power, playing cards of the Swords suit "
        "can double the attack value.",

        // 7
        "#Step 2: Activate power\n"
        "Playing a card to damage the enemy also grants the power of the card's suit.\n"
        "\n"
        "The powers of the red suits (Hearts and Diamonds) happen straight away, while "
        "the powers of the black suits (Swords and Shields) take effect in later steps.",

        // 8
        "#Hearts: heal from the discard\n"
        "The discard pile is shuffled and a number of cards, equal to your attack "
        "value, are moved to the Tavern deck.\n"
        "\n"
        "#Diamonds: draw cards\n"
        "The players draw cards in turn until the attack value is reached or their "
        "hands are full: 8 cards for one player, 7 for two.",

        // 9
        "#Swords: double damage\n"
        "In Step 3, the damage dealt by swords counts double: the 8 of Swords deals 16 "
        "points of damage to the enemy.\n"
        "\n"
        "#Shields: shield against attack\n"
        "In Step 4 shields lower the enemy's attack by the value played. Shields add "
        "up until the enemy is defeated.",

        // 10
        "#Step 3: Deal damage\n"
        "Deal damage to the enemy equal to your attack value.\n"
        "\n"
        "If you defeat the enemy with damage exactly equal to its health, the enemy's "
        "card is placed in the Tavern deck.\n"
        "\n"
        "Otherwise the enemy is placed on the discard pile.",

        // 11
        "#Step 4: Suffer damage\n"
        "The enemy attacks back. You must discard cards from your hand with a total "
        "value at least equal to the enemy's attack.\n"
        "\n"
        "If you cannot discard enough cards to satisfy the damage, you die and all "
        "players lose the game.",

        // 12
        "#Enemy immunity\n"
        "Each enemy is immune to the suit powers of cards played against it that "
        "match its own suit.\n"
        "\n"
        "For example, players will not draw cards when a Diamond is played against "
        "the Jack of Diamonds.",

        // 13
        "#Playing an Ace\n"
        "An Ace can be paired with one other card and counts as one towards the attack. "
        "The powers of both cards' suits apply.\n"
        "\n"
        "#Combos\n"
        "Instead of a single card you can play pairs, triplets or even four of a kind. "
        "Their values and powers add up, but a combo cannot be worth more than 10.",

        // 14
        "#Drawing an enemy\n"
        "In a hand, Jacks count as 10, Queens as 15 and Kings as 20, when attacking "
        "or suffering damage.\n"
        "\n"
        "#Yielding\n"
        "Instead of playing a card in Step 1 you can Yield. You still suffer the "
        "enemy's attack.",

        // 15
        "#Replenish\n"
        "Playing alone, you can replenish your hand from the Tavern deck twice in a "
        "game, with the Refill button.\n"
        "\n"
        "#Game end\n"
        "The players win by defeating the last King. They lose when a player cannot "
        "satisfy the damage dealt by an enemy.",

        // 16 (new on CHGame)
        "#Controls\n"
        "LEFT, RIGHT: along your hand and to the buttons.\n"
        "UP: choose a card to play.\n"
        "DOWN: put a chosen card back.\n"
        "A: press the button: Attack, Yield or Refill.\n"
        "\n"
        "Suffering damage, UP discards the card under the cursor.\n"
        "\n"
        "Hold START for 3 seconds to go back to the game menu.",

        // 17
        "\n\n\n"
        "#Support the developers\n"
        "\n"
        "www.badgersfrommars.com",

    };

}
