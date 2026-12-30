#ifndef CARD_H
#define CARD_H

#include <iostream>

/*
Represents a single playing card.
rank: one character describing the rank of the card (A,2..9,T,J,Q,K).
sign: one character describing the suit (C,S,H,D).
value: a numeric value derived from the rank:
A = 1
2..9 = their number
T = 10
J = 10
Q = 15
K = 20       */
class Card {
private:
    char rank;
    char sign;
    int  value;

public:
    Card();
    Card(char r, char s);
    Card(const Card& other);
    ~Card();
    Card& operator=(const Card& other);

    char getRank() const;
    char getSign() const;
    int  getValue() const;
    int getRankOrder() const;
    int getSignOrder() const;

private:
    int calculateValue() const;
};

bool operator==(const Card& c1, const Card& c2);
bool operator!=(const Card& c1, const Card& c2);
bool operator<(const Card& c1, const Card& c2);
bool operator<=(const Card& c1, const Card& c2);
bool operator>(const Card& c1, const Card& c2);
bool operator>=(const Card& c1, const Card& c2);
std::ostream& operator<<(std::ostream& os, const Card& c);

#endif // CARD_H