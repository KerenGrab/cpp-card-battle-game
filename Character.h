#ifndef CHARACTER_H
#define CHARACTER_H

#include <iostream>

/*
Character - Abstract base class for player characters
Each character has health, max health, and max hand size.
Subclasses: Fighter, Sorcerer, Ranger
Uses polymorphism for determining which suit is blocked by each enemy type.
This avoids type checking during gameplay as required by the assignment.         */
class Character {
protected:
    int health;
    int maxHealth;
    int maxHandSize;

public:
    Character(int hp, int handSize);
    virtual ~Character();

    virtual char getBlockedByTroll() const = 0;
    virtual char getBlockedByGhost() const = 0;
    virtual char getBlockedByDragon() const = 0;

    int getHealth() const;
    int getMaxHealth() const;
    int getMaxHandSize() const;

    void takeDamage(int amount);
    void heal(int amount);
    bool isAlive() const;
};

#endif // CHARACTER_H