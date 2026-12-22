#if !defined(KNIGHT_H)
#define KNIGHT_H

#include <cmath>
#include "Piece.h"


class Board;


class Knight final : public Piece {
public:

	Knight(Position pos, Color color) : Piece(pos, color) {}

	~Knight() override = default;

	std::string_view getType() const override { return strType(PieceType::knight); }

	PieceType type() const override { return PieceType::knight; }

	bool isLegalMove(const Board&, const Position::Coordinates& coordinates) const override;

};



#endif // KNIGHT_H