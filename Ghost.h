#ifndef GHOST_H
#define GHOST_H

#include "Enemy.h"

/*
Ghost - Concrete enemy class
Stats: 50 HP, 15 damage
Blocks different suits based on character type (via polymorphism)  */
class Ghost : public Enemy {
public:
    Ghost();
    ~Ghost();

    char getBlockedSuit(const Character* character) const override;
};

#endif // GHOST_H