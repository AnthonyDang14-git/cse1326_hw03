#pragma once

class Piece
{
	public:
		int x, y;
		char square;

		Piece(int newX, int newY, char color);

		void promote(Piece& p);

		~Piece() = default;
};
