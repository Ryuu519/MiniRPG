#include "../include/Item.h"
#include <utility>

Item::Item(std::string name_, int healAmount_,int defeneseAmount_ , int price_)
    : name(std::move(name_)), healAmount(healAmount_), defenseAmount(defeneseAmount_), price(price_) {}
