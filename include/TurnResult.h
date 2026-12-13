#pragma once
#include <string>

struct TurnResult {
    int damage = 0;
    bool crit = false;
    std::string message;
};
