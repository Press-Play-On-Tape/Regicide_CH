#include <Arduino.h>
#line 1 "/Users/simonholmes/projects/Regicide_CH/Regicide_CH.ino"
// Regicide, for CHGame.
//
// A co-operative card game for one or two players: work together to defeat
// the twelve corrupt Jacks, Queens and Kings of the Castle deck, using the
// powers of your cards' suits, and survive each enemy's attack back. The
// original is Press Play On Tape's Pokitto game (its files are kept in
// original/).
//
// The screens are laid out again for CHGame's 128 x 128 (the Pokitto's was
// 220 x 176): see Layout in src/utils/Enums.h.
//
// The art is in art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*.

// Arduino finds libraries from the sketch's own includes, so both are named here.
#include <CHGame.h>
#include <CHGfx.h>

#include "src/Regicide.h"
#include "src/utils/GameCookie.h"
#include "src/utils/Palettes.h"

Game game;
GameCookie cookie;

void setup() {

    chgame.boot();
    dbg::begin("RGCD 1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(Palettes::Splash);        // the splash's own colours; the game's come in after it
    pal::setCycling(false);             // 14 and 15 are the game's colours, not FX_A/FX_B
    chgame.setFrameRate(30);            // the Pokitto's rate: the game counts frames

    cookie.load();
    game.setup(&cookie);

}

void loop() {

    dbg::poll();
    if (!chgame.nextFrame()) return;
    chgame.pollButtons();

    pal::tick();
    audio::update();
    gfx_wait();                         // the last frame has gone: draw this one
    cookie.flush();                     // a changed save is written here, clear of the flush
    pal::commit();

    game.loop();                        // the original game updates and draws in one pass

    gfx_flushAsync();

}
