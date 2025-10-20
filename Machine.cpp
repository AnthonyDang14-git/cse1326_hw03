#include "Machine.hpp"
#include "Piece.hpp"

#include <iostream>
#include <vector>
#include <utility>
#include <array>

void Machine::move(std::array<std::array<Piece, 8>, 8>& board, int row, int col)
{
	srand(time(0));
	int currentX, currentY, newX, newY;
	currentX = rand() % 8;
	currentY = rand() % 8;
	newX = rand() % 8;
	newY = rand() % 8;
	while(1){
		if(isValidMove(board, currentX, currentY, newX, newY)){
			std::cout << "Machine moved from " << char(currentX + 'A') << currentY + 1 << " to " << char(newX + 'A') << newY + 1 << std::endl;

			if(board[currentY][currentX].type == Piece::RedPawn && newY == 0){
				// Promote red pawn to king
				board[currentY][currentX].type = Piece::RedKing;
				board[currentY][currentX].square = 'X';
			}

			if(newX == currentX + 2 && newY == currentY + 2){
				// Capture move to the right
				board[currentY + 1][currentX + 1].type = Piece::Empty;
				board[currentY + 1][currentX + 1].square = ' ';
			} else if(newX == currentX - 2 && newY == currentY + 2){
				// Capture move to the left
				board[currentY + 1][currentX - 1].type = Piece::Empty;
				board[currentY + 1][currentX - 1].square = ' ';
			} else if(newX == currentX + 2 && newY == currentY - 2){
				// Capture move to the right
				board[currentY - 1][currentX + 1].type = Piece::Empty;
				board[currentY - 1][currentX + 1].square = ' ';
			} else if(newX == currentX - 2 && newY == currentY - 2){
				// Capture move to the left
				board[currentY - 1][currentX - 1].type = Piece::Empty;
				board[currentY - 1][currentX - 1].square = ' ';
			}

			board[newY][newX].type = board[currentY][currentX].type;
			board[currentY][currentX].type = Piece::Empty;

			board[newY][newX].square = board[currentY][currentX].square;
			board[currentY][currentX].square = ' ';
			break;
		}
		currentX = rand() % 8;
		currentY = rand() % 8;
		newX = rand() % 8;
		newY = rand() % 8;
	}
}

bool Machine::isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY)
{
	std::vector<std::vector<std::pair<int, int>>> validRedMoves;

	std::pair<int, int> from;
	std::pair<int, int> to;
	std::vector<std::pair<int, int>> row;
	
	for(int r = 0; r < 8; r++){
		for(int c = 0; c < 8; c++){
			if(board[r][c].type == Piece::RedPawn){
				if(board[r-1][c-1].type == Piece::Empty && r-1 >= 0 && c-1 >= 0){
					from = {r, c};
					to = {r-1, c-1};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c+1].type == Piece::Empty && r-1 >= 0 && c+1 < 8){
					from = {r, c};
					to = {r-1, c+1};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c-1].type == Piece::BlackPawn && board[r-2][c-2].type == Piece::Empty && r-2 >= 0 && c-2 >= 0){
					from = {r, c};
					to = {r-2, c-2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c+1].type == Piece::BlackPawn && board[r-2][c+2].type == Piece::Empty && r-2 >= 0 && c+2 < 8){
					from = {r, c};
					to = {r-2, c+2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c-1].type == Piece::BlackKing && board[r-2][c-2].type == Piece::Empty && r-2 >= 0 && c-2 >= 0){
					from = {r, c};
					to = {r-2, c-2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c+1].type == Piece::BlackKing && board[r-2][c+2].type == Piece::Empty && r-2 >= 0 && c+2 < 8){
					from = {r, c};
					to = {r-2, c+2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
			}
			if(board[r][c].type == Piece::RedKing){
				if(board[r+1][c-1].type == Piece::Empty && r+1 < 8 && c-1 >= 0){
					from = {r, c};
					to = {r+1, c-1};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r+1][c+1].type == Piece::Empty && r+1 < 8 && c+1 < 8){
					from = {r, c};
					to = {r+1, c+1};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c-1].type == Piece::Empty && r-1 >= 0 && c-1 >= 0){
					from = {r, c};
					to = {r-1, c-1};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c+1].type == Piece::Empty && r-1 >= 0 && c+1 < 8){
					from = {r, c};
					to = {r-1, c+1};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r+1][c-1].type == Piece::BlackPawn && board[r+2][c-2].type == Piece::Empty && r+2 < 8 && c-2 >= 0){
					from = {r, c};
					to = {r+2, c-2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r+1][c+1].type == Piece::BlackPawn && board[r+2][c+2].type == Piece::Empty && r+2 < 8 && c+2 < 8){
					from = {r, c};
					to = {r+2, c+2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c-1].type == Piece::BlackPawn && board[r-2][c-2].type == Piece::Empty && r-2 >= 0 && c-2 >= 0){
					from = {r, c};
					to = {r-2, c-2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c+1].type == Piece::BlackPawn && board[r-2][c+2].type == Piece::Empty && r-2 >= 0 && c+2 < 8){
					from = {r, c};
					to = {r-2, c+2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r+1][c-1].type == Piece::BlackKing && board[r+2][c-2].type == Piece::Empty && r+2 < 8 && c-2 >= 0){
					from = {r, c};
					to = {r+2, c-2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r+1][c+1].type == Piece::BlackKing && board[r+2][c+2].type == Piece::Empty && r+2 < 8 && c+2 < 8){
					from = {r, c};
					to = {r+2, c+2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c-1].type == Piece::BlackKing && board[r-2][c-2].type == Piece::Empty && r-2 >= 0 && c-2 >= 0){
					from = {r, c};
					to = {r-2, c-2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(board[r-1][c+1].type == Piece::BlackKing && board[r-2][c+2].type == Piece::Empty && r-2 >= 0 && c+2 < 8){
					from = {r, c};
					to = {r-2, c+2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
			}
		}
	}

	for(auto move : validRedMoves){
		if(move[0].first == currentY && move[0].second == currentX && move[1].first == newY && move[1].second == newX){
			return 1;
		}
	}
	return 0;
}
