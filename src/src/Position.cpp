#include "Position.h"



auto Position::fromNotation(const std::string& notation) -> std::expected<Position::Move, Position::CoordinateError> {
	Position::Move result{ { '\0', -1 } ,{ '\0', -1 } };
	std::stringstream sstr{ notation };

	char col{};
	int row{};
	bool isFirst{ true };

	while (sstr >> col >> row) {

		auto letter{ Position::toInt(col) };
		if (!letter || (row < 1) || (row > 8)) return std::unexpected(Position::CoordinateError::NotACoordinate);

		if (isFirst) {
			result.first = { letter.value(), row - 1 };
			isFirst = false;
		}
		else {
			result.second = { letter.value(), row - 1 };
			break;
		}
	}

	if (result.second == Coordinates{ '\0', -1 }) return std::unexpected(CoordinateError::NotACoordinate);

	char extra{};
	if (sstr >> extra) return std::unexpected(CoordinateError::UndefinedError);

	return result;
}



std::optional<std::string> Position::toNotation(const Position::Coordinates& new_coordinates) {
	if (!Position::isValidCoordinates(new_coordinates)) return {};

	std::string notation{};
	notation += static_cast<char>(m_coordinates.first + 'a');
	notation += static_cast<char>(m_coordinates.second + '1');

	notation += static_cast<char>(new_coordinates.first + 'a');
	notation += static_cast<char>(new_coordinates.second + '1');

	return notation;
}



std::ostream& operator<<(std::ostream& out, const Position::Coordinates& coord) {
	out << '(' << coord.first << ", " << coord.second << ')';

	return out;
}



std::ostream& operator<<(std::ostream& out, const Position& pos) {
	out << pos.m_coordinates;

	return out;
}



std::ostream& operator<<(std::ostream& out, const Position::Move& pair) {
	out << pair.first << '\n' << pair.second;

	return out;
}