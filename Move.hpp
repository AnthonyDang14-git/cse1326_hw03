#pragma once

#include "Piece.hpp"

#include <array>
#include <vector>

class Move
{
	public:
		virtual void move(std::array<std::array<Piece, 8>, 8>& board, std::vector<std::vector<std::pair<int, int>>>& movesTaken) = 0;
		virtual bool isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY) = 0;
		virtual ~Move() = default;
};
