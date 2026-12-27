#if !defined(KING_H)
#define KING_H

#include <cmath>
#include "Piece.h"


class Board;


class King final : public Piece {

public:

	King(Position pos, Color color) : Piece(pos, color) {}

	~King() override = default;

	std::string_view getType() const override { return strType(PieceType::king); }

	PieceType type() const override { return PieceType::king; }

	bool isLegalMove(const Board& board, const Position::Coordinates& coordinates) const override;

	//void makeAMove(const Position::Coordinates& new_coordinates) override {
	//	Piece::makeAMove(new_coordinates);
	//	Piece::set_hasMoved(true);
	//}

};



#endif // KING_H