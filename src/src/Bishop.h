#if !defined(BISHOP_H)
#define BISHOP_H

#include <cmath>
#include "Piece.h"


class Board;


class Bishop final : public Piece {
public:

	Bishop(Position pos, Color color) : Piece(pos, color) {}

	~Bishop() override = default;

	std::string_view getType() const override { return strType(PieceType::bishop); }

	PieceType type() const override { return PieceType::bishop; }

	bool isLegalMove(const Board& board, const Position::Coordinates& coordinates) const override;

};



#endif // BISHOP_H