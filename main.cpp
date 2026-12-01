#include <iostream>
#include "include/Game.h"
#include "include/Player.h"
#include "include/Item.h"

int main () {
    bool isRunning = true;

    Player hero("Ryuu", 100, 15, 5, 10);

    hero.addItem(Item("Small Potion", 30));
    hero.addItem(Item("Small Potion", 30));

    // game-loop
    while (isRunning) {
        showMenu();                             // draw
        char option = inputOption();            // input
        update(option, isRunning, hero);  // update
    }

    std::cout << "Goodbye!\n";
    return 0;
}