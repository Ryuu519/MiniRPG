#pragma once
#include <string>

class Item {
private:
    std::string name;
    int healAmount;

public:
    Item(std::string name_, int healAmount_);

    const std::string& getName() const { return name; }
    int getHealAmount() const { return healAmount; }
};