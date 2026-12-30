#include "Card.h"

Card::Card() : rank('A'), sign('D'), value(1) {}

Card::Card(char r, char s) : rank(r), sign(s) {
    value = calculateValue();
}

Card::Card(const Card& other) : rank(other.rank), sign(other.sign), value(other.value) {}

Card::~Card() {}

Card& Card::operator=(const Card& other) {
    if (this != &other) {
        rank = other.rank;
        sign = other.sign;
        value = other.value;
    }
    return *this;
}

char Card::getRank() const { return rank; }
char Card::getSign() const { return sign; }
int Card::getValue() const { return value; }

int Card::calculateValue() const {
    switch (rank) {
        case 'A': return 1;
        case 'T': return 10;
        case 'J': return 10;
        case 'Q': return 15;
        case 'K': return 20;
        default:
            if (rank >= '2' && rank <= '9') {
                return rank - '0';
            }
            return -1;
    }
}

int Card::getRankOrder() const {
    switch (rank) {
        case 'A': return 1;
        case 'T': return 10;
        case 'J': return 11;
        case 'Q': return 12;
        case 'K': return 13;
        default:
            if (rank >= '2' && rank <= '9') {
                return rank - '0';
            }
            return -1;
    }
}

int Card::getSignOrder() const {
    switch (sign) {
        case 'C': return 4;
        case 'S': return 3;
        case 'H': return 2;
        case 'D': return 1;
        default:  return -1;
    }
}

bool operator==(const Card& c1, const Card& c2) {
    return (c1.getRank() == c2.getRank()) && (c1.getSign() == c2.getSign());
}

bool operator!=(const Card& c1, const Card& c2) {
    return !(c1 == c2);
}

bool operator<(const Card& c1, const Card& c2) {
    if (c1.getRankOrder() != c2.getRankOrder()) {
        return c1.getRankOrder() < c2.getRankOrder();
    }
    return c1.getSignOrder() < c2.getSignOrder();
}

bool operator<=(const Card& c1, const Card& c2) {
    return (c1 < c2) || (c1 == c2);
}

bool operator>(const Card& c1, const Card& c2) {
    return !(c1 <= c2);
}

bool operator>=(const Card& c1, const Card& c2) {
    return !(c1 < c2);
}

std::ostream& operator<<(std::ostream& os, const Card& c) {
    os << c.getRank() << c.getSign();
    return os;
}