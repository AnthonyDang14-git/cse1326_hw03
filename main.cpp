#include <stdio.h>
#include <array>

#include "Board.hpp"
#include "ConsoleDisplay.hpp"
#include "Piece.hpp"
#include "Player.hpp"
#include "Machine.hpp"

#define ROW 8
#define COL 8

int main(int argc, char *argv[])
{
	ConsoleDisplay gameBoard;
	Player player;
	Machine bot;

	std::array<std::array<Piece, COL>, ROW> board = {
		{
			{Piece(1, 8, 'o'), Piece(2, 8, ' '), Piece(3, 8, 'o'), Piece(4, 8, ' ' ), Piece(5, 8, 'o'), Piece(6, 8, ' '), Piece(7, 8, 'o'), Piece(8, 8, ' ')},
			{Piece(1, 7, ' '), Piece(2, 7, 'o'), Piece(3, 7, ' '), Piece(4, 7, 'o' ), Piece(5, 7, ' '), Piece(6, 7, 'o'), Piece(7, 7, ' '), Piece(8, 7, 'o')},
			{Piece(1, 6, 'o'), Piece(2, 6, ' '), Piece(3, 6, 'o'), Piece(4, 6, ' ' ), Piece(5, 6, 'o'), Piece(6, 6, ' '), Piece(7, 6, 'o'), Piece(8, 6, ' ')},
			{Piece(1, 5, ' '), Piece(2, 5, ' '), Piece(3, 5, ' '), Piece(4, 5, ' ' ), Piece(5, 5, ' '), Piece(6, 5, ' '), Piece(7, 5, ' '), Piece(8, 5, ' ')},
			{Piece(1, 4, ' '), Piece(2, 4, ' '), Piece(3, 4, ' '), Piece(4, 4, ' ' ), Piece(5, 4, ' '), Piece(6, 4, ' '), Piece(7, 4, ' '), Piece(8, 4, ' ')},
			{Piece(1, 3, ' '), Piece(2, 3, 'x'), Piece(3, 3, ' '), Piece(4, 3, 'x' ), Piece(5, 3, ' '), Piece(6, 3, 'x'), Piece(7, 3, ' '), Piece(8, 3, 'x')},
			{Piece(1, 2, 'x'), Piece(2, 2, ' '), Piece(3, 2, 'x'), Piece(4, 2, ' ' ), Piece(5, 2, 'x'), Piece(6, 2, ' '), Piece(7, 2, 'x'), Piece(8, 2, ' ')},
			{Piece(1, 1, ' '), Piece(2, 1, 'x'), Piece(3, 1, ' '), Piece(4, 1, 'x' ), Piece(5, 1, ' '), Piece(6, 1, 'x'), Piece(7, 1, ' '), Piece(8, 1, 'x')}
		}
	};

	gameBoard.printBoard(board, ROW, COL);

	while(!gameBoard.gameWon(board, ROW, COL))
	{
		player.move(board, ROW, COL);
		gameBoard.printBoard(board, ROW, COL);

		bot.move(board, ROW, COL);
	}

	return 0;
}
