#include "../include/Character.h"
#include "../include/Utils.h"
#include <iostream>
#include <utility>

constexpr double ARMOR_K = 50.0;

void Character::limitHP() {
    if (hp < 0) hp = 0;
    if (hp > hpMax) hp = hpMax;
}

void Character::limitFleeChance() {
    if (fleeChance < 0) fleeChance = 0;
    if (fleeChance > 100) fleeChance = 100;
}

Character::Character(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_)
    : name(std::move(name_)), hp(hp_), hpMax(hp_), attackDamage(attackDamage_), defense(defense_), fleeChance(fleeChance_) {}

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

void Character::showStatus() const{
    std::cout << name << " | HP: " << hp
              << " | Attack Damage: " << attackDamage
              << " | Defense: " << defense
              << " | Flee Chance: " << fleeChance << "%" << "\n";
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

int Character::attack(Character& target, double multiplier) const {
    int rawDamage = static_cast<int>(attackDamage * multiplier);
    return target.takesDamage(rawDamage);
}

bool Character::flee() const {
    return randNumber(1, 100) <= fleeChance;
}