#include "../include/Enemy.h"
#include <iostream>
#include <utility>

Enemy::Enemy(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_, int xpReward_)
        : Character(std::move(name_), hp_, attackDamage_, defense_, fleeChance_), xpReward(xpReward_) {}

void Enemy::showStatus() const {
        Character::showStatus();
        std::cout << "Reward: " << xpReward << " XP\n";
}

int Enemy::takeTurn(Character& target) {
        return attack(target);
}
