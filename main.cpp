#include <iostream>
#include <new>
#include "Game.h"

int main() {
    try {
        Game game;

        game.loadDeck();

        game.chooseCharacter();
        game.chooseEnemy();

        game.run();
    } catch (std::bad_alloc&) {
        return 1;
    }

    return 0;
}