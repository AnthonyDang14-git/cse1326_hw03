#include "Move.hpp"

#include <stdio.h>
#include <vector>

void Move::move(std::array<std::array<Piece, 8>, 8>& board, int row, int col)
{
	printf("Move::move() called");
}

bool Move::isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY)
{
	std::vector<std::vector<std::pair<int, int>>> validBlackMoves;
	std::vector<std::vector<std::pair<int, int>>> validRedMoves;

	std::pair<int, int> from;
	std::pair<int, int> to;
	std::vector<std::pair<int, int>> row;
	
	for(int r = 0; r < 8; r++){
		for(int c = 0; c < 8; c++){
			if(board[r][c].square == 'o'){
				if(board[r+1][c-1].square == ' '){
					from = {r, c};
					to = {r+1, r-1};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
			}
		}
	}
		return 0;
}
