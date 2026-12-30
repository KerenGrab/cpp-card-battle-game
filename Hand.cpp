#include "Hand.h"
#include <new>

Hand::Hand() : cards(nullptr), size(0), capacity(0) {}

Hand::Hand(const Hand& other) : cards(nullptr), size(0), capacity(0) {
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

Hand::~Hand() {
    for (int i = 0; i < size; i++) {
        delete cards[i];
    }
    delete[] cards;
}

Hand& Hand::operator=(const Hand& other) {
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

void Hand::resize() {
    int newCapacity = (capacity == 0) ? 4 : capacity * 2;
    Card** newCards = new Card*[newCapacity];
    for (int i = 0; i < size; i++) {
        newCards[i] = cards[i];
    }
    delete[] cards;
    cards = newCards;
    capacity = newCapacity;
}

void Hand::addCard(const Card& card) {
    if (size >= capacity) {
        resize();
    }
    for (int i = size; i > 0; i--) {
        cards[i] = cards[i - 1];
    }
    cards[0] = new Card(card);
    size++;
}

bool Hand::removeCard(int index) {
    if (index < 0 || index >= size) {
        return false;
    }
    delete cards[index];
    
    for (int i = index; i < size - 1; i++) {
        cards[i] = cards[i + 1];
    }
    size--;
    return true;
}

bool Hand::removeCard(const Card& card) {
    int index = findCard(card.getRank(), card.getSign());
    if (index == -1) {
        return false;
    }
    return removeCard(index);
}

int Hand::findCard(char rank, char sign) const {
    for (int i = 0; i < size; i++) {
        if (cards[i]->getRank() == rank && cards[i]->getSign() == sign) {
            return i;
        }
    }
    return -1;
}

const Card& Hand::getCard(int index) const {
    return *(cards[index]);
}

bool Hand::hasCard(char rank, char sign) const {
    return findCard(rank, sign) != -1;
}

int Hand::getSize() const {
    return size;
}

std::ostream& operator<<(std::ostream& os, const Hand& hand) {
    for (int i = 0; i < hand.size; i++) {
        os << *(hand.cards[i]);
        if (i < hand.size - 1) {
            os << " ";
        }
    }
    return os;
}