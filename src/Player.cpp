#include "../include/Player.h"
#include <iostream>
#include <utility>

int Player::xpForLevelUp() const { return level * 50; }

Player::Player(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_)
        : Character(std::move(name_), hp_, attackDamage_, defense_, fleeChance_), xp(0), level(1), orbs(0) {}

void Player::showStatus() const {
    Character::showStatus();
    std::cout << "Level: " << level << " | XP: " << xp <<"/"<< getXPForLevelUp() << "\n";
    std::cout << "Red Orbs: " << orbs << "\n";
    std::cout << "Potions: " << getItemCount() << "\n";
}

void Player::showInventory() const {
    for (int i = 0; i < static_cast<int>(inventory.size()); i++) {
        std::cout << i+1 << ". " << inventory[i].getName() << " (" << inventory[i].getHealAmount() << " HP)" << "\n";
    }
}

void Player::addItem(const Item& item) {
    inventory.push_back(item);
}

bool Player::hasItems() const {
    return !inventory.empty();
}

bool Player::useItem(int index) {
    if (index < 0 || index >= static_cast<int>(inventory.size())) {
        return false;
    }

    int amount = inventory[index].getHealAmount();
    inventory.erase(inventory.begin() + index);
    healHP(amount);
    return true;
}

int Player::gainXP(int amount) {
    xp += amount;
    int levelsGained = 0;

    while (xp >= xpForLevelUp()) {
        xp -= xpForLevelUp();
        level++;
        levelsGained++;
        increaseStats(10, 3, 2);
    }

    return levelsGained;
}

void Player::addOrbs(int amount) {
    if (amount > 0) orbs += amount;
}

bool Player::spendOrbs(int amount) {
    if (orbs < amount || amount <= 0) return false;

    orbs -= amount;
    return true;
}
