#include "Machine.hpp"
#include "Piece.hpp"

#include <iostream>
#include <vector>
#include <utility>
#include <array>

void Machine::move(std::array<std::array<Piece, 8>, 8>& board, std::vector<std::vector<std::pair<int, int>>>& movesTaken)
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
			
			std::pair<int, int> fromCoord;
			std::pair<int, int> toCoord;
			std::vector<std::pair<int, int>> row;

			fromCoord = {currentY, currentX};
			toCoord = {newY, newX};
			row = {fromCoord, toCoord};

			movesTaken.push_back(row);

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
	int left, right, up, down, left2, right2, up2, down2;
	std::vector<std::vector<std::pair<int, int>>> validRedMoves;

	std::pair<int, int> from;
	std::pair<int, int> to;
	std::vector<std::pair<int, int>> row;
	
	for(int r = 0; r < 8; r++){
		for(int c = 0; c < 8; c++){
			left = c-1;
			right = c+1;
			up = r+1;
			down = r-1;

			left2 = c-2;
			right2 = c+2;
			up2 = r+2;
			down2 = r-2;
			if(board[r][c].type == Piece::RedPawn){
				if(down >= 0 && left >= 0 && board[down][left].type == Piece::Empty){
					from = {r, c};
					to = {down, left};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down >= 0 && right < 8 && board[down][right].type == Piece::Empty){
					from = {r, c};
					to = {down, right};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down2 >= 0 && left2 >= 0 && board[down][left].type == Piece::BlackPawn && board[down2][left2].type == Piece::Empty){
					from = {r, c};
					to = {down2, left2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down2 >= 0 && right2 < 8 && board[down][right].type == Piece::BlackPawn && board[down2][right2].type == Piece::Empty){
					from = {r, c};
					to = {down2, right2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down2 >= 0 && left2 >= 0 && board[down][left].type == Piece::BlackKing && board[down2][left2].type == Piece::Empty){
					from = {r, c};
					to = {down2, left2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down2 >= 0 && right2 < 8 && board[down][right].type == Piece::BlackKing && board[down2][right2].type == Piece::Empty){
					from = {r, c};
					to = {down2, right2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
			}

			// Move set for king piece
			if(board[r][c].type == Piece::RedKing){
				if(up < 8 && left >= 0 && board[up][left].type == Piece::Empty){
					from = {r, c};
					to = {up, left};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(up < 8 && right < 8 && board[up][right].type == Piece::Empty){
					from = {r, c};
					to = {up, right};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down >= 0 && left >= 0 && board[down][left].type == Piece::Empty){
					from = {r, c};
					to = {down, left};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down >= 0 && right < 8 && board[down][right].type == Piece::Empty){
					from = {r, c};
					to = {down, right};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(up2 < 8 && left2 >= 0 && board[up][left].type == Piece::BlackPawn && board[up2][left2].type == Piece::Empty){
					from = {r, c};
					to = {up2, left2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(up2 < 8 && right2 < 8 && board[up][right].type == Piece::BlackPawn && board[up2][right2].type == Piece::Empty){
					from = {r, c};
					to = {up2, right2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down2 >= 0 && left2 >= 0 && board[down][left].type == Piece::BlackPawn && board[down2][left2].type == Piece::Empty){
					from = {r, c};
					to = {down2, left2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down2 >= 0 && right2 < 8 && board[down][right].type == Piece::BlackPawn && board[down2][right2].type == Piece::Empty){
					from = {r, c};
					to = {down2, right2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(up2 < 8 && left2 >= 0 && board[up][left].type == Piece::BlackKing && board[up2][left2].type == Piece::Empty){
					from = {r, c};
					to = {up2, left2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(up2 < 8 && right2 < 8 && board[up][right].type == Piece::BlackKing && board[up2][right2].type == Piece::Empty){
					from = {r, c};
					to = {up2, right2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down2 >= 0 && left2 >= 0 && board[down][left].type == Piece::BlackKing && board[down2][left2].type == Piece::Empty){
					from = {r, c};
					to = {down2, left2};
					row = {from, to};
					validRedMoves.push_back(row);
				}
				if(down2 >= 0 && right2 < 8 && board[down][right].type == Piece::BlackKing && board[down2][right2].type == Piece::Empty){
					from = {r, c};
					to = {down2, right2};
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
