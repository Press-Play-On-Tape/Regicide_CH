#include "Regicide.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::winner_Init() {

    this->gameState = GameState::Winner;
    this->playTheme(Themes::Winner);

}   


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::winner() {


    // Handle player actions ..

    if (PC::buttons.pressed(BTN_A)) { 

        this->gameState = GameState::Title_Init;

    }         


    // Render page ..

    this->renderTitleBackground();
    this->renderCrown(true);
    PD::drawBitmap(64 - gfx_sprite4W(Images::Winner) / 2, Layout::Banner_Y + 1, Images::Winner);

}
