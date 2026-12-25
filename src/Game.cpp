#include "../include/Game.h"
#include "../include/Enemy.h"
#include "../include/Demon.h"
#include "../include/Utils.h"
#include "../include/Item.h"
#include "../include/EnemyData.h"
#include "../include/ItemData.h"
#include "../include/DataLoader.h"
#include <iostream>
#include <string>
#include <memory>
#include <cctype>
#include <vector>

static std::string withArticle(const std::string& name) {
    if (name.empty()) return "A";

    char firstLetter = static_cast<char>(std::tolower(static_cast<unsigned char>(name[0])));

    switch (firstLetter) {
        case 'a': case 'e': case 'i': case 'o': case 'u':
            return "An " + name;
        default:
            return "A " + name;
    }
}

Player createHero() {
    // stats
    Player hero("Ryuu", 100, 15, 0, 5, 10);

    // items
    hero.addItem(Item("Small Healing Potion", 30, 0, 0, 0));
    hero.addItem(Item("Small Healing Potion", 30, 0, 0, 0));

    return hero;
}

static void battle(Player& hero, Enemy& enemy) {
    std::cout << withArticle(enemy.getName()) << " has appeared!\n";

    while (hero.isAlive() && enemy.isAlive()) {
        hero.showStatus();
        enemy.showStatus();
        std::cout << "1. Attack\n";
        std::cout << "2. Devil Trigger (ON/OFF)\n";
        std::cout << "3. Items\n";
        std::cout << "4. Flee\n";
        char option = inputOption();

        switch (option) {
            case '1': {
                AttackResult hit = hero.attack(enemy);
                if (hit.crit) {
                    std::cout << hero.getName() << " lands a critical strike!\n";
                }
                std::cout << hero.getName() << " attacks with " << hit.damage << " damage.\n";

                if (hit.healed > 0) std::cout << hero.getName() << " heals for " << hit.healed << " HP.\n";
                if (hit.dtEnded) std::cout << "Devil Trigger has ended.\n";

                break;
            }
            case '2': {
                std::cout << hero.activateDT() << "\n";
                continue;
            }
            case '3': {
                if (!hero.hasItems()) {
                    std::cout << "No items left!\n";
                    continue;
                }

                std::cout << "Choose an item (0 to cancel):\n";
                hero.showInventory();

                char choice = inputOption();
                if (choice == '0') continue;

                int itemIndex = choice - '1';
                if (!hero.canUseItem(itemIndex)) {
                    std::cout << "This item can't be used right now.\n";
                    continue;
                }

                hero.useItem(itemIndex);
                std::cout << hero.getName() << " used an item.\n";
                break;
            }
            case '4': {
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
            TurnResult turn = enemy.takeTurn(hero);
            if (!turn.message.empty()) {
                std::cout << turn.message << "\n";
            }
            if (turn.hit.crit) {
                std::cout << enemy.getName() << " lands a critical strike!\n";
            }
            std::cout << enemy.getName() <<" attacks with " << turn.hit.damage << " damage.\n";

            if (turn.hit.healed > 0) std::cout << enemy.getName() << " heals for " << turn.hit.healed << " HP.\n";
            if (turn.hit.dtEnded) std::cout << "Devil Trigger has ended.\n";
        }
    }

    if (hero.isAlive()) {
        std::cout << hero.getName() << " has won!\n";
    } else {
        std::cout << hero.getName() << " lost!\n";
    }
}

static std::unique_ptr<Enemy> createEnemy(const EnemyData& data) {
    if (data.type == "demon") {
        return std::make_unique<Demon>(data.name, data.hp, data.attack,
                                       data.crit, data.defense,
                                       data.flee, data.xp, data.orbs);
    }
    return std::make_unique<Enemy>(data.name, data.hp, data.attack,
                                   data.crit, data.defense,
                                   data.flee, data.xp, data.orbs);
}

static const std::vector<EnemyData>& enemyPool() {
    static std::vector<EnemyData> pool = [] {
        std::vector<EnemyData> data;
        std::string error;
        if (!loadEnemies("data/enemies.txt", data, error)) {
            if (error.empty()) error = "unknown error";
            std::cout << "Could not load enemies: " << error << "\n";
        }
        return data;
    }();
    return pool;
}

static std::unique_ptr<Enemy> createRandomEnemy() {
    const auto& pool = enemyPool();
    if (pool.empty()) return nullptr;

    int total = 0;
    for (const auto& e : pool) total += e.weight;

    int roll = randNumber(1, total);

    for (const auto& e: pool) {
        roll -= e.weight;
        if (roll <= 0) {
            return createEnemy(e);
        }
    }

    return nullptr; // safety net
}

static const std::vector<ItemData>& itemPool() {
    static std::vector<ItemData> pool = [] {
        std::vector<ItemData> data;
        std::string error;
        if (!loadItems("data/items.txt", data, error)) {
            if (error.empty()) error = "unknown error";
            std::cout << "Could not load items: " << error << "\n";
        }
        return data;
    }();
    return pool;
}

struct ShopEntry {
    Item item;
    int quantity;
};

static std::vector<ShopEntry> createShopStock() {
    std::vector<ShopEntry> stock;

    for (const auto& data : itemPool()) {
        stock.push_back({Item(data.name, data.heal, data.crit, data.def, data.price), data.quantity});
    }

    return stock;
}

static std::vector<ShopEntry>& shopStock() {
    static std::vector<ShopEntry> stock = createShopStock();
    return stock;
}

static void resetShop() {
    shopStock() = createShopStock();
}

// menu part
void showMenu() {
    std::cout << "1. New fight\n";
    std::cout << "2. Quit game\n";
    std::cout << "3. Hero status\n";
    std::cout << "4. Inventory\n";
    std::cout << "5. Rest\n";
    std::cout << "6. Shop\n";
}

void showGameOverMenu() {
    std::cout << "You died!\n";
    std::cout << "1. Try again\n";
    std::cout << "2. Quit\n";
}

static std::string stockLabel(int quantity) {
    if (quantity == INFINITE_STOCK) return "";
    if (quantity == 0) return " - SOLD OUT!";
    return " (quantity: " + std::to_string(quantity) + ")";
}

void showShopMenu(const Player& hero) {
    std::cout << "=== SHOP === (Red Orbs: " << hero.getOrbs() << ")\n";
    const auto& stock = shopStock();

    if (stock.empty()) std::cout << "The shop is empty.\n";

    for (int i = 0; i < static_cast<int>(stock.size()); i++) {
        if (stock[i].item.getHealAmount()) {
            std::cout << i + 1 << ". " << stock[i].item.getName() << " (" << stock[i].item.getHealAmount() << " HP) - "
            << stock[i].item.getPrice() << " Red Orbs" << stockLabel(stock[i].quantity) << "\n";
            continue;
        }
        if (stock[i].item.getCritChanceAmount()) {
            std::cout << i + 1 << ". " << stock[i].item.getName() << " (+ " << stock[i].item.getCritChanceAmount() << "% Critical Chance) - "
            << stock[i].item.getPrice() << " Red Orbs" << stockLabel(stock[i].quantity) << "\n";
            continue;
        }
        if (stock[i].item.getDefenseAmount()) {
            std::cout << i + 1 << ". " << stock[i].item.getName() << " (+ " << stock[i].item.getDefenseAmount() << " DEF) - "
            << stock[i].item.getPrice() << " Red Orbs" << stockLabel(stock[i].quantity) << "\n";
        }
    }
    std::cout << "0. Back\n";
}

char inputOption() {
    std::string command;
    std::cout << "> ";
    std::getline(std::cin, command);

    if (command.empty()) return ' ';

    return command[0];
}

static void updateGameOver(char option, GameState& state, Player& hero) {
    switch (option) {
        case '1':
            hero = createHero();
            resetShop();
            state = GameState::MainMenu;
            break;
        case '2':
            state = GameState::Quit;
            break;
        default:
            std::cout << "Invalid input. Try again!\n";
            break;
    }
}

static bool buyItem(Player& hero, const Item& item) {
    if (!hero.spendOrbs(item.getPrice())) {
        std::cout << "Not enough Red Orbs.\n";
        return false;
    }
    hero.addItem(item);
    std::cout << hero.getName() <<" bought a " << item.getName() << ".\n";
    return true;
}

static void updateShop(char option, GameState& state, Player& hero) {
    switch (option) {
        case '0':
            state = GameState::MainMenu;
            break;
        default: {
            auto& stock = shopStock();
            int index = option - '1';

            if (index < 0 || index >= static_cast<int>(stock.size())) {
                std::cout << "Invalid input. Try again!\n";
                break;
            }

            ShopEntry& entry = stock[index];

            if (entry.quantity == 0) {
                std::cout << "Sold out!\n";
                break;
            }

            if (buyItem(hero, entry.item) && entry.quantity != INFINITE_STOCK) entry.quantity--;
            break;
        }
    }
}

void update(char option, GameState& state, Player& hero) {
    if (state == GameState::GameOver) {
        updateGameOver(option, state, hero);
        return;
    }

    if (state == GameState::Shop) {
        updateShop(option, state, hero);
        return;
    }

    switch(option) {
        case '1': {
            if (!hero.isAlive()) {
                std::cout << hero.getName() <<" is dead, can't create a new battle.\n";
                break;
            }

            std::cout << "New adventure starting!\n";

            auto enemy = createRandomEnemy();
            if (!enemy) {
                std::cout << "No enemies available (check data/enemies.txt).\n";
                break;
            }

            battle(hero, *enemy);

            if (hero.endDT() && hero.isAlive()) std::cout << "Devil Trigger fades away.\n";

            if (!hero.isAlive()) {
                state = GameState::GameOver;
            }

            if (!enemy->isAlive()) {
                int xpGained = enemy->getXpReward();
                int levelsGained = hero.gainXP(xpGained);
                hero.addOrbs(enemy->getOrbsReward());
                std::cout << hero.getName() << " gains " << xpGained << " XP and " << enemy->getOrbsReward() << " Red Orbs.\n";
                if (levelsGained > 0) {
                    std::cout << "Level up! " << hero.getName() << " is at level " << hero.getLevel() << "!\n";
                }
            }

            break;
        }
        case '2':
            state = GameState::Quit;
            break;
        case '3':
            hero.showStatus();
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
            std::cout << hero.getName() << " rested, HP fully restored.\n";
            break;
        case '6':
            state = GameState::Shop;
            break;
        default:
            std::cout << "Invalid input. Try again!\n";
            break;
    }
}