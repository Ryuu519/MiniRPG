#pragma once
#include <string>
#include <vector>
#include "EnemyData.h"

bool isValidEnemyType(const std::string& type);
bool loadEnemies(const std::string& path, std::vector<EnemyData>& out, std::string& error);