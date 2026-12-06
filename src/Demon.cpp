#include "../include/Demon.h"
#include <utility>

Demon::Demon(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_, int xpReward_, int orbsReward_)
    : Enemy(std::move(name_), hp_, attackDamage_, defense_, fleeChance_, xpReward_, orbsReward_) {}

TurnResult Demon::takeTurn(Character& target) {
    TurnResult result;

    if (getHP() * 2 < getHPMax()) {
        result.message = getName() + " is enraged!";
        result.damage = attack(target, 2.0);
    } else {
        result.damage = attack(target);
    }

    return result;
}
