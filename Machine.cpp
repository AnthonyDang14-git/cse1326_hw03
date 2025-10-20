#include "Machine.hpp"
#include "Piece.hpp"

#include <iostream>
#include <array>

void Machine::move(std::array<std::array<Piece, 8>, 8>& board, int row, int col)
{
	std::cout << "Machine::move() called" << std::endl;
}

bool Machine::isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY)
{
	return 0;
}
