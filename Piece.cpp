#include "Piece.hpp"

Piece::Piece(int newX, int newY, char color)
{
	x = newX;
	y = newY;
	square = color;
}

void Piece::promote(Piece& p)
{
	if(p.square == 'x'){
		p.square = 'X';
	} else if(p.square == 'o'){
		p.square = 'O';
	}	
}

