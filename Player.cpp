#include "Player.hpp"

#include <stdio.h>
#include <string>
#include <cstdlib>

void Player::move(std::array<std::array<Piece, 8>, 8>& board, int row, int col)
{
	while(1)
	{
		char from[2];
		char to[2];
		printf("Example: A3 B4\n");
		fscanf(stdin, "%s %s", from, to);

		currentX = from[0] - 'A'; // converts 'A' to 0, 'B' to 1, etc.
		currentY = from[1] - '0' - 1; // converts '1' to 0, '2' to 1, etc.

		newX = to[0] - 'A'; // converts 'A' to 0, 'B' to 1, etc.
		newY = to[1] - '0' - 1; // converts '1' to 0, '2' to 1, etc.
	
		if(currentX >= 0 && currentX <= 7 && currentY >= 0 && currentY <= 7 && newX >= 0 && newX <= 7 && newY >= 0 && newY <= 7){
			if(isValidMove(board, currentX, currentY, newX, newY)){
				board[newY][newX].square = board[currentY][currentX].square;
				board[currentY][currentX].square = ' ';
				
				printf("\n\n\n");
				break;
			}
		} else {
			printf("Invalid input. Try again");
		}
	}
}

bool Player::isValidMove(std::array<std::array<Piece, 8>, 8>& board, int& currentX, int& currentY, int& newX, int& newY)
{
	return 1;
}

