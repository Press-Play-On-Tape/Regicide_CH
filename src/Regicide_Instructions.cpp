#include "Regicide.h"
#include "utils/Utils.h"
#include "utils/Instructions.h"


// ----------------------------------------------------------------------------
//  Write text in the 3 x 5 font, wrapped at word breaks to w pixels: the
//  page format of src/utils/Instructions.h (# = a heading, an empty line =
//  a small gap). Returns the row under the last line. With draw false it
//  only measures.
//
int16_t wrapText(const char *text, int16_t x, int16_t y, int16_t w, bool draw) {

    constexpr uint8_t LineHeight = 7;
    constexpr uint8_t Gap = 3;
    constexpr uint8_t Space = 3;                // a space, across: a pixel less than the font's 4

    while (*text) {

        // A line of the text (to the next \n): a gap, or a heading, or words ..

        if (*text == '\n') {
            y += Gap;
            text++;
            continue;
        }

        uint8_t colour = Colour::White;

        if (*text == '#') {
            colour = Colour::Yellow;
            text++;
        }

        // .. wrapped: as many words as fit in w pixels, then the rest on the next rows.

        while (*text && *text != '\n') {

            while (*text == ' ') text++;

            uint8_t n = 0, lastBreak = 0;
            int16_t across = 0;                 // the pixels the first n characters take, with the gap after
            const char *p = text;

            while (p[n] && p[n] != '\n') {
                int16_t advance = p[n] == ' ' ? Space : p[n] == '~' ? 2 : 4;
                if (p[n] != ' ' && across + advance - 1 > w) break;
                if (p[n] == ' ') lastBreak = n;
                across += advance;
                n++;
            }

            uint8_t take = n;
            if (p[n] && p[n] != '\n' && p[n] != ' ' && lastBreak > 0) take = lastBreak;

            // Drawn a word at a time, for the narrower spaces.

            if (draw) {

                char word[32];
                int16_t cx = x;

                for (uint8_t i = 0; i < take; ) {

                    if (text[i] == ' ') { cx += Space; i++; continue; }

                    uint8_t k = 0;
                    while (i < take && text[i] != ' ' && k < sizeof(word) - 1) word[k++] = text[i++];
                    word[k] = 0;
                    cx += PD::print(cx, y, word, colour);

                }

            }

            y += LineHeight;
            text += take;

        }

        if (*text == '\n') text++;

    }

    return y;

}


void Game::instructions_Init() {

    this->gameState = GameState::Instructions;
    this->gamePlay.setCounter(1);

}   

void Game::instructions() {

    // Handle player actions ..

    if (PC::buttons.pressed(BTN_A) || PC::buttons.pressed(BTN_B)) { 

        this->gameState = GameState::NoOfPlayers_Init;

    }         

    if (PC::buttons.pressed(BTN_LEFT)) { 

        this->gamePlay.decCounter();
        
        if (this->gamePlay.getCounter() == 0) {

            this->gameState = GameState::NoOfPlayers_Init;

        }

    }         

    if (PC::buttons.pressed(BTN_RIGHT)) { 

        this->gamePlay.incCounter();
        
        if (this->gamePlay.getCounter() > Constants::Instructions_Pages) {

            this->gameState = GameState::NoOfPlayers_Init;

        }

    }         

    if (this->gameState == GameState::Instructions) {

        this->renderInstructions(this->gamePlay.getCounter());

    }

}


// ----------------------------------------------------------------------------
//  A page: the red "How to play" band, the text, and "< 3 of 17 >" ..
//
void Game::renderInstructions(uint8_t page) {

    PD::clear(Colour::Lavender);

    PD::fillRect(0, 0, 128, 18, Colour::Red);
    PD::fillRect(0, 18, 128, 1, Colour::Plum);
    PD::drawBitmap(28, 3, Images::HowToPlay);

    wrapText(Instructions::Pages[page - 1], 2, 22, 124, true);

    char footer[12];
    uint8_t n = 0;
    if (page >= 10) footer[n++] = '0' + page / 10;
    footer[n++] = '0' + page % 10;
    memcpy(footer + n, " of ", 4);
    n += 4;
    footer[n++] = '0' + Constants::Instructions_Pages / 10;
    footer[n++] = '0' + Constants::Instructions_Pages % 10;
    footer[n] = 0;

    PD::fillRect(0, 120, 128, 8, Colour::Plum);
    PD::printCentred(64, 121, footer, Colour::White);
    PD::drawBitmap(2, 120, Images::Arrow_Left);
    PD::drawBitmap(120, 120, Images::Arrow_Right);

}
