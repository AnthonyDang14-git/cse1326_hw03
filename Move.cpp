#include "Move.hpp"

#include <stdio.h>
#include <vector>

void Move::move(std::array<std::array<Piece, 8>, 8>& board, std::vector<std::vector<std::pair<int, int>>>& movesTaken)
{
	printf("Move::move() called");
}

bool Move::isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY)
{
	return 0;
}
