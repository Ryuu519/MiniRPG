#pragma once
#include <vector>
#include "Character.h"
#include "Item.h"

class Player : public Character {
private:
    std::vector<Item> inventory;

    int xp;
    int level;
    int orbs;

    int xpForLevelUp() const;

public:
    Player(std::string name_, int hp_, int attackDamage_, int critChance_, int defense_, int fleeChance_);

    void showStatus() const override;

    std::string activateDT() override;

    void showInventory() const;
    void addItem(const Item& item);
    bool hasItems() const;
    bool useItem(int index);
    bool canUseItem(int index) const;

    int gainXP(int amount);

    void addOrbs(int amount);
    bool spendOrbs(int amount);

    int getItemCount() const { return static_cast<int>(inventory.size()); }
    int getLevel() const { return level; }
    int getXP() const { return xp; }
    int getXPForLevelUp() const { return xpForLevelUp(); }
    int getOrbs() const { return orbs; }
};
