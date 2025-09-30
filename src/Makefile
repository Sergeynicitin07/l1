all: game

game: main.o Game.o Map.o Cell.o Player.o Enemy.o EnemyBuilding.o
	g++ -std=c++17 main.o Game.o Map.o Cell.o Player.o Enemy.o EnemyBuilding.o -o game

main.o: main.cpp
	g++ -std=c++17 -c main.cpp -o main.o

Game.o: Game.cpp
	g++ -std=c++17 -c Game.cpp -o Game.o

Map.o: Map.cpp
	g++ -std=c++17 -c Map.cpp -o Map.o

Cell.o: Cell.cpp
	g++ -std=c++17 -c Cell.cpp -o Cell.o

Player.o: Player.cpp
	g++ -std=c++17 -c Player.cpp -o Player.o

Enemy.o: Enemy.cpp
	g++ -std=c++17 -c Enemy.cpp -o Enemy.o

EnemyBuilding.o: EnemyBuilding.cpp
	g++ -std=c++17 -c EnemyBuilding.cpp -o EnemyBuilding.o

clean:
	rm -f *.o game
