#include <iostream>
#include "include/Game.h"

int main () {
    auto state = GameState::MainMenu;
    Player hero = createHero();

    // game-loop
    while (state != GameState::Quit) {
        switch (state) {                    // draw
            case GameState::MainMenu: showMenu(); break;
            case GameState::Shop: showShopMenu(hero); break;
            case GameState::GameOver: showGameOverMenu(); break;
            default: break;
        }

        char option = inputOption();        // input
        update(option, state, hero);  // update
    }

    std::cout << "Goodbye!\n";
    return 0;
}