#include "../include/DataLoader.h"
#include <fstream>
#include <sstream>
#include <map>

static bool readString(const std::map<std::string, std::string>& fields,
                       const std::string& key, std::string& value) {
    auto it = fields.find(key);
    if (it == fields.end()) return false;
    if (it->second.find_first_not_of(" \t\r\n") == std::string::npos) return false;

    value = it->second;
    return true;
}

static bool readInt(const std::map<std::string, std::string>& fields,
                    const std::string& key, int& value) {
    auto it = fields.find(key);
    if (it == fields.end()) return false;

    try {
        size_t pos = 0;
        int parsed = std::stoi(it->second, &pos);

        if (pos != it->second.size()) return false;

        value = parsed;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool isValidEnemyType(const std::string& type) {
    return type == "enemy" || type == "demon";
}

bool loadEnemies(const std::string& path, std::vector<EnemyData>& out) {
    std::ifstream in(path);
    if (!in) return false;

    std::vector<EnemyData> result;
    std::string line;

    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::map<std::string, std::string> fields;
        std::istringstream ss(line);
        std::string token;

        while (std::getline(ss, token, ';')) {
            auto eq = token.find('=');
            if (eq == std::string::npos) return false;
            fields[token.substr(0, eq)] = token.substr(eq + 1);
        }

        EnemyData data;
        bool ok = readString(fields, "type", data.type)
               && readString(fields, "name", data.name)
               && readInt(fields, "hp", data.hp)
               && readInt(fields, "attack", data.attack)
               && readInt(fields, "crit", data.crit)
               && readInt(fields, "defense", data.defense)
               && readInt(fields, "flee", data.flee)
               && readInt(fields, "xp", data.xp)
               && readInt(fields, "orbs", data.orbs);

        if (!ok) return false;
        if (data.hp <= 0 || data.attack < 0 || data.defense < 0
            || data.xp < 0 || data.orbs < 0 || !isValidEnemyType(data.type)) return false;

        result.push_back(data);
    }

    out = result;
    return true;
}
