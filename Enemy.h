#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"

/*
Enemy - Abstract base class for enemies
Each enemy has health, max health, and damage.
Subclasses: Troll, Ghost, Dragon
Uses double dispatch pattern for determining blocked suit:
Enemy calls the appropriate method on Character to get blocked suit.    */
class Enemy {
protected:
    int health;
    int maxHealth;
    int damage;

public:
    Enemy(int hp, int dmg);
    virtual ~Enemy();

    virtual char getBlockedSuit(const Character* character) const = 0;

    int getHealth() const;
    int getMaxHealth() const;
    int getDamage() const;

    void takeDamage(int amount);
    bool isAlive() const;
};

#endif // ENEMY_H