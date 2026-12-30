#include "Dragon.h"

Dragon::Dragon() : Enemy(75, 10) {}

Dragon::~Dragon() {}

char Dragon::getBlockedSuit(const Character* character) const {
    return character->getBlockedByDragon();
}