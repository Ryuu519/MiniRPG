#include "../include/Character.h"
#include "../include/Utils.h"
#include <iostream>
#include <utility>

constexpr double ARMOR_K = 50.0;
constexpr int MAX_FLEE_CHANCE = 75;
constexpr int MAX_CRIT_CHANCE = 100;
constexpr int MAX_TRIGGER_GAUGE = 100;

constexpr double DT_GAUGE_GAIN_RATIO = 0.30;
constexpr double DT_HEAL_RATIO = 0.25;
constexpr double DT_DAMAGE_BONUS = 0.5;
constexpr int DT_GAUGE_COST_PER_ATTACK = 10;
constexpr int DT_ENEMY_MIN_GAUGE = 10;

void Character::limitHP() {
    if (hp < 0) hp = 0;
    if (hp > hpMax) hp = hpMax;
}

void Character::limitTriggerGauge() {
    if (triggerGauge < 0) triggerGauge = 0;
    if (triggerGauge > MAX_TRIGGER_GAUGE) triggerGauge = MAX_TRIGGER_GAUGE;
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

void Character::useDTGauge() {
    triggerGauge -= DT_GAUGE_COST_PER_ATTACK;
    limitTriggerGauge();

    if (triggerGauge == 0) statusDT = false;
}

Character::Character(std::string name_, int hp_, int attackDamage_, int critChance_, int defense_, int fleeChance_)
    : name(std::move(name_)), hp(hp_), hpMax(hp_), attackDamage(attackDamage_), triggerGauge(0), statusDT(false), critChance(critChance_), defense(defense_), fleeChance(fleeChance_) {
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

void Character::increaseTrigger(int triggerBonus) {
    triggerGauge += triggerBonus;
    limitTriggerGauge();
}

void Character::increaseDefense(int defBonus) {
    defense += defBonus;
}

void Character::increaseCritChance(int critChanceBonus) {
    critChance += critChanceBonus;
    limitCritChance();
}

void Character::startDT() {
    statusDT = true;
}

void Character::stopDT() {
    statusDT = false;
}

void Character::showStatus() const{
    std::string dtStatus;
    if (statusDT) dtStatus = "active";
    else dtStatus = "inactive";

    std::cout << name << " | HP: " << hp
              << " | Attack Damage: " << attackDamage
              << " | Critical Chance: " << critChance << "%"
              << " | Defense: " << defense
              << " | Flee Chance: " << fleeChance << "%"
              << " | DT Gauge: " << triggerGauge << "/" << MAX_TRIGGER_GAUGE << "\n"
              << "Devil Trigger: " << dtStatus << "\n";
}

std::string Character::activateDT() {
    if (isDTActive()) return "Devil Trigger is already active.";
    if (hp * 3 < hpMax && triggerGauge >= DT_ENEMY_MIN_GAUGE) {
        statusDT = true;
        return "Devil Trigger has been activated!";
    }
    return "Devil Trigger cannot be activated right now.";
}

bool Character::isDTActive() const {
    return statusDT;
}

bool Character::endDT() {
    if (!isDTActive()) return false;
    statusDT = false;
    return true;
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

int Character::takesDamage(const int rawDamage) {
    const double reduction = defense / (defense + ARMOR_K);
    int finalDamage = static_cast<int>(rawDamage * (1.0 - reduction));

    if (finalDamage < 1) finalDamage = 1;
    hp -= finalDamage;
    limitHP();

    if (!isDTActive()) increaseTrigger(static_cast<int>(finalDamage * DT_GAUGE_GAIN_RATIO));

    return finalDamage;
}

AttackResult Character::attack(Character& target, const double multiplier) {
    AttackResult result;
    result.crit = crit();

    const double DTBonus = isDTActive() ? DT_DAMAGE_BONUS : 0.0;
    const double critBonus = result.crit ? 1.0 : 0.0;
    const int rawDamage = static_cast<int>(attackDamage * (multiplier + DTBonus + critBonus));

    result.damage = target.takesDamage(rawDamage);

    if (!isDTActive()) {
        increaseTrigger(static_cast<int>(result.damage * DT_GAUGE_GAIN_RATIO));
    } else {
        const int initialHP = hp;
        healHP(static_cast<int>(result.damage * DT_HEAL_RATIO));
        result.healed = hp - initialHP;
        useDTGauge();

        if (!isDTActive()) result.dtEnded = true;
    }

    return result;
}

bool Character::isCritChanceMaxed() const {
    return critChance >= MAX_CRIT_CHANCE;
}

bool Character::flee() const {
    return randNumber(1, 100) <= fleeChance;
}