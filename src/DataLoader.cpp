#include "../include/DataLoader.h"
#include <fstream>
#include <sstream>
#include <map>
#include <string>
#include <exception>
#include <set>

static const std::set<std::string> enemyFields = {
    "type", "name", "hp", "attack", "crit", "defense", "flee", "xp", "orbs", "weight"
};

static const std::set<std::string> itemFields = {
    "name", "heal", "crit", "def", "price", "quantity"
};

static bool checkKnownFields(const std::map<std::string, std::string>& fields,
                             const std::set<std::string>& allowed,
                             std::string& error) {
    for (const auto& pair : fields) {
        if (allowed.find(pair.first) == allowed.end()) {
            error = "unknown field '" + pair.first + "'";
            return false;
        }
    }
    return true;
}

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

static bool readOptionalInt(const std::map<std::string, std::string>& fields,
                            const std::string& key, int& value, std::string& error) {
    if (fields.count(key) == 0) return true;
    return readInt(fields, key, value, error);
}

bool isValidEnemyType(const std::string& type) {
    return type == "enemy" || type == "demon";
}

static bool parseFields(const std::string& line,
                        std::map<std::string, std::string>& fields,
                        std::string& error) {
    fields.clear();

    std::istringstream ss(line);
    std::string token;

    while (std::getline(ss, token, ';')) {
        auto eq = token.find('=');
        if (eq == std::string::npos) {
            error = "expected key=value, got '" + token + "'";
            return false;
        }

        std::string key = token.substr(0, eq);
        if (fields.find(key) != fields.end()) {
            error = "duplicate field '" + key + "'";
            return false;
        }

        fields[key] = token.substr(eq + 1);
    }

    return true;
}

static std::string linePrefix(const int lineNumber) {
    return "line " + std::to_string(lineNumber) + ": ";
}

static bool nextValidLine(std::ifstream& in, std::string& line, int& lineNumber, char commentChar = '#') {
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        lineNumber++;

        if (line.empty() || line[0] == commentChar) continue;

        return true;
    }
    return false;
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
    while (nextValidLine(in, line, lineNumber)) {
        std::map<std::string, std::string> fields;
        EnemyData data;
        bool ok = parseFields(line, fields, error)
               && checkKnownFields(fields, enemyFields, error)
               && readString(fields, "type", data.type, error)
               && readString(fields, "name", data.name, error)
               && readInt(fields, "hp", data.hp, error)
               && readInt(fields, "attack", data.attack, error)
               && readOptionalInt(fields, "crit", data.crit, error)
               && readInt(fields, "defense", data.defense, error)
               && readOptionalInt(fields, "flee", data.flee, error)
               && readInt(fields, "xp", data.xp, error)
               && readInt(fields, "orbs", data.orbs, error)
               && readInt(fields, "weight", data.weight, error);

        if (!ok) {
            error =  linePrefix(lineNumber) + error;
            return false;
        }
        if (data.hp <= 0) {
            error = linePrefix(lineNumber) + "hp must be positive";
            return false;
        }
        if (data.attack <= 0) {
            error = linePrefix(lineNumber) + "attack must be positive";
            return false;
        }
        if (data.defense < 0) {
            error = linePrefix(lineNumber) + "defense must not be negative";
            return false;
        }
        if (data.xp < 0) {
            error = linePrefix(lineNumber) + "xp must not be negative";
            return false;
        }
        if (data.orbs < 0) {
            error = linePrefix(lineNumber) + "orbs must not be negative";
            return false;
        }
        if (data.weight <= 0) {
            error = linePrefix(lineNumber) + "weight must be positive";
            return false;
        }
        if (!isValidEnemyType(data.type)) {
            error = linePrefix(lineNumber) + "not a valid enemy type";
            return false;
        }

        result.push_back(data);
    }

    out = result;
    return true;
}

bool loadItems(const std::string& path, std::vector<ItemData>& out, std::string &error) {
    error.clear();

    std::ifstream in(path);
    if (!in) {
        error = "cannot open file: " + path;
        return false;
    }

    std::vector<ItemData> result;
    std::string line;
    int lineNumber = 0;
    while (nextValidLine(in, line, lineNumber)) {
        std::map<std::string, std::string> fields;
        ItemData data;
        bool ok = parseFields(line, fields, error)
               && checkKnownFields(fields, itemFields, error)
               && readString(fields, "name", data.name, error)
               && readInt(fields, "price", data.price, error)
               && readInt(fields, "quantity", data.quantity, error)
               && readOptionalInt(fields, "heal", data.heal, error)
               && readOptionalInt(fields, "crit", data.crit, error)
               && readOptionalInt(fields, "def", data.def, error);

        if (!ok) {
            error = linePrefix(lineNumber) + error;
            return false;
        }
        if (data.price <= 0) {
            error = linePrefix(lineNumber) + "price must be positive";
            return false;
        }
        if (data.quantity < INFINITE_STOCK) {
            error = linePrefix(lineNumber) + "quantity must be -1 (unlimited) or 0 or more";
            return false;
        }
        if (data.heal == 0 && data.def == 0 && data.crit == 0) {
            error = linePrefix(lineNumber) + "item has no effects";
            return false;
        }
        if (data.heal < 0) {
            error = linePrefix(lineNumber) + "heal must not be negative";
            return false;
        }
        if (data.crit < 0) {
            error = linePrefix(lineNumber) + "crit must not be negative";
            return false;
        }
        if (data.def < 0) {
            error = linePrefix(lineNumber) + "defense must not be negative";
            return false;
        }

        result.push_back(data);
    }

    out = result;
    return true;
}
