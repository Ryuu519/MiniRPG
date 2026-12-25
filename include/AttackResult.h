#pragma once

struct AttackResult {
    int damage = 0;
    bool crit = false;
    int healed = 0;
    bool dtEnded = false;
};