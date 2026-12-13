#pragma once
#include <string>

class Item {
private:
    std::string name;
    int healAmount;
    int critChanceAmount;
    int defenseAmount;
    int price;

public:
    Item(std::string name_, int healAmount_, int critChanceAmount_, int defenseAmount_, int price_);

    const std::string& getName() const { return name; }
    int getHealAmount() const { return healAmount; }
    int getCritChanceAmount() const { return critChanceAmount; }
    int getDefenseAmount() const { return defenseAmount; }
    int getPrice() const { return price; }
};