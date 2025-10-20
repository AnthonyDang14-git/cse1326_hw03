#pragma once

class Piece
{
	public:
		enum Type { Empty, RedPawn, BlackPawn, RedKing, BlackKing } type;
		char square;

		Piece(Type t);
		~Piece() = default;
};
