#ifndef GAME_H
#define GAME_H

#include "Deck.h"
#include "Hand.h"
#include "CardSet.h"
#include "Character.h"
#include "Enemy.h"

/*
Game - Manages the entire game flow
Handles deck loading, character/enemy selection, and game loop.    */
class Game {
private:
    Deck* deck;
    Hand* hand;
    Character* player;
    Enemy* enemy;
    bool gameRunning;

    bool parseCardSet(const std::string& input, CardSet& cardSet);

    bool isSuitBlocked(char suit) const;

    void drawInitialHand();

    void drawCards(int count);

    void printGameState() const;

    bool processTurn(const CardSet& cardSet);

public:
    Game();
    ~Game();

    void loadDeck();

    void chooseCharacter();

    void chooseEnemy();

    void run();
};

#endif // GAME_H