#include "Fighter.h"

Fighter::Fighter() : Character(60, 6) {}

Fighter::~Fighter() {}

char Fighter::getBlockedByTroll() const {
    return 'H';
}

char Fighter::getBlockedByGhost() const {
    return 'X';
}

char Fighter::getBlockedByDragon() const {
    return 'D';
}