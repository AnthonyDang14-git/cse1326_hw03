#pragma once

#include "Move.hpp"
#include "Piece.hpp"

#include <array>

class Machine : public Move
{
	public:
		void move(std::array<std::array<Piece, 8>, 8>& board, int row, int col) override;
		bool isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY) override;

};
