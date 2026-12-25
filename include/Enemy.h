#pragma once
#include "Character.h"
#include "TurnResult.h"

class Enemy : public Character {
private:
    int xpReward;
    int orbsReward;

protected:
    std::string tryActivateDT();

public:
    Enemy(std::string name_, int hp_, int attackDamage_, int critChance_, int defense_, int fleeChance_, int xpReward_, int orbsReward_);

    void showStatus() const override;

    virtual TurnResult takeTurn(Character& target);

    int getXpReward() const { return xpReward; }
    int getOrbsReward() const { return orbsReward; }
};
