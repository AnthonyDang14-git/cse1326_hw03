#include "Player.hpp"

#include <stdio.h>
#include <vector>
#include <utility>
#include <cstdlib>
#include <cctype>
#include <cstring>

void Player::move(std::array<std::array<Piece, 8>, 8>& board, std::vector<std::vector<std::pair<int, int>>>& movesTaken)
{
	while(1)
	{
		char from[8];
		char to[8];
		printf("Black to move\n");
		printf("Enter move (e.g., A3 B4): ");
		char line[64];
		if(!fgets(line, sizeof(line), stdin)){
			printf("Input Error\n");
			continue;
		}

		if(strncmp(line, "stop", 4) == 0){
			printf("Game stopped\n");
			exit(0);
		}

		char from1, from2, to1, to2;
		if(sscanf(line, " %c%c %c%c", &from1, &from2, &to1, &to2) != 4){
			printf("Invalid input\n");
			continue;
		}

		from[0] = from1; from[1] = from2;
		to[0] = to1; to[1] = to2;

		currentX = from[0] - 'A'; // converts 'A' to 0, 'B' to 1, etc.
		currentY = from[1] - '0' - 1; // converts '1' to 0, '2' to 1, etc.

		newX = to[0] - 'A'; // converts 'A' to 0, 'B' to 1, etc.
		newY = to[1] - '0' - 1; // converts '1' to 0, '2' to 1, etc.
	
		if(currentX >= 0 && currentX < 8 && currentY >= 0 && currentY < 8 && newX >= 0 && newX < 8 && newY >= 0 && newY < 8){
			if(isValidMove(board, currentX, currentY, newX, newY)){
				if(board[currentY][currentX].type == Piece::BlackPawn && newY == 7){
					// Promote black pawn to king
					board[currentY][currentX].type = Piece::BlackKing;
					board[currentY][currentX].square = 'O';
				}

				if(newX == currentX + 2 && newY == currentY + 2){
					// Capture move up right 
					board[currentY + 1][currentX + 1].type = Piece::Empty;
					board[currentY + 1][currentX + 1].square = ' ';
				} else if(newX == currentX - 2 && newY == currentY + 2){
					// Capture move up left 
					board[currentY + 1][currentX - 1].type = Piece::Empty;
					board[currentY + 1][currentX - 1].square = ' ';
				} else if(newX == currentX + 2 && newY == currentY - 2){
					// Capture move down right 
					board[currentY - 1][currentX + 1].type = Piece::Empty;
					board[currentY - 1][currentX + 1].square = ' ';
				} else if(newX == currentX - 2 && newY == currentY - 2){
					// Capture move up left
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
	int left, right, up, down, left2, right2, up2, down2;
	std::vector<std::vector<std::pair<int, int>>> validBlackMoves;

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

			if(board[r][c].type == Piece::BlackPawn){
				// up left
				if(up < 8 && left >= 0 && board[up][left].type == Piece::Empty){
					from = {r, c};
					to = {up, left};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				// up right
				if(up < 8 && right < 8 && board[up][right].type == Piece::Empty){
					from = {r, c};
					to = {up, right};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				// eat up left
				if(up2 < 8 && left2 >=0 && (board[up][left].type == Piece::RedPawn || board[up][left].type == Piece::RedKing) && board[up2][left2].type == Piece::Empty){
					from = {r, c};
					to = {up2, left2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				// eat up right
				if(up2 < 8 && right2 < 8 && (board[up][right].type == Piece::RedPawn || board[up][right].type == Piece::RedKing) && board[up2][right2].type == Piece::Empty){
					from = {r, c};
					to = {up2, right2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
			}

			// Checks moves for king pieces
			if(board[r][c].type == Piece::BlackKing){
				if(up < 8 && left >= 0 && board[up][left].type == Piece::Empty){
					from = {r, c};
					to = {up, left};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(up < 8 && right < 8 && board[up][right].type == Piece::Empty){
					from = {r, c};
					to = {up, right};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(down >= 0 && left >= 0 && board[down][left].type == Piece::Empty){
					from = {r, c};
					to = {down, left};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(down >= 0 && right < 8 && board[down][right].type == Piece::Empty){
					from = {r, c};
					to = {down, right};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(up2 < 8 && left2 >= 0 && board[up][left].type == Piece::RedPawn && board[up2][left2].type == Piece::Empty){
					from = {r, c};
					to = {up2, left2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(up2 < 8 && right2 < 8 && board[up][right].type == Piece::RedPawn && board[up2][right2].type == Piece::Empty){
					from = {r, c};
					to = {up2, right2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(down2 >= 0 && left2 >= 0 && board[down][left].type == Piece::RedPawn && board[down2][left2].type == Piece::Empty){
					from = {r, c};
					to = {down2, left2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(down2 >= 0 && right2 < 8 && board[down][right].type == Piece::RedPawn && board[down2][right2].type == Piece::Empty){
					from = {r, c};
					to = {down2, right2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(up2 < 8 && left2 >= 0 && board[up][left].type == Piece::RedKing && board[up2][left2].type == Piece::Empty){
					from = {r, c};
					to = {up2, left2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(up2 < 8 && right2 < 8 && board[up][right].type == Piece::RedKing && board[up2][right2].type == Piece::Empty){
					from = {r, c};
					to = {up2, right2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(down2 >= 0 && left2 >= 0 && board[down][left].type == Piece::RedKing && board[down2][left2].type == Piece::Empty){
					from = {r, c};
					to = {down2, left2};
					row = {from, to};
					validBlackMoves.push_back(row);
				}
				if(down2 >= 0 && right2 < 8 && board[down][right].type == Piece::RedKing && board[down2][right2].type == Piece::Empty){
					from = {r, c};
					to = {down2, right2};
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

