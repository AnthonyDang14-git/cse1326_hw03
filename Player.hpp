#pragma once

#include "Move.hpp"

#include <array>

class Player : public Move
{
	public:
		int currentX, currentY, newX, newY;

		void move(std::array<std::array<Piece, 8>, 8>& board, std::vector<std::vector<std::pair<int, int>>>& movesTaken) override;
		bool isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY) override;
};
