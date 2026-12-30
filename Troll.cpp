#include "Troll.h"

Troll::Troll() : Enemy(100, 5) {}

Troll::~Troll() {}

char Troll::getBlockedSuit(const Character* character) const {
    return character->getBlockedByTroll();
}