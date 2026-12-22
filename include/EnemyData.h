#pragma once
#include <string>

struct EnemyData {
    std::string type;
    std::string name;
    int hp = 0, attack = 0, defense = 0, xp = 0, orbs = 0, weight = 0;
    int crit = 0, flee = 0;
};