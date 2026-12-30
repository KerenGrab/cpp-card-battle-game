#ifndef HAND_H
#define HAND_H

#include "Card.h"
#include <iostream>

/*
Hand - Manages the player's hand of cards.
Cards in hand are displayed and can be played.   */
class Hand {
private:
    Card** cards;
    int size;
    int capacity;

    void resize();

public:
    Hand();
    Hand(const Hand& other);
    ~Hand();
    Hand& operator=(const Hand& other);

    void addCard(const Card& card);

    bool removeCard(int index);

    bool removeCard(const Card& card);

    int findCard(char rank, char sign) const;

    const Card& getCard(int index) const;

    bool hasCard(char rank, char sign) const;

    int getSize() const;

    friend std::ostream& operator<<(std::ostream& os, const Hand& hand);
};

#endif // HAND_H