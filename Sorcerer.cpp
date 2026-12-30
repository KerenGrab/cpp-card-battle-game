#include "Sorcerer.h"

Sorcerer::Sorcerer() : Character(40, 8) {}

Sorcerer::~Sorcerer() {}

char Sorcerer::getBlockedByTroll() const {
    return 'D';
}

char Sorcerer::getBlockedByGhost() const {
    return 'H';
}

char Sorcerer::getBlockedByDragon() const {
    return 'X';
}