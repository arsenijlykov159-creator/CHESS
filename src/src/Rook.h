#if !defined(ROOK_H)
#define ROOK_H

#include <cmath>
#include "Piece.h"


class Board;


class Rook final : public Piece {
private:
	bool m_hasMoved{};

public:

	Rook(Position pos, Color color) : Piece(pos, color) {}

	~Rook() override = default;

	std::string_view getType() const override { return strType(PieceType::rook); }

	PieceType type() const override { return PieceType::rook; }

	bool isLegalMove(const Board& board, const Position::Coordinates& coordinates) const override;

	void makeAMove(const Position::Coordinates& new_coordinates) override;

	bool hasMoved() const override { return m_hasMoved; }

};









#endif