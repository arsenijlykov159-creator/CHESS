#if !defined(ROOK_H)
#define ROOK_H

#include "Piece.h"
#include "Board.h"
#include <cmath>



class Rook final : public Piece {
private:
	bool m_hasMoved{};

public:

	Rook(Position pos, Color color) : Piece(pos, color) {}

	~Rook() override = default;

	std::string_view getType() const override { return strType(PieceType::rook); }

	bool isLegalMove(const Board& board, const Position::Coordinates& coordinates) const override {
		if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

		auto diffX{ coordinates.first - Piece::getCoordinates().first };
		auto diffY{ coordinates.second - Piece::getCoordinates().second };

		if (diffX == 0 && diffY == 0) return false;
		if (diffX != 0 && diffY != 0) return false;

		int i{ Piece::getCoordinates().first };
		int i_sign{ diffX >= 0 ? (diffX == 0 ? 0 : 1) : -1};
		int j{ Piece::getCoordinates().second };
		int j_sign{ diffY >= 0 ? (diffY == 0 ? 0 : 1) : -1};

		while (std::abs(diffX + diffY) > 1) {
			i += i_sign;
			j += j_sign;

			if (board.hasPiece(Position::Coordinates{ i, j })) return false;
			diffX -= i_sign;
			diffY -= j_sign;
		}

		return true;
	}

	void makeAMove(const Position::Coordinates& new_coordinates) override {
		Piece::makeAMove(new_coordinates);

		m_hasMoved = true;
	}

};









#endif