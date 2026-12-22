#if !defined(QUEEN_H)
#define QUEEN_H

#include <cmath>
#include "Piece.h"


class Board;


class Queen final : public Piece {
public:

	Queen(Position pos, Color color) : Piece(pos, color) {}

	~Queen() override = default;

	std::string_view getType() const override { return strType(PieceType::queen); }

	PieceType type() const override { return PieceType::queen; }

	bool isLegalMove(const Board& board, const Position::Coordinates& coordinates) const override;

};



#endif // QUEEN_H