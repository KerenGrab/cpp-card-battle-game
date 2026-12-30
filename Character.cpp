#include "Character.h"

Character::Character(int hp, int handSize) 
    : health(hp), maxHealth(hp), maxHandSize(handSize) {}

Character::~Character() {}

int Character::getHealth() const {
    return health;
}

int Character::getMaxHealth() const {
    return maxHealth;
}

int Character::getMaxHandSize() const {
    return maxHandSize;
}

void Character::takeDamage(int amount) {
    if (amount > 0) {
        health -= amount;
        if (health < 0) {
            health = 0;
        }
    }
}

void Character::heal(int amount) {
    if (amount > 0) {
        health += amount;
        if (health > maxHealth) {
            health = maxHealth;
        }
    }
}

bool Character::isAlive() const {
    return health > 0;
}