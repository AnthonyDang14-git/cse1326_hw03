#pragma once

#include "Move.hpp"

#include <array>

class Player : public Move
{
	public:
		int currentX, currentY, newX, newY;

		void move(std::array<std::array<Piece, 8>, 8>& board, int row, int col) override;
		bool isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY) override;
};
