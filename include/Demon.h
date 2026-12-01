#pragma once
#include "Enemy.h"

class Demon : public Enemy {
private:

public:
    Demon(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_, int xpReward_);

    int takeTurn(Character &target) override;
};