#include "Regicide.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::gameSwapPlayers_Init() {

    this->gameState = GameState::Game_SwapPlayers;

}   


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::gameSwapPlayers() {

    // Handle player actions ..

    if (PC::buttons.pressed(BTN_A)) { 

        uint8_t currentPlayer = this->gamePlay.getCurrentPlayer();
        Hand &currentHand = this->hands[currentPlayer];

        if (currentHand.getCardsAdded() > 0) {
            this->gamePlay.setCounter((Constants::DealDelay * currentHand.getCardsAdded()) + (Constants::DealDelay - 2));
            this->gameState = GameState::Game_Step0_AddCards;
            this->playSoundEffect(SoundEffect::Deal);
            this->gamePlay.setDiamondsCounter(11);
        }
        else {
            this->gameState = GameState::Game_Step1_Play;
        } 

    }         


    // Render page ..

    this->renderTitleBackground();
    this->renderCrown(true);
    PD::drawBitmap(64 - gfx_sprite4W(Images::SwapPlayers) / 2, Layout::Banner_Y + 1, Images::SwapPlayers);

}
