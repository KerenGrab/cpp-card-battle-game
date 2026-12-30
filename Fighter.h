#ifndef FIGHTER_H
#define FIGHTER_H

#include "Character.h"

/*
Fighter - Concrete character class
Stats: 60 HP, 6 cards max in hand
Blocked suits by enemies:
- Troll blocks: Heart (H)
- Ghost blocks: Club/Spade (X)
- Dragon blocks: Diamond (D)        */
class Fighter : public Character {
public:
    Fighter();
    ~Fighter();

    char getBlockedByTroll() const override;
    char getBlockedByGhost() const override;
    char getBlockedByDragon() const override;
};

#endif // FIGHTER_H