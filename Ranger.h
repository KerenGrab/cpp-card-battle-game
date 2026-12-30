#ifndef RANGER_H
#define RANGER_H

#include "Character.h"

/*
Ranger - Concrete character class
Stats: 50 HP, 7 cards max in hand
Blocked suits by enemies:
- Troll blocks: Club/Spade (X)
- Ghost blocks: Diamond (D)
- Dragon blocks: Heart (H)     */
class Ranger : public Character {
public:
    Ranger();
    ~Ranger();

    char getBlockedByTroll() const override;
    char getBlockedByGhost() const override;
    char getBlockedByDragon() const override;
};

#endif // RANGER_H