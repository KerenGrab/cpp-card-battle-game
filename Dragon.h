#ifndef DRAGON_H
#define DRAGON_H

#include "Enemy.h"

/*
Dragon - Concrete enemy class
Stats: 75 HP, 10 damage
Blocks different suits based on character type (via polymorphism)    */
class Dragon : public Enemy {
public:
    Dragon();
    ~Dragon();

    char getBlockedSuit(const Character* character) const override;
};

#endif // DRAGON_H