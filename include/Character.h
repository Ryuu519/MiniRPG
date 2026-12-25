#pragma once
#include "AttackResult.h"
#include <string>

class Character {
private:
    std::string name;

    int hp;
    int hpMax;

    void limitHP();

    int attackDamage;
    int triggerGauge;
    bool statusDT;

    void limitTriggerGauge();

    int critChance;
    int defense;
    int fleeChance;

    void limitCritChance();
    void limitFleeChance();

    bool crit() const;

    void useDTGauge();

protected:
    void increaseStats(int hpBonus, int attackBonus, int fleeBonus);
    void increaseTrigger(int triggerBonus);
    void increaseDefense(int defBonus);
    void increaseCritChance(int critChanceBonus);

    void startDT();
    void stopDT();

public:
    Character(std::string name_, int hp_, int attackDamage_, int critChance_, int defense_, int fleeChance_);
    virtual ~Character() = default;

    virtual void showStatus() const;
    virtual std::string activateDT();

    bool isDTActive() const;
    bool endDT();

    bool isAlive() const;
    bool isFullHP() const;
    void healHP(int amount);

    int takesDamage(int rawDamage);
    AttackResult attack(Character& target, double multiplier = 1.0);

    bool isCritChanceMaxed() const;

    bool flee() const;

    const std::string& getName() const { return name; }
    int getAttackDamage() const { return attackDamage; }
    int getCritChance() const { return critChance; }
    int getDefense() const { return defense; }
    int getFleeChance() const { return fleeChance; }
    int getHPMax() const { return hpMax; }
    int getHP() const { return hp; }
    int getTriggerGauge() const { return triggerGauge; }
};