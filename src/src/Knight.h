#if !defined(KNIGHT_H)
#define KNIGHT_H

#include "Piece.h"
#include <cmath>



class Knight final : public Piece {
public:

	Knight(Position pos, Color color) : Piece(pos, color) {}

	~Knight() override = default;

	std::string_view getType() const override { return strType(PieceType::knight); }

	bool isLegalMove(const Board&, const Position::Coordinates& coordinates) const override {
		if (!Position::isValidCoordinates(coordinates) || !Position::isValidCoordinates(Piece::getCoordinates())) return false;

		std::cout << Piece::getCoordinates() << '\n';

		auto diffX{ std::abs(coordinates.first - Piece::getCoordinates().first) };
		auto diffY{ std::abs(coordinates.second - Piece::getCoordinates().second) };

		return (diffX == 1 && diffY == 2) || (diffX == 2 && diffY == 1);
	}

};






#endif // KNIGHT_H