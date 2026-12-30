#include "Deck.h"
#include <new>

Deck::Deck() : cards(nullptr), size(0), capacity(0) {}

Deck::Deck(const Deck& other) : cards(nullptr), size(0), capacity(0) {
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

Deck::~Deck() {
    for (int i = 0; i < size; i++) {
        delete cards[i];
        cards[i] = nullptr;
    }
    delete[] cards;
    cards = nullptr;
}

Deck& Deck::operator=(const Deck& other) {
    if (this != &other) {
        for (int i = 0; i < size; i++) {
            delete cards[i];
            cards[i] = nullptr;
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

void Deck::resize() {
    int newCapacity = (capacity == 0) ? 4 : capacity * 2;
    Card** newCards = new Card*[newCapacity];

    for (int i = 0; i < size; i++) {
        newCards[i] = cards[i];
    }

    delete[] cards;
    cards = newCards;
    capacity = newCapacity;
}

Deck& Deck::operator+=(const Card& card) {
    if (size >= capacity) {
        resize();
    }
    cards[size] = new Card(card);
    size++;
    return *this;
}

Deck& Deck::operator-=(int x) {
    if (x < 0) {
        std::cout << "Invalid number" << std::endl;
        return *this;
    }

    int toRemove = (x > size) ? size : x;

    for (int i = 0; i < toRemove; i++) {
        delete cards[0];
        for (int j = 0; j < size - 1; j++) {
            cards[j] = cards[j + 1];
        }
        size--;
    }

    return *this;
}

Card& Deck::operator[](int index) {
    if (index < 0 || index >= size) {
        std::cout << "Invalid index" << std::endl;
        static Card dummy('2', 'D');
        return dummy;
    }
    return *(cards[index]);
}

const Card& Deck::operator[](int index) const {
    if (index < 0 || index >= size) {
        std::cout << "Invalid index" << std::endl;
        static Card dummy('2', 'D');
        return dummy;
    }
    return *(cards[index]);
}

void Deck::peek(int x) const {
    if (x < 0) {
        std::cout << "Invalid number" << std::endl;
        return;
    }

    int toPeek = (x > size) ? size : x;

    for (int i = 0; i < toPeek; i++) {
        std::cout << *(cards[i]) << std::endl;
    }
}

Card Deck::drawCard() {
    if (size == 0) {
        return Card();
    }
    
    Card drawnCard(*(cards[0]));
    delete cards[0];
    
    for (int i = 0; i < size - 1; i++) {
        cards[i] = cards[i + 1];
    }
    size--;
    
    return drawnCard;
}

bool Deck::isEmpty() const {
    return size == 0;
}

int Deck::getSize() const {
    return size;
}

std::ostream& operator<<(std::ostream& os, const Deck& deck) {
    os << "[";
    for (int i = 0; i < deck.size; i++) {
        os << *(deck.cards[i]);
        if (i < deck.size - 1) {
            os << ",";
        }
    }
    os << "]";
    return os;
}