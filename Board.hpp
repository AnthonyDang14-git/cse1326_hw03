#pragma once

#include "Piece.hpp"

#include <array>
#include <vector>

class Board
{
	public:
		virtual void printBoard(std::array<std::array<Piece, 8>, 8>& board, int row, int col) = 0;
		virtual bool gameWon(std::array<std::array<Piece, 8>, 8>& board, std::vector<std::vector<std::pair<int, int>>>& movesTaken) = 0;
		virtual ~Board() = default;
};
