#include <iostream>
#include <string>
#include <random>
#include <vector>

int randNumber(int min, int max) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

constexpr double ARMOR_K = 50.0;

class Item {
private:
    std::string name;
    int healAmount;

public:
    Item(std::string name_, int healAmount_)
        : name(name_), healAmount(healAmount_) {}

    const std::string& getName() const { return name; }
    int getHealAmount() const { return healAmount; }
};

class Character {
private:
    std::string name;

    int hp;
    int hpMax;

    void limitHP() {
        if (hp < 0) hp = 0;
        if (hp > hpMax) hp = hpMax;
    }

    int attackDamage;
    int defense;
    int fleeChance;

protected:
    void increaseStats(int hpBonus, int attackBonus) {
        hpMax += hpBonus;
        hp += hpBonus;
        attackDamage += attackBonus;
    }

public:
    Character(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_)
        : name(name_), hp(hp_), hpMax(hp_), attackDamage(attackDamage_), defense(defense_), fleeChance(fleeChance_) {}

    // methods
    void showStatus() const{
        std::cout << name << " | HP: " << hp << " | Attack Damage: " << attackDamage << " | Defense: " << defense <<
        " | Flee Chance: " << fleeChance << "%" << "\n";
    }

    bool isAlive() const {
        return hp > 0;
    }

    int takesDamage(int rawDamage) {
        double reduction = defense / (defense + ARMOR_K);
        int finalDamage = static_cast<int>(rawDamage * (1.0 - reduction));

        if (finalDamage < 1) finalDamage = 1;
        hp -= finalDamage;
        limitHP();

        return finalDamage;
    }

    void healHP(int amount) {
        hp += amount;
        limitHP();
    }

    int attack(Character& target) const {
        int rawDamage = randNumber(attackDamage - 3, attackDamage + 3);
        return target.takesDamage(rawDamage);
    }

    bool isFullHP() const {
        return hp == hpMax;
    }

    bool flee() const {
        return randNumber(1, 100) <= fleeChance;
    }

    const std::string& getName() const { return name; }
    int getAttackDamage() const { return attackDamage; }
    int getDefense() const { return defense; }
    int getFleeChance() const { return fleeChance; }
    int getHPMax() const { return hpMax; }
};

class Player : public Character {
private:
    std::vector<Item> inventory;

    int xp;
    int level;

    int xpForLevelUp() const { return level * 50; }

public:
    Player(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_)
        : Character(name_, hp_, attackDamage_, defense_, fleeChance_), xp(0), level(1) {}

    // todo show-status for player

    void showInventory() const {
        for (int i = 0; i < static_cast<int>(inventory.size()); i++) {
            std::cout << i+1 << ". " << inventory[i].getName() << " (" << inventory[i].getHealAmount() << " HP)" << "\n";
        }
    }

    void addItem(const Item& item) {
        inventory.push_back(item);
    }

    bool hasItems() const {
        return !inventory.empty();
    }

    bool useItem(int index) {
        if (index < 0 || index >= static_cast<int>(inventory.size())) {
            return false;
        }

        int amount = inventory[index].getHealAmount();
        inventory.erase(inventory.begin() + index);
        healHP(amount);
        return true;
    }

    int gainXP(int amount) {
        xp += amount;
        int levelsGained = 0;

        while (xp >= xpForLevelUp()) {
            xp -= xpForLevelUp();
            level++;
            levelsGained++;
            increaseStats(10, 3);
        }

        return levelsGained;
    }

    int getItemCount() const { return static_cast<int>(inventory.size()); }
    int getLevel() const { return level; }
    int getXP() const { return xp; }
    int getXPForLevelUp() const { return xpForLevelUp(); }
};

class Enemy : public Character {
private:
    int xpReward;

public:
    Enemy(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_, int xpReward_)
        : Character(name_, hp_, attackDamage_, defense_, fleeChance_), xpReward(xpReward_) {}

    int getXpReward() const { return xpReward; }
};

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
    std::cout << "\nA " << enemy.getName() << " has appeared!\n";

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