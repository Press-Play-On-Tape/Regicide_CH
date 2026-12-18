#include "Regicide.h"
#include "utils/Utils.h"


// ---------------------------------------------------------------------------------------------------------------
// Render screen
//
// The play screen laid out for 128 x 128 (Layout, src/utils/Enums.h): on
// the left the Castle and the discard pile, the enemy's attack and health,
// the captions and the hand; on the right, on the panel, the Tavern, the
// player's attack and health, the legend and the buttons. The cards that
// fly between the piles take the same paths, scaled to the new places.
// ---------------------------------------------------------------------------------------------------------------

void Game::renderScreen(Hand &currentHand, Card &currentEnemy) {

    PD::clear(Colour::Table);


    // Upper decks ..

    this->renderBanner(Layout::Castle_X, "Castle");
    bool shake = (this->gameState == GameState::Game_Step3_DealDamage_Init);
    this->renderCastleDeck(Layout::Castle_X, Layout::Decks_Y, this->deck.getIndex(DeckTypes::Castle) + 1, this->gamePlay.getEnemyDiscardCounter() == 0 && this->gamePlay.getEnemyTavernCounter() == 0, shake);

    this->renderBanner(Layout::Discard_X, "Discard", 1);
    this->renderDiscardDeck(Layout::Discard_X, Layout::Decks_Y, this->gamePlay.getHeartsCounter() == 0);

    uint8_t attack = 0;

    if (currentEnemy.getAttack() - currentEnemy.getShieldVal() > 0) {
        attack = currentEnemy.getAttack() - currentEnemy.getShieldVal();
    }

    this->renderStats(Layout::Castle_X, Layout::Stats_Y, attack, currentEnemy.getHealth(), false);


    // Player hand ..

    switch (this->gameState) {

        case GameState::Game_Step1_Play:
        case GameState::Game_Step4_SufferDamage:
            this->renderPlayerHand(this->gamePlay.getCurrentPlayer(), 0, Layout::Hand_Y, this->gamePlay.getCardCursor(), currentHand.getCardsAdded());
            break;

        case GameState::Game_Step0_AddCards:
        case GameState::Game_Step2_Activate:
            if (this->gamePlay.getDiamondsCounter() == 0) {
                this->renderPlayerHand(this->gamePlay.getCurrentPlayer(), 0, Layout::Hand_Y, Constants::NoSelection, currentHand.getCardsAdded());
            }
            break;

        default:
            this->renderPlayerHand(this->gamePlay.getCurrentPlayer(), 0, Layout::Hand_Y, Constants::NoSelection, currentHand.getCardsAdded());
            break;

    }


    // Render the right-hand panel ..

    for (int16_t y = 0; y < 128; y = y + 32) {

        PD::drawBitmap(Layout::Panel_X, y, Images::RightSidePanel);

    }

    this->renderBanner(Layout::Tavern_X, "Tavern");
    this->renderTavernDeck(Layout::Tavern_X, Layout::Decks_Y);


    // Player number (two players only) ..

    if (this->gamePlay.getNumberOfPlayers() > 1) {

        char text[] = "P1";
        text[1] = '1' + this->gamePlay.getCurrentPlayer();
        PD::fillRect(Layout::Player_Number_X - 1, Layout::Count_Y - 1, 9, 7, Colour::Black);
        PD::print(Layout::Player_Number_X, Layout::Count_Y, text, Colour::Yellow);

    }


    // If the players is at risk of dying, flash the health ..

    attack = currentHand.getAttackValue(true);

    bool flash = currentHand.getHealth() < currentEnemy.getAttack() && this->gameState == GameState::Game_Step1_Play && PC::frameCount % 32 < 16;
    this->renderStats(Layout::Player_Stats_X, Layout::Player_Stats_Y, attack, currentHand.getHealth(), flash);

    this->renderLegend(currentHand, currentEnemy);


    // Where the cards fly from and to (the Pokitto's paths, scaled) ..

    auto drawToHand = [this]() {        // from the Tavern to the hand: 11 .. 1
        uint8_t c = this->gamePlay.getDiamondsCounter();
        PD::drawBitmap(36 + c * 5, Layout::Hand_Y - c * 7, Images::Card_Back);
    };

    switch (this->gameState) {

        case GameState::Game_Step0_AddCards:

            this->renderCaption(Caption::CardAddedToYourHand);

            if (this->gamePlay.getDiamondsCounter() > 0) {

                drawToHand();
                this->renderPlayerHand(this->gamePlay.getCurrentPlayer(), 0, Layout::Hand_Y, Constants::NoSelection, currentHand.getCardsAdded());

            }

            if (this->gamePlay.getNumberOfPlayers() > 1) {
                this->renderAttackButton(ButtonState::Disabled);
                this->renderYieldButton(ButtonState::Disabled);
            }
            else {

                if (currentHand.isValidAttack()) {
                    this->renderAttackButton(ButtonState::Disabled);
                }
                else {
                    this->renderYieldButton(ButtonState::Disabled, 151);
                }

                this->renderReplenishButton(ButtonState::Disabled, currentHand);
            }


            break;


        // ---------------------------------------------------------------------------------------------------------

        case GameState::Game_Step1_Play:

            this->renderCaption(Caption::AttackOrYield);

            if (this->gamePlay.getNumberOfPlayers() > 1) {
                this->renderAttackButton(this->gamePlay.getCardCursor() == Constants::CardCursor_Attack ? ButtonState::Highlighted : (currentHand.isValidAttack() ? ButtonState::Enabled : ButtonState::Disabled));
                this->renderYieldButton(this->gamePlay.getCardCursor() == Constants::CardCursor_Yield ? ButtonState::Highlighted : ButtonState::Enabled);
            }
            else {

                if (currentHand.getMarkedCardCount() > 0) {
                    this->renderAttackButton(this->gamePlay.getCardCursor() == Constants::CardCursor_Attack ? ButtonState::Highlighted : (currentHand.isValidAttack() ? ButtonState::Enabled : ButtonState::Disabled));
                }
                else {
                    this->renderYieldButton(this->gamePlay.getCardCursor() == Constants::CardCursor_Yield ? ButtonState::Highlighted : ButtonState::Enabled, 151);
                }

                this->renderReplenishButton(this->gamePlay.getCardCursor() == Constants::CardCursor_Replenish ? ButtonState::Highlighted : ButtonState::Enabled, currentHand);
            }

            break;


        // ---------------------------------------------------------------------------------------------------------

        case GameState::Game_Step2_Activate:

            if (this->gamePlay.getHeartsCounter() > 0) {

                // From the discard pile to the Tavern: 20 .. 1.

                PD::drawBitmap(Layout::Tavern_X - this->gamePlay.getHeartsCounter() * 2, Layout::Decks_Y, Images::Card_Back);
                this->renderCaption(Caption::CardsAddedToTavern);

            }

            if (this->gamePlay.getHeartsCounter() == 0 && this->gamePlay.getDiamondsCounter() > 0) {

                drawToHand();
                this->renderCaption(Caption::CardAddedToYourHand);

                this->renderPlayerHand(this->gamePlay.getCurrentPlayer(), 0, Layout::Hand_Y, Constants::NoSelection, currentHand.getCardsAdded());

            }

            this->renderAttackButton(ButtonState::Disabled);
            if (this->gamePlay.getNumberOfPlayers() > 1) {
                this->renderYieldButton(ButtonState::Disabled);
            }
            else {
                this->renderReplenishButton(ButtonState::Disabled, currentHand);
            }


            break;


        // ---------------------------------------------------------------------------------------------------------

        case GameState::Game_Step3_DealDamage_Init:
        case GameState::Game_Step3_DealDamage_DeadEnemy:
            {
                uint8_t attack = currentHand.getAttackValue();
                Card currentEnemy = this->deck.getCard(DeckTypes::Castle, this->deck.getIndex(DeckTypes::Castle));

                if (this->gamePlay.getCounter() > 0) {

                    this->renderCaption(Caption::AttackingTheEnemy);

                    for (uint8_t i = 0; i < Constants::AttackMax; i++) {

                        if (this->attacks.getAttack(i).getIndex() > 0) {

                            Attack &attack = this->attacks.getAttack(i);
                            PD::drawBitmap(Layout::Swoosh_X, attack.getY() < 30 ? Layout::Swoosh_Y1 : Layout::Swoosh_Y2, Images::Swooshes[(attack.getIndex() / (Constants::AttackLength / 4)) % 4]);

                        }

                    }

                }
                else {

                    // The defeated enemy goes to the discard pile (18 .. 1) or the Tavern (19 .. 1).

                    if (this->gamePlay.getEnemyDiscardCounter() > 0) {

                        this->renderCard(Layout::Discard_X - (this->gamePlay.getEnemyDiscardCounter() * 12) / 5, Layout::Decks_Y, this->gamePlay.getPreviousEnemy(), false, false);

                    }

                    if (this->gamePlay.getEnemyTavernCounter() > 0) {

                        this->renderCard(Layout::Tavern_X - (this->gamePlay.getEnemyTavernCounter() * 23) / 5, Layout::Decks_Y, this->gamePlay.getPreviousEnemy(), false, false);

                    }

                    if (attack == currentEnemy.getHealth()) {
                        this->renderCaption(Caption::EnemyDefeated, Caption::CardAddedToTavern);
                    }
                    else if (attack > currentEnemy.getHealth()) {
                        this->renderCaption(Caption::EnemyDefeated, Caption::CardAddedToDiscard);
                    }
                    else {
                        this->renderCaption(Caption::EnemyAttacked);
                    }

                }

            }

            this->renderAttackButton(ButtonState::Disabled);
            if (this->gamePlay.getNumberOfPlayers() > 1) {
                this->renderYieldButton(ButtonState::Disabled);
            }
            else {
                this->renderReplenishButton(ButtonState::Disabled, currentHand);
            }


            break;


        // ---------------------------------------------------------------------------------------------------------

        case GameState::Game_Step4_SufferDamage:
            {
                switch (this->gamePlay.getCounter()) {

                    case 0:
                        // The two lines reach under the cards raised to discard: the hand goes over them.
                        this->renderCaption(Caption::YouSurvivedThisRound, Caption::DiscardPoints);
                        this->renderPlayerHand(this->gamePlay.getCurrentPlayer(), 0, Layout::Hand_Y, this->gamePlay.getCardCursor(), currentHand.getCardsAdded());
                        break;

                    default:

                        switch (this->gamePlay.getHealthToDiscard()) {

                            case 0:
                                this->renderCaption(Caption::YouSurvivedThisRound);
                                break;

                            default:
                                this->renderCaption(Caption::YouDied);
                                break;

                        }

                }

            }

            this->renderAttackButton(ButtonState::Disabled);
            if (this->gamePlay.getNumberOfPlayers() > 1) {
                this->renderYieldButton(ButtonState::Disabled);
            }
            else {
                this->renderReplenishButton(ButtonState::Disabled, currentHand);
            }

            break;


        // ---------------------------------------------------------------------------------------------------------

        case GameState::Game_Step5_EnemyDead:
            this->renderCaption(Caption::EnemyDefeated);
            break;


        // ---------------------------------------------------------------------------------------------------------

        case GameState::Game_Over:
            {
                // The blood runs down the screen as the counter falls from
                // 248 to 0 (the Pokitto's rows; here times 8 / 11).

                this->renderCaption(Caption::YouDied);

                int16_t counter = this->gamePlay.getCounter();
                int16_t bloodY = ((176 - counter) * 8) / 11;

                if (bloodY > 0) PD::fillRect(0, 0, 128, bloodY, Colour::Red);
                PD::drawBitmap(0, bloodY, Images::Blood);
                PD::drawBitmap(24, ((64 - counter) * 8) / 11, Images::YouDiedText);
            }
            break;


        // ---------------------------------------------------------------------------------------------------------

        default:

            this->renderAttackButton(ButtonState::Disabled);
            if (this->gamePlay.getNumberOfPlayers() > 1) {
                this->renderYieldButton(ButtonState::Disabled);
            }
            else {
                this->renderReplenishButton(ButtonState::Disabled, currentHand);
            }

            break;

    }

}
