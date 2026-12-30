#include "Ranger.h"

Ranger::Ranger() : Character(50, 7) {}

Ranger::~Ranger() {}

char Ranger::getBlockedByTroll() const {
    return 'X';
}

char Ranger::getBlockedByGhost() const {
    return 'D';
}

char Ranger::getBlockedByDragon() const {
    return 'H';
}