#ifndef TROLL_H
#define TROLL_H

#include "Enemy.h"

/*
Troll - Concrete enemy class
Stats: 100 HP, 5 damage
Blocks different suits based on character type (via polymorphism)    */
class Troll : public Enemy {
public:
    Troll();
    ~Troll();

    char getBlockedSuit(const Character* character) const override;
};

#endif // TROLL_H