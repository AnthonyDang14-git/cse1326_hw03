#include "Board.hpp"
#include "ConsoleDisplay.hpp"

#include <array>
#include <cstdio>

void ConsoleDisplay::printBoard(std::array<std::array<Piece, 8>, 8>& board, int row, int col)
{
	printf("  +---+---+---+---+---+---+---+---+\n");
	printf("8 | %c | %c | %c | %c | %c | %c | %c | %c |\n", board[7][0].square, board[7][1].square, board[7][2].square, board[7][3].square, board[7][4].square, board[7][5].square, board[7][6].square, board[7][7].square);
	printf("  +---+---+---+---+---+---+---+---+\n");
	printf("7 | %c | %c | %c | %c | %c | %c | %c | %c |\n", board[6][0].square, board[6][1].square, board[6][2].square, board[6][3].square, board[6][4].square, board[6][5].square, board[6][6].square, board[6][7].square);
	printf("  +---+---+---+---+---+---+---+---+\n");
	printf("6 | %c | %c | %c | %c | %c | %c | %c | %c |\n", board[5][0].square, board[5][1].square, board[5][2].square, board[5][3].square, board[5][4].square, board[5][5].square, board[5][6].square, board[5][7].square);
	printf("  +---+---+---+---+---+---+---+---+\n");
	printf("5 | %c | %c | %c | %c | %c | %c | %c | %c |\n", board[4][0].square, board[4][1].square, board[4][2].square, board[4][3].square, board[4][4].square, board[4][5].square, board[4][6].square, board[4][7].square);
	printf("  +---+---+---+---+---+---+---+---+\n");
	printf("4 | %c | %c | %c | %c | %c | %c | %c | %c |\n", board[3][0].square, board[3][1].square, board[3][2].square, board[3][3].square, board[3][4].square, board[3][5].square, board[3][6].square, board[3][7].square);
	printf("  +---+---+---+---+---+---+---+---+\n");
	printf("3 | %c | %c | %c | %c | %c | %c | %c | %c |\n", board[2][0].square, board[2][1].square, board[2][2].square, board[2][3].square, board[2][4].square, board[2][5].square, board[2][6].square, board[2][7].square);
	printf("  +---+---+---+---+---+---+---+---+\n");
	printf("2 | %c | %c | %c | %c | %c | %c | %c | %c |\n", board[1][0].square, board[1][1].square, board[1][2].square, board[1][3].square, board[1][4].square, board[1][5].square, board[1][6].square, board[1][7].square);
	printf("  +---+---+---+---+---+---+---+---+\n");
	printf("1 | %c | %c | %c | %c | %c | %c | %c | %c |\n", board[0][0].square, board[0][1].square, board[0][2].square, board[0][3].square, board[0][4].square, board[0][5].square, board[0][6].square, board[0][7].square);
	printf("  +---+---+---+---+---+---+---+---+\n");
	printf("    A   B   C   D   E   F   G   H  \n");
}

bool ConsoleDisplay::gameWon(std::array<std::array<Piece, 8>, 8>& board, std::vector<std::vector<std::pair<int, int>>>& movesTaken)
{
    // Check if one player has won the game
	int redCount = 0;
	int blackCount = 0;

    for(int i = 0; i < 8; i++)
    {
        for(int j = 0; j < 8; j++)
        {
            if(board[i][j].type == Piece::RedPawn || board[i][j].type == Piece::RedKing)
                redCount++;
            if(board[i][j].type == Piece::BlackPawn || board[i][j].type == Piece::BlackKing)
                blackCount++;
        }
    }

	if(!redCount){
		printf("Black player wins!\n");

		for(auto move : movesTaken){
			printf("From: (%c, %d) To: (%c, %d)\n", move[0].second + 'A', move[0].first + 1, move[1].second + 'A', move[1].first + 1);
		}
		return 1;
	}

	if(!blackCount){
		printf("Red player wins!\n");

		for(auto move : movesTaken){
			printf("From: (%c, %d) To: (%c, %d)\n", move[0].second + 'A', move[0].first + 1, move[1].second + 'A', move[1].first + 1);
		}
		return 1;	
	}

    return 0;
}
