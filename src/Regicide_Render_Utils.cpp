#include "Regicide.h"
#include "utils/Utils.h"


// ---------------------------------------------------------------------------------------------------------------
//  The pieces of the play screen, at their places on the 128 x 128 screen
//  (Layout, src/utils/Enums.h). A card is 24 x 40 (the Pokitto's 40 x 70);
//  its rank and the numbers are in the 3 x 5 font.
// ---------------------------------------------------------------------------------------------------------------

namespace {

    const char * const Ranks[] = { "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" };

    // The captions, in the order of Caption (src/utils/Enums.h): a line of
    // 22 characters at most. The Pokitto's longer ones are shortened.
    const char * const Captions[] = {
        "Attacking the enemy..",
        "Attack enemy or yield?",
        "Discard",                      // .. the points to discard, then "points."
        "Enemy attacked!",
        "Enemy defeated!",
        "Card added to Discard.",
        "Card added to hand.",
        "Card added to Tavern.",
        "Cards added to Tavern.",
        "You died! Game over.",
        "You survived!",
        "Survived this round.",
    };

    // The buttons' words, and their colour on each ButtonState's button.
    const uint8_t ButtonText[] = { Colour::Black, Colour::White, Colour::White };

}


// Where the rank goes across, in the top corner: a 10 is wider, so a pixel further left.
static int16_t rankX(uint8_t number) {

    return number == 9 ? 2 : 3;

}

// The rank in the bottom corner, the right way up, in the box the top corner's
// would fill on a card turned round (ox, oy: where the top corner's is).
static void printBottom(int16_t x, int16_t y, int16_t ox, int16_t oy, const char *text) {

    PD::print(x + Layout::Card_W - ox - PD::width(text), y + Layout::Card_H - oy - 5, text, Colour::Black);

}


void Game::renderCard_Side(int16_t x, int16_t y) {

    PD::drawBitmap(x, y, Images::Card_Front_Normal);

}

void Game::renderCard(int16_t x, int16_t y, Card &card, bool highlight, bool logo) {

    PD::drawBitmap(x, y, highlight ? Images::Card_Front_Highlight : Images::Card_Front_Normal);

    uint8_t number = card.getNumber() % 13;
    uint8_t suit = static_cast<uint8_t>(card.getSuit());

    switch (number) {

        case 0 ... 9:
            {
                // The suit upside down and the rank upright, in the bottom corner.

                if (logo) PD::drawBitmap(x + 6, y + 11, Images::Logo);
                PD::drawBitmap(x + Layout::Card_W - 9, y + Layout::Card_H - 17, Images::Suits_Coloured_Rot[suit]);
                printBottom(x, y, rankX(number), 2, Ranks[number]);
            }
            break;

        case Cards::Jack:
            PD::drawBitmap(x + 3, y + 4, Images::Jacks[suit]);
            break;

        case Cards::Queen:
            PD::drawBitmap(x + 4, y + 3, Images::Queens[suit]);
            break;

        case Cards::King:
            PD::drawBitmap(x + 3, y + 2, Images::Kings[suit]);
            break;

    }

    // The rank and suit in the top corner, over the court's pictures ..

    PD::print(x + rankX(number), y + 2, Ranks[number], Colour::Black);
    PD::drawBitmap(x + 1, y + 8, Images::Suits_Coloured[suit]);

}

void Game::renderPlayerHand(uint8_t playerIdx, int16_t x, int16_t y, uint8_t selectedIndex, uint8_t cardsToSuppress) {

    int16_t numberOfCards = this->hands[playerIdx].getCardIndex() - cardsToSuppress + 1;
    if (numberOfCards <= 0) return;


    // The cards fan out across the hand's width: a card and a gap apart
    // when there are few, overlapping more as the hand fills.

    int16_t spacing = Layout::Card_W + 2;

    if (numberOfCards > 1) {
        int16_t fit = (Layout::Hand_Width - Layout::Card_W) / (numberOfCards - 1);
        if (fit < spacing) spacing = fit;
    }

    // Eight or more are a pixel further apart, from the left edge: the last
    // ones run under the right panel (drawn after the hand).

    if (numberOfCards >= Layout::Hand_Spread) {
        spacing = spacing + 1;
    }
    else {
        x = x + (Layout::Hand_Width - ((numberOfCards - 1) * spacing + Layout::Card_W)) / 2;
    }

    for (uint8_t i = 0; i < numberOfCards; i++) {

        Card card = this->hands[playerIdx].getCard(i);
        bool marked = this->hands[playerIdx].isMarked(i);

        this->renderCard(x, y - (marked ? Layout::Hand_Raise : 0), card, i == selectedIndex, false);
        x = x + spacing;

    }

}

void Game::renderCastleDeck(int16_t x, int16_t y, uint8_t numberOfCards, bool displayTopCard, bool shakeTopCard) {

    int8_t endCard = this->deck.getIndex(DeckTypes::Castle);
    uint8_t startCard = endCard > 3 ? endCard - 3 : 0;

    int8_t xOffset = 0;
    int8_t yOffset = 0;

    if (shakeTopCard) {

        const int8_t xOffsets[] = { 0, -1, 0, 1 };
        const int8_t yOffsets[] = { 1, 0, -1, 0 };

        uint8_t frame = PC::frameCount % 4;
        xOffset = xOffsets[frame];
        yOffset = yOffsets[frame];

    }

    if (numberOfCards == 0) {

        PD::drawBitmap(x, y, Images::Card_Placeholder);

    }
    else {

        for (uint8_t i = startCard; i <= endCard; i++) {

            if (i < endCard) {
                this->renderCard_Side(x, y);
            }
            else if (!displayTopCard) {
                PD::drawBitmap(x + xOffset, y + yOffset, Images::Card_Back);
            }
            else {
                Card card = this->deck.getCard(DeckTypes::Castle, i);
                this->renderCard(x + xOffset, y + yOffset, card, false, false);
            }

            if (i < endCard) x = x + Layout::Stack_Step;

        }

    }

    this->renderCardCount(x + Layout::Card_W, y, numberOfCards);

}

void Game::renderTavernDeck(int16_t x, int16_t y) {

    int8_t endCard = this->deck.getIndex(DeckTypes::Tavern);
    uint8_t startCard = endCard > 3 ? endCard - 3 : 0;

    if (endCard < 0) {

        PD::drawBitmap(x, y, Images::Card_Placeholder);

    }
    else {

        for (uint8_t i = startCard; i <= endCard; i++) {

            PD::drawBitmap(x, y, Images::Card_Back);
            if (i < endCard) x = x + Layout::Stack_Step;

        }

    }

    this->renderCardCount(x + Layout::Card_W, y, endCard + 1);

}

void Game::renderDiscardDeck(int16_t x, int16_t y, bool displayTopCard) {

    int8_t endCard = this->deck.getIndex(DeckTypes::Discard) + 1;
    uint8_t startCard = endCard > 3 ? endCard - 3 : 0;

    if (endCard <= 0) {

        PD::drawBitmap(x, y, Images::Card_Placeholder);

    }
    else {

        for (uint8_t i = startCard; i < endCard; i++) {

            if (i < endCard - 1) {
                this->renderCard_Side(x, y);
            }
            else {

                if (!displayTopCard) {
                    PD::drawBitmap(x, y, Images::Card_Back);
                }
                else {
                    Card card = this->deck.getCard(DeckTypes::Discard, i);
                    this->renderCard(x, y, card, false, true);
                }

            }

            if (i < endCard - 1) x = x + Layout::Stack_Step;

        }

    }

    this->renderCardCount(x + Layout::Card_W, y, endCard < 0 ? 0 : endCard);

}

// The number of cards in a pile, under it: right-aligned at x.
void Game::renderCardCount(int16_t x, int16_t y, uint8_t numberOfCards) {

    (void)y;
    int16_t w = numberOfCards >= 10 ? 9 : 5;
    PD::fillRect(x - w - 1, Layout::Count_Y - 1, w + 1, 7, Colour::Black);
    PD::printNumberRight(x - 2, Layout::Count_Y, numberOfCards, Colour::White);

}

// A pile's name, over it: white on a black label as wide as the pile.
// A pile's label, over the pile (its top card and the edges under it);
// extraLeft widens the box to the left without moving the words.
void Game::renderBanner(int16_t x, const char *text, int16_t extraLeft) {

    constexpr int16_t w = Layout::Card_W + 3 * Layout::Stack_Step;

    PD::fillRect(x - extraLeft, Layout::Label_Y - 1, w + extraLeft, 7, Colour::Black);
    PD::printCentred(x + w / 2, Layout::Label_Y, text, Colour::White);

}

// "Attack" and "Health". The enemy's on one line, the player's on two
// (flashing the health red when the next attack would kill).
void Game::renderStats(int16_t x, int16_t y, uint8_t attack, uint8_t health, bool flashHealth) {

    if (x < Layout::Panel_X) {

        PD::print(x, y, "Attack", Colour::LightGrey);
        PD::printNumberRight(x + 34, y, attack, Colour::White);
        PD::print(x + 41, y, "Health", Colour::LightGrey);
        PD::printNumberRight(x + 75, y, health, Colour::White);

    }
    else {

        PD::fillRect(x - 2, y - 1, 40, 14, Colour::Black);
        if (flashHealth) PD::fillRect(x - 2, y + 6, 40, 7, Colour::Red);

        PD::print(x, y, "Attack", Colour::LightGrey);
        PD::printNumberRight(x + 36, y, attack, Colour::White);
        PD::print(x, y + 7, "Health", Colour::LightGrey);
        PD::printNumberRight(x + 36, y + 7, health, Colour::White);

    }

}

// A button and its words, centred; a second word follows the first after
// a gap narrower than the font's spaces ("Refill x2").

static constexpr int16_t Button_Word_Gap = 2;

static void renderButton(int16_t y, ButtonState state, const char *text, const char *text2 = nullptr) {

    uint8_t s = static_cast<uint8_t>(state);

    PD::drawBitmap(Layout::Button_X, y, Images::Buttons[s]);

    if (text2 == nullptr) {
        PD::printCentred(Layout::Button_X + 19, y + 2, text, ButtonText[s]);
    }
    else {
        int16_t w1 = PD::width(text);
        int16_t x = Layout::Button_X + 19 - (w1 + Button_Word_Gap + PD::width(text2) + 1) / 2;
        PD::print(x, y + 2, text, ButtonText[s]);
        PD::print(x + w1 + Button_Word_Gap, y + 2, text2, ButtonText[s]);
    }

}

void Game::renderAttackButton(ButtonState state) {

    renderButton(Layout::Button_Y1, state, "Attack");

}

// The Pokitto's y 151 is the upper button, 164 the lower.
void Game::renderYieldButton(ButtonState state, uint8_t y) {

    renderButton(y == 151 ? Layout::Button_Y1 : Layout::Button_Y2, state, "Yield");

}

void Game::renderReplenishButton(ButtonState state, Hand &currentHand) {

    // "Refill" (the Pokitto's "Replenish" does not fit) and how many are left.

    char count[] = "x0";
    count[1] = '0' + this->gamePlay.getReplenish();

    if (this->gamePlay.getReplenish() > 0 && currentHand.getCardIndex() < 7) {

        renderButton(Layout::Button_Y2, state, "Refill", count);

    }
    else {

        renderButton(Layout::Button_Y2, ButtonState::Disabled, "Refill", count);

    }

}

void Game::renderLegend(Hand &currentHand, Card &currentEnemy) {

    PD::drawBitmap(Layout::Legend_X, Layout::Legend_Y, Images::LegendPanel);

    static const CardSuit suits[] = { CardSuit::Hearts, CardSuit::Diamonds, CardSuit::Clubs, CardSuit::Spades };
    static const char * const powers[] = { "Heal", "Draw", "Dmg x2", "Shield" };

    for (uint8_t i = 0; i < 4; i++) {

        uint8_t suit = static_cast<uint8_t>(suits[i]);
        int16_t y = Layout::Legend_Y + 2 + i * Layout::Legend_Row;

        bool selected = currentHand.getMarkedSuit(suits[i]) || (suits[i] == CardSuit::Spades && currentEnemy.getShield());

        if (currentEnemy.getSuit() == suits[i]) continue;       // the enemy is immune to its own suit: its row is left empty

        PD::drawBitmap(Layout::Legend_X + 3, y, selected ? Images::Suits_Coloured[suit] : Images::Suits_Disabled[suit]);
        PD::print(Layout::Legend_X + 13, y + 2, powers[i], selected ? Colour::White : Colour::DarkGrey);

    }

}

void Game::renderCaption(Caption caption) {

    this->renderCaption(caption, Caption::None);

}

// Caption text: as the 3 x 5 font, but each space a pixel narrower (3, not 4).
static void printCaption(int16_t x, int16_t y, const char *text) {

    char word[24];

    while (*text) {

        uint8_t n = 0;
        while (text[n] && text[n] != ' ' && n < sizeof(word) - 1) { word[n] = text[n]; n++; }
        word[n] = 0;

        x += PD::print(x, y, word, Colour::White);
        text += n;

        while (*text == ' ') { x += 3; text++; }

    }

}

void Game::renderCaption(Caption caption1, Caption caption2) {

    PD::fillRect(0, Layout::Caption_Y, Layout::Caption_W, caption2 == Caption::None ? 8 : Layout::Caption_H, Colour::Black);

    Caption captions[2] = { caption1, caption2 };

    for (uint8_t i = 0; i < 2; i++) {

        if (captions[i] == Caption::None) continue;

        int16_t y = Layout::Caption_Y + 1 + i * 7;

        if (captions[i] == Caption::DiscardPoints) {

            // "Discard 12 points."

            char text[] = "Discard 00 points.";
            uint8_t points = this->gamePlay.getHealthToDiscard();
            uint8_t at = 8;
            if (points >= 10) text[at++] = '0' + (points / 10) % 10;
            text[at++] = '0' + points % 10;
            memcpy(text + at, " points.", 9);
            printCaption(1, y, text);

        }
        else {

            printCaption(1, y, Captions[static_cast<uint8_t>(captions[i])]);

        }

    }

}
