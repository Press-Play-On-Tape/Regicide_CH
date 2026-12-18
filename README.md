# Regicide for CHGame

A co-operative card game for one or two players. Twelve corrupt Jacks, Queens and Kings wait in the Castle deck. Play cards from your hand to attack each one, using the powers of your cards' suits, then survive its attack back by discarding cards. Defeat the last King to win.

This is Press Play On Tape's Pokitto game, ported to CHGame. The Pokitto project is kept unchanged in [original/](original/).

## Controls

| Button | Menus | Playing |
|---|---|---|
| LEFT / RIGHT | Choose: How to play, 1 player, 2 players. Turn the rules' pages | Move along your hand and to the buttons |
| UP / DOWN | On the title: music, effects, both or none | UP chooses a card, DOWN puts it back. Suffering damage, UP discards the card under the cursor |
| A | Start, choose | Press the button under the cursor: Attack, Yield or Refill |
| B | Back to the title (from the players' menu), or out of the rules | |
| START | Skips the splash. Hold for 3 s to go back to the CHGame menu | Same |

## Screen layout

The Pokitto's screen is 220 × 176 and CHGame's is 128 × 128. A card game shrunk by one scale would leave the cards and their lettering too small to read, so the play screen is laid out again:

- **On the left:** the Castle and the discard pile, the enemy's attack and health, a two-line caption box, and your hand, fanned out to fit.
- **On the right panel:** the Tavern, your attack and health (flashing red when the enemy's next attack would kill you), the legend of the suits' powers, and the two buttons.

A card is 24 × 40 pixels (the Pokitto's were 40 × 70). The words the Pokitto drew as pictures (captions, labels, buttons, numbers) are written in CHGame's 3 × 5 font. "Replenish" does not fit on a button, so it is **Refill**.

The title screens keep their pictures, shrunk to 0.58 across. Every place is in [src/utils/Enums.h](src/utils/Enums.h), under `Layout`.

## How to play

The Pokitto showed 16 pictures of rules from its SD card. Here they are text, in [src/utils/Instructions.h](src/utils/Instructions.h), wrapped to the screen as they are drawn, so you can edit them freely. A Controls page is added, for 17 in all. The host test (below) reports any page that runs over.

## Art

Every image is a PNG in [art/](art/), at the size it is drawn. Edit them with any paint program, then rebuild the image data:

```
python3 scripts/make_art.py
```

This writes [src/images/Sprites.h](src/images/Sprites.h) and [Sprites.cpp](src/images/Sprites.cpp), plus `art/sheet.png` (every sprite, 4×) so you can check the result.

- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** the PNGs are indexed in the game's 15 colours: the Pokitto's `palettePico`, with its colours 14 and 15 swapped (15 is clear here; the Pokitto's peach is 14). Any other colour becomes the nearest of those. To pick them in an editor, use `art/palette/Regicide.clr` (the Mac colour picker: Colour Palettes tab, menu > Open..., or copy it to `~/Library/Colors`) or `Regicide.ase` (Photoshop, Aseprite, Affinity, Pixelmator). `Regicide_Splash.*` hold the splash colours. If you change `PAL` in `scripts/make_art.py`, run `python3 scripts/make_swatches.py` to remake them.
- **Sets:** the images the game picks by number, such as `Images::Kings[]` (by suit: Spades, Clubs, Diamonds, Hearts), are listed in [src/images/Images.cpp](src/images/Images.cpp).
- **Splash screen:** the `Splash_*` images and the splash's animation are Scrambler's (Scramble_CH). They have their own palette, `SPLASH_PAL`.
- **Cards:** `Card_Front_Normal` and `Card_Front_Highlight` (the card under the cursor) are the blank fronts. The rank and the small suit go in the top corner, and the `Number_Large_*` and `*_Coloured_Rot` images upside down in the bottom one. `Jack_*`, `Queen_*` and `King_*` are the court.
- **Buttons:** `Button_Normal`, `Button_Grey` and `Button_Highlight` are blank; the game writes the words on them.

`scripts/convert_pokitto_art.py` made the first PNGs from the Pokitto originals. Small icons are kept as they were. Pictures are shrunk: each new pixel takes the colour covering most of the old pixels under it. Frames (card fronts, buttons, the legend panel) are rebuilt from their edges. It never overwrites a PNG already in `art/` unless you name it or pass `--force`, so your edits are safe.

## Sound

CHGame has one buzzer and plays one note at a time. The Pokitto streamed its two themes from the SD card and played two sampled effects, so here:

- the title theme and the winner's fanfare are melodies written for the buzzer (both repeat, as the originals did);
- the deal and the attack are short sweeps shaped like the samples they replace.

They are all in [src/sounds/Sounds.h](src/sounds/Sounds.h).

## Changes from the Pokitto version

- **Two players, the end of the game:** the check for both hands being empty read `hands[1].getCardIndex()` without `< 0`, so an empty hand (-1) counted as true and the check went the wrong way round. It now asks whether both hands are empty.
- **The first deal:** the deal counted up from wherever the "How to play" pages left a shared counter. After paging past the last page, the first round of the deal was missed. A game now starts its count at 0, with the cursor on the first card.
- **Bigger piles:** the Tavern and the discard pile held 42 cards, but the 40 numbered cards and the defeated enemies can overrun that late in a long game. They now hold the whole deck, 52.
- **Attack and health** were shown as two figures, so a hand worth more than 99 (Kings count 20) showed wrongly. They now show three.
- **The empty discard pile** shows the empty card outline, as the other piles do.
- **The last page of the rules** (page 16, "Support the developers") was never shown. It is now, after a new Controls page.

## Building

Open `Regicide_CH.ino` in the Arduino IDE with the CHGame board package, then choose board Rev0 or Rev1. Or, without the IDE:

```
sh scripts/build.sh            # both boards; or rev0 / rev1
```

This uses the board package's own compiler and settings. It writes `build/rev0/Regicide_CH.bin` and `build/rev1/Regicide_CH.bin`. A build uses about 44 KB of the 50.9 KB of flash (the art is 16 KB of it), and 13.2 KB of the 18.4 KB of RAM.

To pack both into `build/Regicide_CH.chgame` for the SD card menu:

```
python3 scripts/make_chgame.py
```

The menu picture is [docs/cart.png](docs/cart.png). The Pokitto original had no LICENSE file. If you add one at the top of the sketch, `make_chgame.py` includes it in the package.

## Testing on a computer

```
sh scripts/host_test/run.sh
```

This plays the game on a Mac with stand-ins for the CHGame library. An autopilot goes through the splash, the title, every page of the rules, a one-player game to its end and a two-player game (its enemies weakened, so it is won). It saves a frame of each screen and step to `scripts/host_test/shots/`, and stops on any undefined behaviour. `python3 scripts/make_cart.py` remakes `docs/cart.png` from those frames.
