#include "Game.h"
#include "Fighter.h"
#include "Sorcerer.h"
#include "Ranger.h"
#include "Troll.h"
#include "Ghost.h"
#include "Dragon.h"
#include <iostream>
#include <sstream>
#include <cstring>
#include <new>

Game::Game() : deck(nullptr), hand(nullptr), player(nullptr), enemy(nullptr), gameRunning(false) {}

Game::~Game() {
    delete deck;
    delete hand;
    delete player;
    delete enemy;
}

void Game::loadDeck() {
    std::cout << "Initialize deck" << std::endl;

    try {
        deck = new Deck();
    } catch (std::bad_alloc&) {
        std::cout << "Memory Error" << std::endl;
        throw;
    }

    try {
        hand = new Hand();
    } catch (std::bad_alloc&) {
        std::cout << "Memory Error" << std::endl;
        delete deck;
        deck = nullptr;
        throw;
    }

    std::string input;
    while (std::cin >> input) {
        if (input == "00") {
            break;
        }
        if (input.length() >= 2) {
            char rank = input[0];
            char sign = input[1];
            try {
                Card card(rank, sign);
                (*deck) += card;
            } catch (std::bad_alloc&) {
                std::cout << "Memory Error" << std::endl;
                throw;
            }
        }
    }
}

void Game::chooseCharacter() {
    std::cout << "Choose player character:" << std::endl;
    std::cout << "(1) Fighter (2) Sorcerer (3) Ranger" << std::endl;

    int choice;
    std::cin >> choice;

    try {
        switch (choice) {
            case 1:
                player = new Fighter();
                break;
            case 2:
                player = new Sorcerer();
                break;
            case 3:
                player = new Ranger();
                break;
            default:
                player = new Fighter();
                break;
        }
    } catch (std::bad_alloc&) {
        std::cout << "Memory Error" << std::endl;
        throw;
    }
}

void Game::chooseEnemy() {
    std::cout << "Choose enemy character:" << std::endl;
    std::cout << "(1) Troll (2) Ghost (3) Dragon" << std::endl;

    int choice;
    std::cin >> choice;

    try {
        switch (choice) {
            case 1:
                enemy = new Troll();
                break;
            case 2:
                enemy = new Ghost();
                break;
            case 3:
                enemy = new Dragon();
                break;
            default:
                enemy = new Troll();
                break;
        }
    } catch (std::bad_alloc&) {
        std::cout << "Memory Error" << std::endl;
        throw;
    }
}

void Game::drawInitialHand() {
    int cardsToDraw = player->getMaxHandSize();
    for (int i = 0; i < cardsToDraw && !deck->isEmpty(); i++) {
        Card card = deck->drawCard();
        hand->addCard(card);
    }
}

void Game::drawCards(int count) {
    int maxHandSize = player->getMaxHandSize();
    int cardsDrawn = 0;

    for (int i = 0; i < count && hand->getSize() < maxHandSize; i++) {
        if (deck->isEmpty()) {
            std::cout << "Deck ran out" << std::endl;
            gameRunning = false;
            return;
        }
        Card card = deck->drawCard();
        hand->addCard(card);
        cardsDrawn++;
    }
}

void Game::printGameState() const {
    std::cout << "Player health: " << player->getHealth() << std::endl;
    std::cout << "Enemy health: " << enemy->getHealth() << std::endl;
    std::cout << "Player hand" << std::endl;
    std::cout << *hand << std::endl;
}

bool Game::parseCardSet(const std::string& input, CardSet& cardSet) {
    cardSet.clear();

    std::stringstream ss(input);
    std::string cardStr;

    while (ss >> cardStr) {
        if (cardStr.length() >= 2) {
            char rank = cardStr[0];
            char sign = cardStr[1];

            if (!hand->hasCard(rank, sign)) {
                return false;
            }

            cardSet.addCard(Card(rank, sign));
        }
    }

    return cardSet.getSize() > 0;
}

bool Game::isSuitBlocked(char suit) const {
    char blockedSuit = enemy->getBlockedSuit(player);

    if (blockedSuit == 'X') {
        return (suit == 'C' || suit == 'S' || suit == 'X');
    }

    return suit == blockedSuit;
}

bool Game::processTurn(const CardSet& cardSet) {
    for (int i = 0; i < cardSet.getSize(); i++) {
        const Card& card = cardSet.getCard(i);
        hand->removeCard(card);
    }

    int setValue = cardSet.getFinalValue();

    bool diamondActive = cardSet.hasDiamond() && !isSuitBlocked('D');
    bool heartActive = cardSet.hasHeart() && !isSuitBlocked('H');
    bool clubSpadeActive = cardSet.hasClubAndSpade() && !isSuitBlocked('X');

    int damageValue = setValue;
    if (cardSet.hasClubAndSpade() && !clubSpadeActive) {
        damageValue = cardSet.getBaseValue();
    }

    std::cout << "Player dealt " << damageValue << " points of damage" << std::endl;
    enemy->takeDamage(damageValue);

    if (!enemy->isAlive()) {
        std::cout << "Player won" << std::endl;
        return false;
    }

    int healValue = 0;
    if (heartActive) {
        healValue = setValue;
        if (cardSet.hasClubAndSpade() && !clubSpadeActive) {
            healValue = cardSet.getBaseValue();
        }
        int oldHealth = player->getHealth();
        player->heal(healValue);
        int actualHeal = player->getHealth() - oldHealth;
        if (actualHeal > 0) {
            std::cout << "Player healed " << actualHeal << " points of damage" << std::endl;
        }
    }

    int enemyDamage = enemy->getDamage();
    int blockValue = 0;
    if (diamondActive) {
        blockValue = setValue;
        if (cardSet.hasClubAndSpade() && !clubSpadeActive) {
            blockValue = cardSet.getBaseValue();
        }
    }

    int actualDamage = enemyDamage - blockValue;
    if (actualDamage < 0) {
        actualDamage = 0;
    }

    std::cout << "Player took " << actualDamage << " points of damage" << std::endl;
    player->takeDamage(actualDamage);

    if (!player->isAlive()) {
        std::cout << "Player lost" << std::endl;
        return false;
    }

    drawCards(2);

    return gameRunning;
}

void Game::run() {
    if (!deck || !hand || !player || !enemy) {
        return;
    }

    gameRunning = true;
    drawInitialHand();
    printGameState();

    std::string line;
    std::getline(std::cin, line);

    while (gameRunning) {
        std::cout << "Insert card set to play" << std::endl;

        if (!std::getline(std::cin, line)) {
            break;
        }

        if (line == "exit") {
            break;
        }

        CardSet cardSet;
        if (!parseCardSet(line, cardSet)) {
            std::cout << "Card set is not valid" << std::endl;
            continue;
        }

        if (!cardSet.isValid()) {
            std::cout << "Card set is not valid" << std::endl;
            continue;
        }

        if (!processTurn(cardSet)) {
            break;
        }

        printGameState();
    }
}