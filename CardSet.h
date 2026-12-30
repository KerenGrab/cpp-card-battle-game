#ifndef CARDSET_H
#define CARDSET_H

#include "Card.h"
#include <iostream>

/*
CardSet - Represents a set of cards played in a turn
Handles validation and value calculation including suit effects.
Valid sets:
1. Single card
2. Multiple cards of same rank (2-5 cards) where total value <= 10
3. Can add single Ace to any valid set
Suit effects:
- Diamond (D): Block damage
- Heart (H): Heal
- Club/Spade (C/S): If BOTH present, double the value       */
class CardSet {
private:
    Card** cards;
    int size;
    int capacity;

    void resize();

public:
    CardSet();
    CardSet(const CardSet& other);
    ~CardSet();
    CardSet& operator=(const CardSet& other);

    void addCard(const Card& card);

    void clear();

    bool isValid() const;

    int getBaseValue() const;

    int getFinalValue() const;

    bool hasDiamond() const;
    bool hasHeart() const;
    bool hasClub() const;
    bool hasSpade() const;
    bool hasClubAndSpade() const;

    int getSize() const;
    const Card& getCard(int index) const;
};

#endif // CARDSET_H