#pragma once

#include "Piece.hpp"

#include <array>

class Move
{
	public:
		virtual void move(std::array<std::array<Piece, 8>, 8>& board, int row, int col) = 0;
		virtual bool isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY) = 0;
		virtual ~Move() = default;
};
