Decks_game: main.o Card.o Deck.o CardSet.o Hand.o Character.o Fighter.o Sorcerer.o Ranger.o Enemy.o Troll.o Ghost.o Dragon.o Game.o
	g++ main.o Card.o Deck.o CardSet.o Hand.o Character.o Fighter.o Sorcerer.o Ranger.o Enemy.o Troll.o Ghost.o Dragon.o Game.o -o Decks_game
main.o: main.cpp Game.h
	g++ -c main.cpp
Card.o: Card.cpp Card.h
	g++ -c Card.cpp
Deck.o: Deck.cpp Deck.h Card.h
	g++ -c Deck.cpp
CardSet.o: CardSet.cpp CardSet.h Card.h
	g++ -c CardSet.cpp
Hand.o: Hand.cpp Hand.h Card.h
	g++ -c Hand.cpp
Character.o: Character.cpp Character.h
	g++ -c Character.cpp
Fighter.o: Fighter.cpp Fighter.h Character.h
	g++ -c Fighter.cpp
Sorcerer.o: Sorcerer.cpp Sorcerer.h Character.h
	g++ -c Sorcerer.cpp
Ranger.o: Ranger.cpp Ranger.h Character.h
	g++ -c Ranger.cpp
Enemy.o: Enemy.cpp Enemy.h Character.h
	g++ -c Enemy.cpp
Troll.o: Troll.cpp Troll.h Enemy.h
	g++ -c Troll.cpp
Ghost.o: Ghost.cpp Ghost.h Enemy.h
	g++ -c Ghost.cpp
Dragon.o: Dragon.cpp Dragon.h Enemy.h
	g++ -c Dragon.cpp
Game.o: Game.cpp Game.h Deck.h Hand.h CardSet.h Character.h Enemy.h Fighter.h Sorcerer.h Ranger.h Troll.h Ghost.h Dragon.h
	g++ -c Game.cpp
clean:
	rm -f *.o Decks_game