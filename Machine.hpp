#pragma once

#include "Move.hpp"
#include "Piece.hpp"

#include <array>
#include <vector>

class Machine : public Move
{
	public:
		void move(std::array<std::array<Piece, 8>, 8>& board, std::vector<std::vector<std::pair<int, int>>>& movesTaken) override;
		bool isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY) override;

};
