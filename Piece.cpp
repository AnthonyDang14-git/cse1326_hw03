#include "Piece.hpp"

Piece::Piece(Type t)
{
	type = t;
	if(t == Empty){
		square = ' ';
	} else if(t == RedPawn){
		square = 'x';
	} else if(t == BlackPawn){
		square = 'o';
	} else if(t == RedKing){
		square = 'X';
	} else if(t == BlackKing){
		square = 'O';
	}
}

