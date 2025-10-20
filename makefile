

all:main

main:main.cpp
	g++ main.cpp -o main Board.hpp Board.cpp ConsoleDisplay.hpp ConsoleDisplay.cpp Piece.hpp Piece.cpp Move.hpp Move.cpp Player.hpp Player.cpp Machine.hpp Machine.cpp -Wall -std=gnu++17 -fPIC

clean:
	rm -f main
