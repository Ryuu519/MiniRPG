#pragma once
#include <string>

constexpr int INFINITE_STOCK = -1;

struct ItemData {
    std::string name;
    int heal = 0, crit = 0, def = 0;
    int price = 0;
    int quantity = 0;
};