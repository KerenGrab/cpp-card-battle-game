#ifndef DECK_H
#define DECK_H

#include "Card.h"
#include <iostream>

/*
Deck - Manages the deck of cards.
Cards are drawn from the top (index 0).
First card added is first to be drawn.     */
class Deck {
private:
    Card** cards;
    int size;
    int capacity;

    void resize();

public:
    Deck();
    Deck(const Deck& other);
    ~Deck();
    Deck& operator=(const Deck& other);

    Deck& operator+=(const Card& card);

    Deck& operator-=(int x);

    Card& operator[](int index);
    const Card& operator[](int index) const;

    void peek(int x) const;

    Card drawCard();

    bool isEmpty() const;

    int getSize() const;

    friend std::ostream& operator<<(std::ostream& os, const Deck& deck);
};

#endif // DECK_H