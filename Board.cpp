#include "Board.hpp"

#include <stdio.h>
#include <array>

void Board::printBoard(std::array<std::array<Piece, 8>, 8>& board, int row, int col)
{
	printf("printBoard in Board was called\n");
}

bool Board::gameWon(std::array<std::array<Piece, 8>, 8>& board, std::vector<std::vector<std::pair<int, int>>>& movesTaken)
{
	return 0;
}
