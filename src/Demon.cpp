#include "../include/Demon.h"
#include <utility>

Demon::Demon(std::string name_, int hp_, int attackDamage_, int critChance_, int defense_, int fleeChance_, int xpReward_, int orbsReward_)
    : Enemy(std::move(name_), hp_, attackDamage_, critChance_, defense_, fleeChance_, xpReward_, orbsReward_) {}

TurnResult Demon::takeTurn(Character& target) {
    TurnResult result;
    result.message = tryActivateDT();

    if (getHP() * 2 < getHPMax()) {
        if (result.message.empty()) {
            result.message = getName() + " is enraged! The damage is doubled.";
        } else {
            result.message += "\n" + getName() + " is enraged! The damage is doubled.";
        }
        result.hit = attack(target, 2.0);
    } else {
        result.hit = attack(target);
    }

    return result;
}
