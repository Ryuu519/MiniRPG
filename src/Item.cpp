#include "../include/Item.h"
#include <utility>

Item::Item(std::string name_, int healAmount_, int critChanceAmount_, int defenseAmount_ , int price_)
    : name(std::move(name_)), healAmount(healAmount_), critChanceAmount(critChanceAmount_), defenseAmount(defenseAmount_), price(price_) {}
