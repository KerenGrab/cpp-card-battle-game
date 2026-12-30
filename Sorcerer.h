#ifndef SORCERER_H
#define SORCERER_H

#include "Character.h"

/*
Sorcerer - Concrete character class
Stats: 40 HP, 8 cards max in hand
Blocked suits by enemies:
- Troll blocks: Diamond (D)
 - Ghost blocks: Heart (H)
- Dragon blocks: Club/Spade (X)    */
class Sorcerer : public Character {
public:
    Sorcerer();
    ~Sorcerer();

    char getBlockedByTroll() const override;
    char getBlockedByGhost() const override;
    char getBlockedByDragon() const override;
};

#endif // SORCERER_H