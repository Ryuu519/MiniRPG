#include <iostream>
#include <string>
#include "include/Utils.h"
#include "include/Player.h"
#include "include/Enemy.h"

void showMenu() {
    std::cout << "1. New game\n";
    std::cout << "2. Quit game\n";
    std::cout << "3. Hero status\n";
    std::cout << "4. Inventory\n";
    std::cout << "5. Rest\n";
}

char inputOption() {
    std::string command;
    std::cout << "> ";
    std::getline(std::cin, command);

    if (command.empty()) {
        return ' ';
    }

    return command[0];
}

void showHeroStatus(const Player& hero) {
    hero.showStatus();
    std::cout << "Level: " << hero.getLevel() << " | XP: " << hero.getXP() <<"/"<< hero.getXPForLevelUp() << "\n";
    std::cout << "Potions: " << hero.getItemCount() << "\n";
}

void battle(Player& hero, Enemy& enemy) {
    std::cout << "A " << enemy.getName() << " has appeared!\n";

    while (hero.isAlive() && enemy.isAlive()) {
        showHeroStatus(hero);
        enemy.showStatus();
        std::cout << "1. Attack\n";
        std::cout << "2. Heal\n";
        std::cout << "3. Flee\n";
        char option = inputOption();

        switch (option) {
            case '1': {
                int dmg = hero.attack(enemy);
                std::cout << hero.getName() << " attacks with " << dmg << " damage.\n";
                break;
            }
            case '2': {
                if (!hero.hasItems()) {
                    std::cout << "No items left!\n";
                    continue;
                }

                if (hero.isFullHP()) {
                    std::cout << hero.getName() << " is already full HP.\n";
                    continue;
                }

                std::cout << "Choose an item (0 to cancel):\n";
                hero.showInventory();

                char choice = inputOption();
                if (choice == '0') continue;

                int itemIndex = choice - '1';
                if (!hero.useItem(itemIndex)) {
                    std::cout << "Invalid item!\n";
                    continue;
                }

                std::cout << hero.getName() << " used a potion.\n";
                break;
            }
            case '3': {
                if (hero.flee()) {
                    std::cout << hero.getName() << " fled successfully!\n";
                    return;
                }
                std::cout << hero.getName() << " failed to flee.\n";
                break;
            }
            default:
                std::cout << "Invalid input. Try again!\n";
                continue;
        }

        if (enemy.isAlive()) {
            int dmg = enemy.attack(hero);
            std::cout << enemy.getName() <<" attacks with " << dmg << " damage.\n";
        }
    }

    if (hero.isAlive()) {
        std::cout << hero.getName() << " has won!\n";
    } else {
        std::cout << hero.getName() << " lost!\nGame Over!\n";
    }
}

Enemy createRandomEnemy() {
    int enemyChoice = randNumber(1, 3);

    switch (enemyChoice) {
        case 1:
            return Enemy("Hell Pride", 30, 8, 5, 5, 25);
        case 2:
            return Enemy("Hell Envy", 40, 12, 8, 5, 50);
        default:
            return Enemy("Hell Wrath", 55, 20, 10, 5, 70);
    }
}

void update(char option, bool& isRunning, Player& hero) {
    switch(option) {
        case '1': {
            if (!hero.isAlive()) {
                std::cout << hero.getName() <<" is dead, can't create a new battle.\n";
                break;
            }

            std::cout << "New adventure starting!\n";

            Enemy enemy = createRandomEnemy();
            battle(hero, enemy);

            if (!enemy.isAlive()) {
                int xpGained = enemy.getXpReward();
                int levelsGained = hero.gainXP(xpGained);
                std::cout << hero.getName() << " gains " << xpGained << " XP.\n";
                if (levelsGained > 0) {
                    std::cout << "Level up! " << hero.getName() << " is at level " << hero.getLevel() << "!\n";
                }
            }

            break;
        }
        case '2':
            isRunning = false;
            break;
        case '3':
            showHeroStatus(hero);
            break;
        case '4':
            if (!hero.hasItems()) {
                std::cout << "Inventory is empty.\n";
            } else {
                hero.showInventory();
            }
            break;
        case '5':
            if (!hero.isAlive()) {
                std::cout << hero.getName() << " is dead and can't rest.\n";
                break;
            }

            if (hero.isFullHP()) {
                std::cout << hero.getName() <<" is already full HP.\n";
                break;
            }

            hero.healHP(hero.getHPMax());
            std::cout << hero.getName() << " rested, HP restored completely.\n";
            break;
        default:
            std::cout << "Invalid input. Try again!\n";
            break;
    }
}

int main () {
    bool isRunning = true;

    Player hero("Ryuu", 100, 15, 5, 10);

    hero.addItem(Item("Small Potion", 30));
    hero.addItem(Item("Small Potion", 30));

    while (isRunning) {
        showMenu();
        char option = inputOption();
        update(option, isRunning, hero);
    }

    std::cout << "Goodbye!\n";
    return 0;
}