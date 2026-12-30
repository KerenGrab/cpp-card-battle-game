[README.md](https://github.com/user-attachments/files/37010192/README.md)
# Card Battle Game | Object-Oriented Programming in C++14

**Advanced Programming · Ben-Gurion University of the Negev · Course assignment**

I built this turn-based console game to practice object-oriented programming and memory management in C++14. The assignment gave me a concrete way to explore two questions: how should classes share the work of resolving a turn, and which objects are responsible for copying and releasing dynamically allocated memory?

## How the classes work together

Consider a Fighter playing the seven of diamonds (`7D`) against a Troll.

1. **Encapsulation.** [Game](Game.cpp) asks [Hand](Hand.cpp) whether the player holds the card. [CardSet](CardSet.cpp) checks whether the move is legal and calculates its value. Each class keeps its own rules and storage details behind its public interface.
2. **Abstraction and inheritance.** [Character](Character.h) and [Enemy](Enemy.h) are abstract base classes. A [Fighter](Fighter.cpp) is a character and a [Troll](Troll.cpp) is an enemy. The game can ask which effect is blocked through the same interface for all nine matchups.
3. **Runtime polymorphism.** When the game calls `enemy->getBlockedSuit(player)`, the Troll asks the player for `getBlockedByTroll()`. The Fighter returns `H` (hearts). A [Sorcerer](Sorcerer.cpp) would return `D` (diamonds), changing the outcome of the same move.
4. **Turn resolution.** The Fighter's diamond effect is active. The card deals 7 damage and absorbs all 5 points of the Troll's attack. The game draws a replacement card from the deck.

## C++ memory management and object lifetime

The [Deck](Deck.h) class owns a dynamically allocated array of pointers to cards. Copying just the pointers would leave two decks sharing the same cards. The [implementation](Deck.cpp) uses the **Rule of Three** to give each deck its own copies.

- The copy constructor allocates new cards when constructing a deck from another deck.
- The copy assignment operator replaces an existing deck's contents and handles self-assignment.
- The destructor releases the cards and the pointer array.

The deck also overloads operators such as `+=` to add a card and `[]` to access one. The const and non-const versions of `[]` illustrate how C++ controls whether callers can modify a card through a reference.

The character and enemy hierarchies use **virtual destructors** so that deleting a derived object through a base-class pointer invokes the correct destructor.

## Build and run

Use CMake 3.28 or later and a C++14 compiler. From the repository root, run the following commands in Linux or WSL.

```bash
cmake -S . -B build
cmake --build build
./build/HW5REDO
```

On Windows with CLion, open the project folder, select the bundled MinGW toolchain and Ninja in the CMake profile, then run **HW5REDO**. Running only `main.cpp` leaves out the other source files required by the linker.

On Linux with GNU Make and g++, you can also run `make` followed by `./Decks_game`.

## Try one turn

Paste these lines at the `Initialize deck` prompt.

```text
2H 3D 4C 5S 6H 7D 8C 9S 00
1
1
7D
exit
```

The first line loads eight cards. The two menu choices select the Fighter and the Troll. Playing the seven of diamonds deals 7 damage and absorbs the Troll's entire 5-point attack. The Fighter draws 8C and the program exits at the next prompt.

Expected output after the move, verified on Windows and Ubuntu under WSL:

```text
Player dealt 7 points of damage
Player took 0 points of damage
Player health: 60
Enemy health: 93
Player hand
8C 6H 5S 4C 3D 2H
```

## How to play

1. Enter cards in draw order, separated by spaces. End the deck with `00`. Each card uses a rank and suit, such as `TH` for the ten of hearts.
2. Choose a character and an enemy using the menu numbers below.
3. Enter one card or a set from your hand on a single line. Type `exit` at the move prompt to quit.

Ranks 2–9 use their face value. Aces are worth 1, tens and jacks 10, queens 15, and kings 20. A single card is valid. A group of two to five non-aces must share a rank and total at most 10. You can add one ace to a single non-ace or a valid group.

| Effect | When active |
| --- | --- |
| Hearts (H) | Restore health up to the character's maximum. |
| Diamonds (D) | Reduce incoming damage for this turn. |
| Clubs + spades (C + S) | Double the set value when both suits appear together. |

### Which effect is blocked?

The last three columns show the effect the enemy disables. The cards still contribute their base value.

| Character | Health | Hand limit | 1. Troll | 2. Ghost | 3. Dragon |
| --- | ---: | ---: | --- | --- | --- |
| 1. Fighter | 60 | 6 | Healing | Doubling | Defense |
| 2. Sorcerer | 40 | 8 | Defense | Healing | Doubling |
| 3. Ranger | 50 | 7 | Doubling | Defense | Healing |
