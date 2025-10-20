#pragma once

#include "Board.hpp"
#include "Piece.hpp"

#include <array>

class ConsoleDisplay : public Board
{
	public:
		void printBoard(std::array<std::array<Piece, 8>, 8>& board, int row, int col) override;
		bool gameWon(std::array<std::array<Piece, 8>, 8>& board, int row, int col) override;
};
