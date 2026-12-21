#pragma once
#include <string>
#include <vector>
#include "EnemyData.h"
#include "ItemData.h"

bool isValidEnemyType(const std::string& type);
bool loadEnemies(const std::string& path, std::vector<EnemyData>& out, std::string& error);
bool loadItems(const std::string& path, std::vector<ItemData>& out, std::string &error);
