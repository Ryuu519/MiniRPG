#include "../include/Enemy.h"
#include <iostream>
#include <utility>

std::string Enemy::tryActivateDT() {
        const bool dtStatusBefore = isDTActive();
        std::string message = getName() + "'s " + activateDT();
        if (dtStatusBefore != isDTActive()) return message;
        return "";
}

Enemy::Enemy(std::string name_, int hp_, int attackDamage_, int critChance_, int defense_, int fleeChance_, int xpReward_, int orbsReward_)
        : Character(std::move(name_), hp_, attackDamage_, critChance_, defense_, fleeChance_), xpReward(xpReward_), orbsReward(orbsReward_) {}

void Enemy::showStatus() const {
        Character::showStatus();
        std::cout << "Reward: " << xpReward << " XP"
                  << " | " << orbsReward <<" Red Orbs\n";
}

TurnResult Enemy::takeTurn(Character& target) {
        TurnResult result;
        result.message = tryActivateDT();
        result.hit = attack(target);
        return result;
}
