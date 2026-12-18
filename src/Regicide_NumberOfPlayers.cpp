#include "Regicide.h"
#include "utils/Utils.h"


void Game::numberOfPlayers_Init() { 

    this->gameState = GameState::NoOfPlayers;
    this->gamePlay.setNumberOfPlayers(1);

}

void Game::numberOfPlayers() { 

    if (PC::buttons.pressed(BTN_RIGHT)) {

        this->gamePlay.incSelectorIndex();

    }         

    if (PC::buttons.pressed(BTN_LEFT)) {

        this->gamePlay.decSelectorIndex();

    }         

    if (PC::buttons.pressed(BTN_A)) { 

        switch (this->gamePlay.getSelectorIndex()) {

            case 0:
                this->gameState = GameState::Instructions_Init;
                break;


            case 1 ... 2:
                this->gamePlay.setNumberOfPlayers(this->gamePlay.getSelectorIndex());
                this->gameState = GameState::Game_Init;
                break;

        }

    }         

    if (PC::buttons.pressed(BTN_B)) { 

        this->gameState = GameState::Title;

    }    
  

    //  Render the state: "How to play", "1 player", "2 players", with arrows ..

    this->renderTitleBackground();
    this->renderCrown(false);

    PD::drawBitmap(21, Layout::Banner_Y + 3, Images::Arrow_Left);       // centred on the 12 pixel words (the arrow is 8 high)

    switch (this->gamePlay.getSelectorIndex()) {

        // Each centred across the screen; "N players" as one, with a 4 pixel space (as in "How to play").

        case 0:
            PD::drawBitmap(64 - gfx_sprite4W(Images::HowToPlay) / 2, Layout::Banner_Y + 1, Images::HowToPlay);
            break;


        case 1 ... 2:
            {
                const uint8_t *digit = Images::NumberOfPlayers_Digits[this->gamePlay.getSelectorIndex() - 1];
                int16_t width = gfx_sprite4W(digit) + 4 + gfx_sprite4W(Images::NumberOfPlayers);
                int16_t x = 64 - width / 2;

                PD::drawBitmap(x, Layout::Banner_Y + 1, digit);
                PD::drawBitmap(x + gfx_sprite4W(digit) + 4, Layout::Banner_Y + 1, Images::NumberOfPlayers);
            }
            break;

    }

    PD::drawBitmap(102, Layout::Banner_Y + 3, Images::Arrow_Right);

}
