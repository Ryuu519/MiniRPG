#include "../include/Character.h"
#include "../include/Utils.h"
#include <iostream>
#include <utility>

constexpr double ARMOR_K = 50.0;
constexpr int MAX_FLEE_CHANCE = 75;
constexpr int MAX_CRIT_CHANCE = 100;

void Character::limitHP() {
    if (hp < 0) hp = 0;
    if (hp > hpMax) hp = hpMax;
}

void Character::limitCritChance() {
    if (critChance < 0) critChance = 0;
    if (critChance > MAX_CRIT_CHANCE) critChance = MAX_CRIT_CHANCE;
}

void Character::limitFleeChance() {
    if (fleeChance < 0) fleeChance = 0;
    if (fleeChance > MAX_FLEE_CHANCE) fleeChance = MAX_FLEE_CHANCE;
}

bool Character::crit() const {
    return randNumber(1, 100) <= critChance;
}

Character::Character(std::string name_, int hp_, int attackDamage_, int critChance_, int defense_, int fleeChance_)
    : name(std::move(name_)), hp(hp_), hpMax(hp_), attackDamage(attackDamage_), critChance(critChance_), defense(defense_), fleeChance(fleeChance_) {
    limitHP();
    limitCritChance();
    limitFleeChance();
}

void Character::increaseStats(int hpBonus, int attackBonus, int fleeBonus) {
    hpMax += hpBonus;
    hp += hpBonus;
    attackDamage += attackBonus;
    fleeChance += fleeBonus;
    limitHP();
    limitFleeChance();
}

void Character::increaseDefense(int defBonus) {
    defense += defBonus;
}

void Character::increaseCritChance(int critChanceBonus) {
    critChance += critChanceBonus;
    limitCritChance();
}

void Character::showStatus() const{
    std::cout << name << " | HP: " << hp
              << " | Attack Damage: " << attackDamage
              << " | Critical Chance: " << critChance << "%"
              << " | Defense: " << defense
              << " | Flee Chance: " << fleeChance << "%\n";
}

bool Character::isAlive() const {
    return hp > 0;
}

bool Character::isFullHP() const {
    return hp == hpMax;
}

void Character::healHP(int amount) {
    hp += amount;
    limitHP();
}

int Character::takesDamage(int rawDamage) {
    double reduction = defense / (defense + ARMOR_K);
    int finalDamage = static_cast<int>(rawDamage * (1.0 - reduction));

    if (finalDamage < 1) finalDamage = 1;
    hp -= finalDamage;
    limitHP();

    return finalDamage;
}

AttackResult Character::attack(Character& target, double multiplier) const {
    AttackResult result;
    result.crit = crit();

    double critBonus = result.crit ? 1.0 : 0.0;
    int rawDamage = static_cast<int>(attackDamage * (multiplier + critBonus));

    result.damage = target.takesDamage(rawDamage);
    return result;
}

bool Character::isCritChanceMaxed() const {
    return critChance >= MAX_CRIT_CHANCE;
}

bool Character::flee() const {
    return randNumber(1, 100) <= fleeChance;
}