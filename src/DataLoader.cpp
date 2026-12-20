#include "../include/DataLoader.h"
#include <fstream>
#include <sstream>
#include <map>
#include <string>
#include <exception>

static bool readString(const std::map<std::string, std::string>& fields,
                       const std::string& key, std::string& value, std::string& error) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        error = "missing field '" + key + "'";
        return false;
    }

    if (it->second.find_first_not_of(" \t\r\n") == std::string::npos) {
        error = "empty value for '" + key + "'";
        return false;
    }

    value = it->second;
    return true;
}

static bool readInt(const std::map<std::string, std::string>& fields,
                    const std::string& key, int& value, std::string& error) {
    auto it = fields.find(key);
    if (it == fields.end()) {
        error = "missing field '" + key + "'";
        return false;
    }

    try {
        size_t pos = 0;
        int parsed = std::stoi(it->second, &pos);

        if (pos != it->second.size()) {
            error = "invalid number for '" + key + "': " + it->second;
            return false;
        }

        value = parsed;
        return true;
    } catch (const std::exception&) {
        error = "invalid number for '" + key + "': " + it->second;
        return false;
    }
}

bool isValidEnemyType(const std::string& type) {
    return type == "enemy" || type == "demon";
}

bool loadEnemies(const std::string& path, std::vector<EnemyData>& out, std::string& error) {
    error.clear();

    std::ifstream in(path);
    if (!in) {
        error = "cannot open file: " + path;
        return false;
    }

    std::vector<EnemyData> result;
    std::string line;

    int lineNumber = 0;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();

        lineNumber++;

        if (line.empty() || line[0] == '#') continue;

        const std::string where = "line " + std::to_string(lineNumber) + ": ";

        std::map<std::string, std::string> fields;
        std::istringstream ss(line);
        std::string token;

        while (std::getline(ss, token, ';')) {
            auto eq = token.find('=');
            if (eq == std::string::npos) {
                error = where + "expected key=value, got '" + token + "'";
                return false;
            }
            fields[token.substr(0, eq)] = token.substr(eq + 1);
        }

        EnemyData data;
        bool ok = readString(fields, "type", data.type, error)
               && readString(fields, "name", data.name, error)
               && readInt(fields, "hp", data.hp, error)
               && readInt(fields, "attack", data.attack, error)
               && readInt(fields, "crit", data.crit, error)
               && readInt(fields, "defense", data.defense, error)
               && readInt(fields, "flee", data.flee, error)
               && readInt(fields, "xp", data.xp, error)
               && readInt(fields, "orbs", data.orbs, error)
               && readInt(fields, "weight", data.weight, error);

        if (!ok) {
            error =  where + error;
            return false;
        }

        if (data.hp <= 0) {
            error = where + "hp must be positive";
            return false;
        }
        if (data.attack <= 0) {
            error = where + "attack must be positive";
            return false;
        }
        if (data.defense < 0) {
            error = where + "defense must not be negative";
            return false;
        }
        if (data.xp < 0) {
            error = where + "xp must not be negative";
            return false;
        }
        if (data.orbs < 0) {
            error = where + "orbs must not be negative";
            return false;
        }
        if (data.weight <= 0) {
            error = where + "weight must be positive";
            return false;
        }
        if (!isValidEnemyType(data.type)) {
            error = where + "not a valid enemy type";
            return false;
        }

        result.push_back(data);
    }

    out = result;
    return true;
}
