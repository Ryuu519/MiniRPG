#include "../include/Demon.h"
#include <iostream>
#include <utility>

Demon::Demon(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_, int xpReward_)
    : Enemy(std::move(name_), hp_, attackDamage_, defense_, fleeChance_, xpReward_) {}

int Demon::takeTurn(Character& target) {
    if (getHP() * 2 < getHPMax()) {
        std::cout << getName() << " is enraged!\n";
        return attack(target, 2.0);
    }

    return attack(target);
}
