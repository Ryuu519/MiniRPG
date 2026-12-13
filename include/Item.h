#pragma once
#include <string>

class Item {
private:
    std::string name;
    int healAmount;
    int defenseAmount;
    int price;

public:
    Item(std::string name_, int healAmount_, int defenseAmount_, int price_);

    const std::string& getName() const { return name; }
    int getHealAmount() const { return healAmount; }
    int getDefenseAmount() const { return defenseAmount; }
    int getPrice() const { return price; }
};