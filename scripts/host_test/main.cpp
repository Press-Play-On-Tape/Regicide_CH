// Plays Regicide on this computer (not the board): an autopilot through the
// splash, the title, the "How to play" pages, a one-player game (to its end)
// and a two-player game (with the enemies weakened, so it is won), pressing
// the game's own buttons. It saves a frame of each screen and step to
// shots/*.ppm (run.sh), checks that every page of the rules fits, and stops
// on any undefined behaviour (UBSan) or a sprite or colour out of place.
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <set>
#include "CHGame.h"
#define private public                     // the harness looks at the game's state
#include "src/Regicide.h"
#undef private
#include "src/utils/Palettes.h"
#include "src/utils/Instructions.h"

HostChGame chgame;
uint8_t gfx_fb[GFX_FB_STRIDE * GFX_H];
int audio::sfxCount = 0, audio::melodies = 0; bool audio::music_ = false;
int save::stores = 0; uint8_t save::data[save::MAX_DATA]; bool save::have = false;
const uint16_t *pal::current = nullptr;
uint32_t micros() { static uint32_t t = 12345; return t += 25013; }

Game game;
GameCookie cookie;

// --- the framebuffer --------------------------------------------------------------

void gfx_pixel(int x, int y, uint8_t c) {
    if (c > 15) { fprintf(stderr, "bad colour %d\n", c); abort(); }
    if (c == 15) { fprintf(stderr, "drew the clear colour (15) at %d, %d\n", x, y); abort(); }
    if (x < 0 || y < 0 || x >= GFX_W || y >= GFX_H) return;
    uint8_t &b = gfx_fb[y * GFX_FB_STRIDE + x / 2];
    b = (x & 1) ? (b & 0x0F) | (c << 4) : (b & 0xF0) | c;
}
static uint8_t px(int x, int y) { uint8_t b = gfx_fb[y * GFX_FB_STRIDE + x / 2]; return (x & 1) ? b >> 4 : b & 15; }
void remapRect(int x, int y, int w, int h, const uint8_t *remap) {
    for (int j = y; j < y + h; j++) for (int i = x; i < x + w; i++)
        if (i >= 0 && j >= 0 && i < GFX_W && j < GFX_H) gfx_pixel(i, j, remap[px(i, j)]);
}
void gfx_clear(uint8_t c) { memset(gfx_fb, c | (c << 4), sizeof gfx_fb); }
void gfx_hline(int x, int y, int w, uint8_t c) { for (int i = 0; i < w; i++) gfx_pixel(x + i, y, c); }
void gfx_vline(int x, int y, int h, uint8_t c) { for (int i = 0; i < h; i++) gfx_pixel(x, y + i, c); }
void gfx_fillRect(int x, int y, int w, int h, uint8_t c) { for (int j = 0; j < h; j++) gfx_hline(x, y + j, w, c); }
void sprite4(const uint8_t *spr, int x, int y, const uint8_t *remap, int, uint8_t flip) {
    int w = spr[0], h = spr[1]; const uint8_t *p = spr + 2;
    for (int r = 0; r < h; r++) {
        int runs = *p++, col = 0;
        for (int k = 0; k < runs; k++) {
            uint8_t b = *p++; int len = (b >> 4) + 1, c = b & 15;
            if (c != 15) for (int i = 0; i < len; i++) {
                int xx = (flip & SPR_FLIP_H) ? x + w - 1 - (col + i) : x + col + i;
                gfx_pixel(xx, y + r, remap ? remap[c] : c);
            }
            col += len;
        }
        if (col > w) { fprintf(stderr, "sprite row %d is %d wide, not %d\n", r, col, w); abort(); }
    }
}

// CHGame's 3 x 5 font (Draw.cpp), lower case and all.
static const uint8_t F35[][3] = {
    {0x00,0x17,0x00},{0x03,0x00,0x03},{0x1F,0x0A,0x1F},{0x12,0x1F,0x09},{0x19,0x04,0x13},{0x0A,0x15,0x1A},{0x00,0x03,0x00},{0x00,0x0E,0x11},
    {0x11,0x0E,0x00},{0x0A,0x04,0x0A},{0x04,0x0E,0x04},{0x20,0x10,0x00},{0x04,0x04,0x04},{0x00,0x10,0x00},{0x18,0x06,0x01},{0x1F,0x11,0x1F},
    {0x12,0x1F,0x10},{0x1D,0x15,0x17},{0x11,0x15,0x1F},{0x07,0x04,0x1F},{0x17,0x15,0x1D},{0x1F,0x15,0x1D},{0x01,0x01,0x1F},{0x1F,0x15,0x1F},
    {0x17,0x15,0x1F},{0x0A,0x00,0x00},{0x20,0x1A,0x00},{0x04,0x0A,0x11},{0x0A,0x0A,0x0A},{0x11,0x0A,0x04},{0x02,0x29,0x06},{0x00,0x00,0x00},
    {0x1F,0x05,0x1F},{0x1F,0x15,0x1B},{0x1F,0x11,0x11},{0x1F,0x11,0x0E},{0x1F,0x15,0x11},{0x1F,0x05,0x01},{0x1F,0x11,0x1D},{0x1F,0x04,0x1F},
    {0x00,0x1F,0x00},{0x10,0x10,0x1F},{0x1F,0x04,0x1B},{0x1F,0x10,0x10},{0x1F,0x06,0x1F},{0x1F,0x01,0x1F},{0x1F,0x11,0x1F},{0x1F,0x05,0x07},
    {0x1F,0x31,0x1F},{0x1F,0x05,0x1B},{0x17,0x15,0x1D},{0x01,0x1F,0x01},{0x1F,0x10,0x1F},{0x0F,0x10,0x0F},{0x1F,0x0C,0x1F},{0x1B,0x04,0x1B},
    {0x07,0x1C,0x07},{0x19,0x15,0x13},{0x00,0x00,0x00},{0x00,0x00,0x00},{0x00,0x00,0x00},{0x00,0x00,0x00},{0x10,0x10,0x10},{0x00,0x00,0x00},
    {0x0C,0x12,0x1E},{0x1F,0x12,0x0C},{0x1E,0x12,0x12},{0x0C,0x12,0x1F},{0x0C,0x1A,0x14},{0x04,0x1F,0x05},{0x2E,0x2A,0x1E},{0x1F,0x02,0x1C},
    {0x00,0x1D,0x00},{0x20,0x1D,0x00},{0x1F,0x04,0x1A},{0x01,0x1F,0x00},{0x1E,0x04,0x1E},{0x1E,0x02,0x1E},{0x1E,0x12,0x1E},{0x3E,0x12,0x0C},
    {0x0C,0x12,0x3E},{0x1E,0x02,0x06},{0x14,0x12,0x0A},{0x02,0x0F,0x12},{0x1E,0x10,0x1E},{0x0E,0x10,0x0E},{0x1E,0x08,0x1E},{0x1A,0x04,0x1A},
    {0x2E,0x28,0x1E},{0x1A,0x12,0x16},
};
int text35(int x, int y, const char *s, uint8_t c) {
    int x0 = x;
    for (; *s; s++) {
        char ch = *s;
        if (ch == '\n') { x = x0; y += 7; continue; }
        if (ch == '~') { x += 2; continue; }
        if (ch >= '!' && ch <= 'z')
            for (int i = 0; i < 3; i++) for (int r = 0; r < 6; r++) if (F35[ch - '!'][i] >> r & 1) gfx_pixel(x + i, y + r, c);
        x += 4;
    }
    return x - x0;
}
const uint8_t *glyph35(char ch) { return ch >= '!' && ch <= 'z' ? F35[ch - '!'] : nullptr; }
int text35Width(const char *s) { int w = 0; for (; *s; s++) w += *s == '~' ? 2 : 4; return w ? w - 1 : 0; }

static std::set<std::string> taken;
static void shot(const std::string &name) {
    if (!taken.insert(name).second) return;
    std::string path = "shots/" + name + ".ppm";
    FILE *f = fopen(path.c_str(), "wb"); fprintf(f, "P6 128 128 255\n");
    for (int y = 0; y < 128; y++) for (int x = 0; x < 128; x++) {
        uint16_t c = pal::current[px(x, y)];
        uint8_t rgb[3] = { (uint8_t)((c >> 8 & 15) * 17), (uint8_t)((c >> 4 & 15) * 17), (uint8_t)((c & 15) * 17) };
        fwrite(rgb, 1, 3, f);
    }
    fclose(f);
    printf("  frame %6u  %s\n", chgame.frameCount, name.c_str());
}

// --- the autopilot ------------------------------------------------------------------

int main(int argc, char **argv) {
    long frames = argc > 1 ? atol(argv[1]) : 60000;

    // Every page of the rules must fit above the footer (row 120).
    int overflow = 0;
    for (uint8_t i = 0; i < Constants::Instructions_Pages; i++) {
        int16_t bottom = wrapText(Instructions::Pages[i], 2, 22, 124, false);
        if (bottom > 120) { printf("RULES PAGE %d RUNS OVER: to row %d (the footer is at 120)\n", i + 1, bottom); overflow++; }
    }
    static_assert(sizeof(Instructions::Pages) / sizeof(Instructions::Pages[0]) == Constants::Instructions_Pages, "pages");

    pal::init(Palettes::Splash);
    cookie.load();
    game.setup(&cookie);

    int games = 0;                  // 0: one player, 1: two players (weakened enemies), 2: done
    long since = 0, lastTap = -10; GameState last = GameState::Splash;
    bool sawRules = false, sawPlayers1 = false;
    int plays = 0, wins = 0, losses = 0, maxEnemies = 0;
    uint8_t lastPage = 0;

    for (long f = 0; f < frames && games < 2; f++) {
        GameState s = game.gameState;
        if (s != last) { since = 0; last = s; } else since++;
        uint8_t tap = 0;
        auto press = [&](uint8_t b) { if (f - lastTap >= 2) { tap = b; lastTap = f; } };
        GamePlay &gp = game.gamePlay;

        switch (s) {
            case GameState::Splash:
                if (since == 30) shot("01_Splash");
                if (since >= 45) press(A_BUTTON);
                break;
            case GameState::Title:
                if (since == 100) shot("02_Title");
                if (since < 110 && chgame.frameCount % 96 == 3) shot("02_Title_Glint_3");
                if (since < 110 && chgame.frameCount % 96 == 7) shot("02_Title_Glint_7");
                if (since >= 110) press(A_BUTTON);
                break;
            case GameState::NoOfPlayers:
                if (since < 10) break;
                if (!sawRules) {
                    if (gp.getSelectorIndex() == 0) { shot("03_Menu_HowToPlay"); press(A_BUTTON); }
                    else press(LEFT_BUTTON);
                }
                else {
                    uint8_t want = games == 0 ? 1 : 2;
                    if (gp.getSelectorIndex() < want) press(RIGHT_BUTTON);
                    else if (since > 20) { shot(want == 1 ? "04_Menu_1Player" : "04_Menu_2Players"); press(A_BUTTON); }
                }
                break;
            case GameState::Instructions: {
                uint8_t page = gp.getCounter();
                if (page != lastPage) { since = 0; lastPage = page; }
                if (since == 2) { char n[32]; snprintf(n, sizeof n, "05_Rules_%02d", page); shot(n); }
                if (since >= 4) press(RIGHT_BUTTON);
                if (page == Constants::Instructions_Pages && since >= 4) sawRules = true;
                break;
            }
            case GameState::Game_NewHand:
                if (since == 36) shot(games == 0 ? "10_Deal" : "20_Deal_2P");
                break;
            case GameState::Game_Step0_AddCards:
                if (since == 4) shot("11_Cards_Added");
                break;
            case GameState::Game_Step1_Play: {
                Hand &h = game.hands[gp.getCurrentPlayer()];
                Card &enemy = game.deck.getCard(DeckTypes::Castle, game.deck.getIndex(DeckTypes::Castle));
                if (games == 1 && enemy.getHealth() > 3) enemy.setHealth(3);       // the two-player game is won
                if (since == 6) shot(games == 0 ? "12_Play" : "21_Play_2P");
                if (since < 10) break;
                if (h.getCardIndex() < 0) { press(A_BUTTON); break; }               // nothing to play: replenish / yield
                if (h.getMarkedCardCount() == 0) {
                    // The card worth most, with a little variety: every third turn the least.
                    int best = 0;
                    for (int i = 0; i <= h.getCardIndex(); i++) {
                        int v = h.getCard(i).getHealthPoints(), b = h.getCard(best).getHealthPoints();
                        if (plays % 3 == 2 ? v < b : v > b) best = i;
                    }
                    if (gp.getCardCursor() != best) gp.setCardCursor(best);
                    else press(UP_BUTTON);
                }
                else if (gp.getCardCursor() != Constants::CardCursor_Attack) {
                    if (since > 16) shot(games == 0 ? "13_Card_Chosen" : "22_Card_Chosen_2P");
                    if (since > 18) gp.setCardCursor(h.isValidAttack() ? Constants::CardCursor_Attack : Constants::CardCursor_Yield);
                }
                else {
                    if (since > 22) shot("14_Attack_Button");
                    if (since > 24) { press(A_BUTTON); plays++; }
                }
                break;
            }
            case GameState::Game_Step2_Activate:
                if (gp.getHeartsCounter() == 10) shot("15_Hearts_Heal");
                if (gp.getHeartsCounter() == 0 && gp.getDiamondsCounter() == 6) shot("16_Diamonds_Draw");
                break;
            case GameState::Game_Step3_DealDamage_Init:
                if (since == 6) shot("17_Attack_Swoosh");
                break;
            case GameState::Game_Step3_DealDamage_DeadEnemy:
                if (since == 6) shot(game.enemyKilled == EnemyKilledType::Tavern ? "18_Enemy_To_Tavern" : "18_Enemy_To_Discard");
                break;
            case GameState::Game_Step4_SufferDamage:
                if (gp.getCounter() == 0) {
                    if (since == 6) shot("19_Suffer_Damage");
                    if (since > 8 && since % 6 == 0) press(UP_BUTTON);
                }
                break;
            case GameState::Game_Step5_EnemyDead:
                if (since == 10) shot("19_Enemy_Defeated");
                break;
            case GameState::Game_SwapPlayers:
                if (since == 20) shot("23_Swap_Players");
                if (since > 30) press(A_BUTTON);
                break;
            case GameState::Game_Over:
                if (gp.getCounter() == 120) shot("30_Game_Over_1");
                if (gp.getCounter() == 0 && since > 40) { shot("31_Game_Over_2"); losses++; maxEnemies = std::max(maxEnemies, 11 - game.deck.getIndex(DeckTypes::Castle)); press(A_BUTTON); games++; }
                break;
            case GameState::Winner:
                if (since == 40) shot("32_Winner");
                if (since > 50) { wins++; press(A_BUTTON); games++; }
                break;
            default: break;
        }

        chgame.now = tap;
        chgame.frameCount++;
        game.loop();
        cookie.flush();
        (void)sawPlayers1;
    }

    printf("frame %u, state %d. %d plays; %d won, %d lost (the one-player game beat %d enemies); %d effects, %d melodies, %d saves\n",
           chgame.frameCount, (int)game.gameState, plays, wins, losses, maxEnemies, audio::sfxCount, audio::melodies, save::stores);
    if (overflow) return 1;
    return games < 2 ? 2 : 0;
}
