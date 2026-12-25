#include "../include/Player.h"
#include <iostream>
#include <utility>

constexpr int DT_PLAYER_MIN_GAUGE = 50;

int Player::xpForLevelUp() const { return level * 50; }

Player::Player(std::string name_, int hp_, int attackDamage_, int critChance_, int defense_, int fleeChance_)
        : Character(std::move(name_), hp_, attackDamage_, critChance_, defense_, fleeChance_), xp(0), level(1), orbs(0) {}

void Player::showStatus() const {
    Character::showStatus();
    std::cout << "Level: " << level << " | XP: " << xp <<"/"<< getXPForLevelUp() << "\n";
    std::cout << "Red Orbs: " << orbs << "\n";
    std::cout << "Items: " << getItemCount() << "\n";
}

std::string Player::activateDT() {
    if (isDTActive()) {
        stopDT();
        return getName() + "'s Devil Trigger has been deactivated!";
    }
    if (getTriggerGauge() >= DT_PLAYER_MIN_GAUGE) {
        startDT();
        return getName() + "'s Devil Trigger has been activated!";
    }
    return "Devil Trigger needs at least " + std::to_string(DT_PLAYER_MIN_GAUGE) + " DT gauge (you have " + std::to_string(getTriggerGauge()) + ").";
}

void Player::showInventory() const {
    for (int i = 0; i < static_cast<int>(inventory.size()); i++) {
        if (inventory[i].getHealAmount()) {
            std::cout << i + 1 << ". " << inventory[i].getName() << " (" << inventory[i].getHealAmount() << " HP)\n";
            continue;
        }
        if (inventory[i].getCritChanceAmount()) {
            std::cout << i + 1 << ". " << inventory[i].getName() << " (+ " << inventory[i].getCritChanceAmount() << "% Critical Chance)\n";
            continue;
        }
        if (inventory[i].getDefenseAmount()) {
            std::cout << i + 1 << ". " << inventory[i].getName() << " (+ " << inventory[i].getDefenseAmount() << " DEF)\n";
        }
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

    if (inventory[index].getHealAmount()) {
        healHP(inventory[index].getHealAmount());
    }
    if (inventory[index].getDefenseAmount()) {
        increaseDefense(inventory[index].getDefenseAmount());
    }
    if (inventory[index].getCritChanceAmount()) {
        increaseCritChance(inventory[index].getCritChanceAmount());
    }

    inventory.erase(inventory.begin() + index);
    return true;
}

bool Player::canUseItem(int index) const{
    if (index < 0 || index >= static_cast<int>(inventory.size())) {
        return false;
    }

    const Item& item = inventory[index];
    bool healHelps = item.getHealAmount() > 0 && !isFullHP();
    bool critChanceHelps = item.getCritChanceAmount() > 0 && !isCritChanceMaxed();
    bool defenseHelps = item.getDefenseAmount() > 0;

    return healHelps || critChanceHelps || defenseHelps;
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
