#pragma once
#include "AttackResult.h"
#include <string>

struct TurnResult {
    AttackResult hit;
    std::string message;
};
