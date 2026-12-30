#include "Ghost.h"

Ghost::Ghost() : Enemy(50, 15) {}

Ghost::~Ghost() {}

char Ghost::getBlockedSuit(const Character* character) const {
    return character->getBlockedByGhost();
}