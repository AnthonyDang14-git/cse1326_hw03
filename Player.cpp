#include "Player.hpp"

#include <stdio.h>
#include <vector>
#include <utility>
#include <cstdlib>

void Player::move(std::array<std::array<Piece, 8>, 8>& board, int row, int col)
{
	while(1)
	{
		char from[8];
		char to[8];
		printf("Enter move (e.g., A3 B4): ");
		fscanf(stdin, " %c%c %c%c", &from[0], &from[1], &to[0], &to[1]);
		while(getchar() != '\n');

		currentX = from[0] - 'A'; // converts 'A' to 0, 'B' to 1, etc.
		currentY = from[1] - '0' - 1; // converts '1' to 0, '2' to 1, etc.

		newX = to[0] - 'A'; // converts 'A' to 0, 'B' to 1, etc.
		newY = to[1] - '0' - 1; // converts '1' to 0, '2' to 1, etc.
	
		if(currentX >= 0 && currentX <= 7 && currentY >= 0 && currentY <= 7 && newX >= 0 && newX <= 7 && newY >= 0 && newY <= 7){
			if(isValidMove(board, currentX, currentY, newX, newY)){
				if(board[currentY][currentX].type == Piece::BlackPawn && newY == 7){
					// Promote black pawn to king
					board[currentY][currentX].type = Piece::BlackKing;
					board[currentY][currentX].square = 'O';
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
				
				printf("\n\n\n");
				break;
			} else {
				printf("Invalid move. Try again\n");
			}
		} else {
			printf("Invalid input. Try again\n");
		}
	}
}

bool Player::isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY)
{
	std::vector<std::vector<std::pair<int, int>>> validBlackMoves;

	std::pair<int, int> from;
	std::pair<int, int> to;
	std::vector<std::pair<int, int>> row;
	
	for(int r = 0; r < 8; r++){
		for(int c = 0; c < 8; c++){
			if(board[r][c].type == Piece::BlackPawn){
				if(board[r+1][c-1].type == Piece::Empty && r+1 < 8 && c-1 >= 0){
					from = {r, c};
					to = {r+1, c-1};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r+1][c+1].type == Piece::Empty && r+1 < 8 && c+1 < 8){
					from = {r, c};
					to = {r+1, c+1};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r+1][c-1].type == Piece::RedPawn && board[r+2][c-2].type == Piece::Empty && r+2 < 8 && c-2 >= 0){
					from = {r, c};
					to = {r+2, c-2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r+1][c+1].type == Piece::RedPawn && board[r+2][c+2].type == Piece::Empty && r+2 < 8 && c+2 < 8){
					from = {r, c};
					to = {r+2, c+2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r+1][c-1].type == Piece::RedKing && board[r+2][c-2].type == Piece::Empty && r+2 < 8 && c-2 >= 0){
					from = {r, c};
					to = {r+2, c-2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r+1][c+1].type == Piece::RedKing && board[r+2][c+2].type == Piece::Empty && r+2 < 8 && c+2 < 8){
					from = {r, c};
					to = {r+2, c+2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
			}
			if(board[r][c].type == Piece::BlackKing){
				if(board[r+1][c-1].type == Piece::Empty && r+1 < 8 && c-1 >= 0){
					from = {r, c};
					to = {r+1, c-1};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r+1][c+1].type == Piece::Empty && r+1 < 8 && c+1 < 8){
					from = {r, c};
					to = {r+1, c+1};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r-1][c-1].type == Piece::Empty && r-1 >= 0 && c-1 >= 0){
					from = {r, c};
					to = {r-1, c-1};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r-1][c+1].type == Piece::Empty && r-1 >= 0 && c+1 < 8){
					from = {r, c};
					to = {r-1, c+1};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r+1][c-1].type == Piece::RedPawn && board[r+2][c-2].type == Piece::Empty && r+2 < 8 && c-2 >= 0){
					from = {r, c};
					to = {r+2, c-2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r+1][c+1].type == Piece::RedPawn && board[r+2][c+2].type == Piece::Empty && r+2 < 8 && c+2 < 8){
					from = {r, c};
					to = {r+2, c+2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r-1][c-1].type == Piece::RedPawn && board[r-2][c-2].type == Piece::Empty && r-2 >= 0 && c-2 >= 0){
					from = {r, c};
					to = {r-2, c-2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r-1][c+1].type == Piece::RedPawn && board[r-2][c+2].type == Piece::Empty && r-2 >= 0 && c+2 < 8){
					from = {r, c};
					to = {r-2, c+2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r+1][c-1].type == Piece::RedKing && board[r+2][c-2].type == Piece::Empty && r+2 < 8 && c-2 >= 0){
					from = {r, c};
					to = {r+2, c-2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r+1][c+1].type == Piece::RedKing && board[r+2][c+2].type == Piece::Empty && r+2 < 8 && c+2 < 8){
					from = {r, c};
					to = {r+2, c+2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r-1][c-1].type == Piece::RedKing && board[r-2][c-2].type == Piece::Empty && r-2 >= 0 && c-2 >= 0){
					from = {r, c};
					to = {r-2, c-2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(board[r-1][c+1].type == Piece::RedKing && board[r-2][c+2].type == Piece::Empty && r-2 >= 0 && c+2 < 8){
					from = {r, c};
					to = {r-2, c+2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
			}
		}
	}

	for(auto move : validBlackMoves){
		printf("From: (%c, %d) To: (%c, %d)\n", move[0].second + 'A', move[0].first + 1, move[1].second + 'A', move[1].first + 1);
		if(move[0].first == currentY && move[0].second == currentX && move[1].first == newY && move[1].second == newX){
			return 1;
		}
	}
	return 0;
}

