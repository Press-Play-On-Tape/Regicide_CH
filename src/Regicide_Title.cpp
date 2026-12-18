#include "Regicide.h"
#include "utils/Utils.h"


// ----------------------------------------------------------------------------
//  The background of the title screens: the mountains, the red band and the
//  lavender, a half mirrored ..
//
void Game::renderTitleBackground() {

    PD::drawBitmap(0, 0, Images::Background);
    PD::drawBitmapFlipH(64, 0, Images::Background);

}


// ----------------------------------------------------------------------------
//  The glint: a slanted band ( / ) that sweeps left to right over a picture
//  already drawn, turning its gold white. step runs 0 .. Glint_Steps - 1.
//
static constexpr uint8_t Glint_Steps = 18;          // frames to cross a picture
static constexpr uint8_t Glint_Every = 96;          // frames from one glint to the next
static constexpr int16_t Glint_Width = 16;          // the band, across
static constexpr int16_t Glint_Lead = 16;           // how far left of the picture the band starts

static void renderGlint(const uint8_t *image, int16_t x, int16_t y, uint8_t step) {

    static const uint8_t gold[16] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, Colour::White, Colour::White, 11, 12, 13, 14, 15 };

    int16_t w = gfx_sprite4W(image);
    int16_t h = gfx_sprite4H(image);

    // The band's left edge on the bottom row, from well left of the picture to wholly right.

    int16_t start = -(Glint_Width + h + Glint_Lead);
    int16_t left = start + (step * (w - start)) / (Glint_Steps - 1);

    for (int16_t r = 0; r < h; r++) {

        int16_t a = left + (h - 1 - r);                 // further right up the picture: a slant
        int16_t b = a + Glint_Width;
        if (a < 0) a = 0;
        if (b > w) b = w;
        if (a < b) remapRect(x + a, y + r, b - a, 1, gold);

    }

}


// ----------------------------------------------------------------------------
//  .. and the crown and the wreath under the band, glinting every 96 frames
//  if animate.
//
void Game::renderCrown(bool animate) {

    int16_t crownX = 64 - gfx_sprite4W(Images::Title_01_Top) / 2;        // centred, whatever its width

    PD::drawBitmap(crownX, Layout::Crown_Y, Images::Title_01_Top);
    PD::drawBitmap(Layout::Wreath_X, Layout::Wreath_Y, Images::Title_01_Bot);

    uint16_t step = PC::frameCount % Glint_Every;

    if (animate && step < Glint_Steps) {
        renderGlint(Images::Title_01_Top, crownX, Layout::Crown_Y, step);
        renderGlint(Images::Title_01_Bot, Layout::Wreath_X, Layout::Wreath_Y, step);
    }

}


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::title_Init() {

    this->gameState = GameState::Title;
    this->playTheme(Themes::Main);
    this->gamePlay.setCounter(0);

}   


// ----------------------------------------------------------------------------
//  Handle state updates .. 
//
void Game::title() {

    // Handle player actions ..

    if (PC::buttons.pressed(BTN_A)) { 

        this->gameState = GameState::NoOfPlayers_Init;

    }         

    if (PC::buttons.pressed(BTN_UP)) {

        this->cookie->sfx--;
        this->cookie->saveCookie();

        if (this->cookie->sfx != SoundEffects::Both && this->cookie->sfx != SoundEffects::Music) {

            this->muteTheme();
            
        }
        else {

            this->playTheme(Themes::Main);

        }

    }

    if (PC::buttons.pressed(BTN_DOWN)) {

        this->cookie->sfx++;
        this->cookie->saveCookie();

        if (this->cookie->sfx != SoundEffects::Both && this->cookie->sfx != SoundEffects::Music) {

            this->muteTheme();
            
        }
        else {

            this->playTheme(Themes::Main);
            
        }
        
    }

    // Render page ..

    this->renderTitleBackground();
    PD::drawBitmap(64 - gfx_sprite4W(Images::Title_02) / 2, Layout::Title_Y, Images::Title_02);
    this->renderCrown(true);

    switch (this->cookie->sfx) {

        case SoundEffects::Music:
            PD::drawBitmap(Layout::Sound_X, Layout::Sound_Y, Images::Sound_Music);
            break;

        case SoundEffects::SFX:
            PD::drawBitmap(Layout::Sound_X, Layout::Sound_Y, Images::Sound_SFX);
            break;

        case SoundEffects::Both:
            PD::drawBitmap(Layout::Sound_X, Layout::Sound_Y, Images::Sound_Both);
            break;

        default:
            PD::drawBitmap(Layout::Sound_X, Layout::Sound_Y, Images::Sound_None);
            break;

    }

}
