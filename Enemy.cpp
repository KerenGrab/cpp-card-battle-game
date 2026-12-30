#include "Enemy.h"

Enemy::Enemy(int hp, int dmg) 
    : health(hp), maxHealth(hp), damage(dmg) {}

Enemy::~Enemy() {}

int Enemy::getHealth() const {
    return health;
}

int Enemy::getMaxHealth() const {
    return maxHealth;
}

int Enemy::getDamage() const {
    return damage;
}

void Enemy::takeDamage(int amount) {
    if (amount > 0) {
        health -= amount;
        if (health < 0) {
            health = 0;
        }
    }
}

bool Enemy::isAlive() const {
    return health > 0;
}