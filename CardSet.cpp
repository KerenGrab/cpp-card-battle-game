#include "CardSet.h"
#include <cstring>
#include <new>

CardSet::CardSet() : cards(nullptr), size(0), capacity(0) {}

CardSet::CardSet(const CardSet& other) : cards(nullptr), size(0), capacity(0) {
    if (other.size > 0) {
        capacity = other.size;
        try {
            cards = new Card*[capacity];
            for (int i = 0; i < other.size; i++) {
                cards[i] = new Card(*(other.cards[i]));
            }
            size = other.size;
        } catch (std::bad_alloc&) {
            for (int j = 0; j < size; j++) {
                delete cards[j];
            }
            delete[] cards;
            cards = nullptr;
            size = 0;
            capacity = 0;
            throw;
        }
    }
}

CardSet::~CardSet() {
    for (int i = 0; i < size; i++) {
        delete cards[i];
    }
    delete[] cards;
}

CardSet& CardSet::operator=(const CardSet& other) {
    if (this != &other) {
        for (int i = 0; i < size; i++) {
            delete cards[i];
        }
        delete[] cards;

        cards = nullptr;
        size = 0;
        capacity = 0;

        if (other.size > 0) {
            capacity = other.size;
            try {
                cards = new Card*[capacity];
                for (int i = 0; i < other.size; i++) {
                    cards[i] = new Card(*(other.cards[i]));
                }
                size = other.size;
            } catch (std::bad_alloc&) {
                for (int j = 0; j < size; j++) {
                    delete cards[j];
                }
                delete[] cards;
                cards = nullptr;
                size = 0;
                capacity = 0;
                throw;
            }
        }
    }
    return *this;
}

void CardSet::resize() {
    int newCapacity = (capacity == 0) ? 4 : capacity * 2;
    Card** newCards = new Card*[newCapacity];
    for (int i = 0; i < size; i++) {
        newCards[i] = cards[i];
    }
    delete[] cards;
    cards = newCards;
    capacity = newCapacity;
}

void CardSet::addCard(const Card& card) {
    if (size >= capacity) {
        resize();
    }
    cards[size] = new Card(card);
    size++;
}

void CardSet::clear() {
    for (int i = 0; i < size; i++) {
        delete cards[i];
    }
    delete[] cards;
    cards = nullptr;
    size = 0;
    capacity = 0;
}

bool CardSet::isValid() const {
    if (size == 0) {
        return false;
    }

    if (size == 1) {
        return true;
    }

    int aceCount = 0;
    int nonAceCount = 0;
    char baseRank = '\0';
    int valueSum = 0;

    for (int i = 0; i < size; i++) {
        if (cards[i]->getRank() == 'A') {
            aceCount++;
        } else {
            nonAceCount++;
            if (baseRank == '\0') {
                baseRank = cards[i]->getRank();
            }
        }
        valueSum += cards[i]->getValue();
    }

    if (aceCount > 1) {
        return false;
    }

    if (nonAceCount == 0) {
        return size == 1;
    }

    for (int i = 0; i < size; i++) {
        if (cards[i]->getRank() != 'A' && cards[i]->getRank() != baseRank) {
            return false;
        }
    }

    if (nonAceCount < 2 || nonAceCount > 5) {
        if (nonAceCount == 1 && aceCount == 1) {
            return true;
        }
        if (nonAceCount == 1 && aceCount == 0) {
            return true;
        }
        return false;
    }

    int nonAceValue = 0;
    for (int i = 0; i < size; i++) {
        if (cards[i]->getRank() != 'A') {
            nonAceValue += cards[i]->getValue();
        }
    }

    if (nonAceValue > 10) {
        return false;
    }

    return true;
}

int CardSet::getBaseValue() const {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += cards[i]->getValue();
    }
    return sum;
}

int CardSet::getFinalValue() const {
    int value = getBaseValue();
    if (hasClubAndSpade()) {
        value *= 2;
    }
    return value;
}

bool CardSet::hasDiamond() const {
    for (int i = 0; i < size; i++) {
        if (cards[i]->getSign() == 'D') {
            return true;
        }
    }
    return false;
}

bool CardSet::hasHeart() const {
    for (int i = 0; i < size; i++) {
        if (cards[i]->getSign() == 'H') {
            return true;
        }
    }
    return false;
}

bool CardSet::hasClub() const {
    for (int i = 0; i < size; i++) {
        if (cards[i]->getSign() == 'C') {
            return true;
        }
    }
    return false;
}

bool CardSet::hasSpade() const {
    for (int i = 0; i < size; i++) {
        if (cards[i]->getSign() == 'S') {
            return true;
        }
    }
    return false;
}

bool CardSet::hasClubAndSpade() const {
    return hasClub() && hasSpade();
}

int CardSet::getSize() const {
    return size;
}

const Card& CardSet::getCard(int index) const {
    return *(cards[index]);
}