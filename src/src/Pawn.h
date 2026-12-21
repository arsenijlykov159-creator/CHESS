#if !defined(PAWN_H)
#define PAWN_H

#include "Piece.h"
#include <cmath>
#include "Board.h"



class Pawn final : public Piece {
private:
	bool m_hasMoved{};

public:

	Pawn(Position pos, Color color) : Piece(pos, color) {}

	~Pawn() override = default;

	std::string_view getType() const override { return strType(PieceType::pawn); }

	bool isLegalMove(const Board& board, const Position::Coordinates& coordinates) const override {
		if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

		auto diffX{ coordinates.first - Piece::getCoordinates().first };
		auto diffY{ coordinates.second - Piece::getCoordinates().second };

		if (diffX != 0 || diffY < 1 || diffY > 2) return false;
		if (diffY == 2 && m_hasMoved) return false;

		int i{ Piece::getCoordinates().first };
		int j{ Piece::getCoordinates().second };
		int sign_j{ diffY >= 0 ? 1 : -1 };

		if (board.hasPiece(Position::Coordinates{ i, j += sign_j })) return false;
		if (diffY == 2 && board.hasPiece(Position::Coordinates{ i, j += sign_j })) return false;

		return true;
	}

	void makeAMove(const Position::Coordinates& new_coordinates) override {
		Piece::makeAMove(new_coordinates);

		m_hasMoved = true;
	}

};





#endif // PAWN_H