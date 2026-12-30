cmake_minimum_required(VERSION 4.0)
project(HW5REDO)

set(CMAKE_CXX_STANDARD 14)

add_executable(HW5REDO main.cpp
        Game.cpp
        Cardset.cpp
        Deck.cpp
        Hand.cpp
        Card.cpp
        Card.h
        Cardset.h
        Deck.h
        Hand.h
        Game.h
        Character.cpp
        Character.h
        Enemy.cpp
        Enemy.h
        Fighter.cpp
        Fighter.h
        Sorcerer.cpp
        Sorcerer.h
        Ranger.cpp
        Ranger.h
        Troll.cpp
        Troll.h
        Ghost.cpp
        Ghost.h
        Dragon.cpp
        Dragon.h)
