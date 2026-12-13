#pragma once
#include <string>

class Character {
private:
    std::string name;

    int hp;
    int hpMax;

    void limitHP();

    int attackDamage;
    int defense;
    int fleeChance;

    void limitFleeChance();

protected:
    void increaseStats(int hpBonus, int attackBonus, int fleeBonus);
    void increaseDefense(int defBonus);

public:
    Character(std::string name_, int hp_, int attackDamage_, int defense_, int fleeChance_);
    virtual ~Character() = default;

    virtual void showStatus() const;

    bool isAlive() const;
    bool isFullHP() const;
    void healHP(int amount);

    int takesDamage(int rawDamage);
    int attack(Character& target, double multiplier = 1.0) const;

    bool flee() const;

    const std::string& getName() const { return name; }
    int getAttackDamage() const { return attackDamage; }
    int getDefense() const { return defense; }
    int getFleeChance() const { return fleeChance; }
    int getHPMax() const { return hpMax; }
    int getHP() const { return hp; }
};