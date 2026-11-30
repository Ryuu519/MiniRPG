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

    std::vector<Item> inventory;

public:
    Character(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_)
        : name(name_), hp(hp_), hpMax(hp_), attackDamage(attackDamage_), defense(defense_), fleeChance(fleeChance_) {}

    // methods
    void showStatus() const{
        std::cout << name << " | HP: " << hp << " | Attack Damage: " << attackDamage << " | Defense: " << defense <<
        " | Flee Chance: " << fleeChance << "%" << " | Potions: " << inventory.size() <<"\n";
    }

    void showInventory() const {
        for (int i = 0; i < static_cast<int>(inventory.size()); i++) {
            std::cout << i+1 << ". " << inventory[i].getName() << " (" << inventory[i].getHealAmount() << " HP)" << "\n";
        }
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
};

void showMenu() {
    std::cout << "1. New game\n";
    std::cout << "2. Quit game\n";
    std::cout << "3. Hero status\n";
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

void battle(Character& hero, Character& enemy) {
    std::cout << "\nA " << enemy.getName() << " has appeared!\n";

    while (hero.isAlive() && enemy.isAlive()) {
        hero.showStatus();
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

void update(char option, bool& isRunning, Character& hero) {
    switch(option) {
        case '1': {
            if (!hero.isAlive()) {
                std::cout << hero.getName() <<" is dead, can't create a new battle.\n";
                break;
            }

            std::cout << "New adventure starting!\n";

            Character goblin("Goblin", 40, 8, 10, 20);
            battle(hero, goblin);
            break;
        }
        case '2':
            isRunning = false;
            break;
        case '3':
            hero.showStatus();
            break;
        default:
            std::cout << "Invalid input. Try again!\n";
            break;
    }
}

int main () {
    bool isRunning = true;

    Character hero("Ryuu", 100, 15, 5, 10);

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