#include "../include/Item.h"
#include <utility>

Item::Item(std::string name_, int healAmount_)
    : name(std::move(name_)), healAmount(healAmount_) {}
