#include "Regicide.h"
#include "sounds/Sounds.h"


// The themes were streamed from the SD card (original/music/Regic_01.raw and
// Regic_02.raw) and looped; here they are melodies (src/sounds/Sounds.h).

void Game::playTheme(Themes theme) {

    #ifdef SOUNDS

    switch (this->cookie->sfx) {

        case SoundEffects::Music:
        case SoundEffects::Both:

            switch (theme) {

                case Themes::Main:
                    audio::melody(Sounds::THEME, true);
                    break;

                case Themes::Winner:
                    audio::melody(Sounds::WINNER, true);
                    break;

            }

            break;

        case SoundEffects::SFX:
        case SoundEffects::None:

            this->muteTheme();

    }

    #endif

}

void Game::muteTheme() {

    #ifdef SOUNDS
    audio::stopMusic();
    #endif

}


void Game::playSoundEffect(SoundEffect soundEffect) {

    #ifdef SOUNDS

    switch (this->cookie->sfx) {

        case SoundEffects::SFX:
        case SoundEffects::Both:
            audio::sfx(soundEffect);        // Sounds::EFFECTS is in SoundEffect's order
            break;

        default: break;
        
    }  

    #endif

}    

bool Game::changeAttackers(Card& currentEnemy) {

    if (this->deck.getIndex(DeckTypes::Castle) > 0) {

        this->deck.dealCard(DeckTypes::Castle, currentEnemy);

        for (uint8_t i = 0; i < 4; i++) {

            this->hands[i].setEnemyCardSuit(this->deck.getCard(DeckTypes::Castle, this->deck.getIndex(DeckTypes::Castle)).getSuit());
            
        }

        return false;

    }
    else {

        return true;

    }

}