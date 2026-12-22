#if !defined(PAWN_H)
#define PAWN_H

#include <cmath>
#include "Piece.h"


class Board;


class Pawn final : public Piece {
private:
	bool m_hasMoved{ false };

public:

	Pawn(Position pos, Color color) : Piece(pos, color) {}

	~Pawn() override = default;

	std::string_view getType() const override { return strType(PieceType::pawn); }

	PieceType type() const override { return PieceType::pawn; }

	bool isLegalMove(const Board& board, const Position::Coordinates& coordinates) const override;

	void makeAMove(const Position::Coordinates& new_coordinates) override;

};



#endif // PAWN_H