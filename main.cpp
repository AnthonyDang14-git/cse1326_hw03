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
			{Piece(Piece::BlackPawn), Piece(Piece::Empty), Piece(Piece::BlackPawn), Piece(Piece::Empty), Piece(Piece::BlackPawn), Piece(Piece::Empty), Piece(Piece::BlackPawn), Piece(Piece::Empty)},
			{Piece(Piece::Empty), Piece(Piece::BlackPawn), Piece(Piece::Empty), Piece(Piece::BlackPawn), Piece(Piece::Empty), Piece(Piece::BlackPawn), Piece(Piece::Empty), Piece(Piece::BlackPawn)},
			{Piece(Piece::BlackPawn), Piece(Piece::Empty), Piece(Piece::BlackPawn), Piece(Piece::Empty), Piece(Piece::BlackPawn), Piece(Piece::Empty), Piece(Piece::BlackPawn), Piece(Piece::Empty)},
			{Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty)},
			{Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty), Piece(Piece::Empty)},
			{Piece(Piece::Empty), Piece(Piece::RedPawn), Piece(Piece::Empty), Piece(Piece::RedPawn), Piece(Piece::Empty), Piece(Piece::RedPawn), Piece(Piece::Empty), Piece(Piece::RedPawn)},
			{Piece(Piece::RedPawn), Piece(Piece::Empty), Piece(Piece::RedPawn), Piece(Piece::Empty), Piece(Piece::RedPawn), Piece(Piece::Empty), Piece(Piece::RedPawn), Piece(Piece::Empty)},
			{Piece(Piece::Empty), Piece(Piece::RedPawn), Piece(Piece::Empty), Piece(Piece::RedPawn), Piece(Piece::Empty), Piece(Piece::RedPawn), Piece(Piece::Empty), Piece(Piece::RedPawn)}
		}
	};

	gameBoard.printBoard(board, ROW, COL);

	while(1)
	{
		if(!gameBoard.gameWon(board, ROW, COL))
		{
			player.move(board, ROW, COL);
			gameBoard.printBoard(board, ROW, COL);
		} else {
			break;
		}
		
		if(!gameBoard.gameWon(board, ROW, COL))
		{
			bot.move(board, ROW, COL);
			gameBoard.printBoard(board, ROW, COL);
		} else {
			break;
		}
		
	}

	return 0;
}
