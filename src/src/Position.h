#if !defined(POSITION_H)
#define POSITION_H

#include <optional>
#include <utility>
#include <string>
#include <sstream>
#include <expected>


class Position {
public:
	using Coordinates = std::pair<int, int>;
	using Move = std::pair<Coordinates, Coordinates>;

	enum class CoordinateError {
		UndefinedError,
		NotACoordinate,
		maxError,
	};

private:
	Coordinates m_coordinates{};

	static std::optional<int> toInt(char c) {
		switch (c) {
		case 'a': return 0;
		case 'b': return 1;
		case 'c': return 2;
		case 'd': return 3;
		case 'e': return 4;
		case 'f': return 5;
		case 'g': return 6;
		case 'h': return 7;
		default: return {};
		}
	}

	static bool isValidCoordinates(const Coordinates& move) {
		return !((move.first < 0) || (move.first > 7) || (move.second < 0) || (move.second > 7));
	}

public:

	Position(Coordinates coord) : m_coordinates{ isValidCoordinates(coord) ? coord : Coordinates{ -1, -1 } } {}

	static auto fromNotation(const std::string& notation) -> std::expected<Move, CoordinateError> {
		Move result{ {'\0', -1} , {'\0', -1} };
		std::stringstream sstr{ notation };

		char col{};
		int row{};
		bool isFirst{ true };

		while (sstr >> col >> row) {

			auto letter{ toInt(col) };
			if (!letter || (row < 1) || (row > 8)) return std::unexpected(CoordinateError::NotACoordinate);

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

	std::optional<std::string> toNotation(const Coordinates& new_coordinates) {
		if (!isValidCoordinates(new_coordinates)) return {};

		std::string notation{};
		notation += static_cast<char>(m_coordinates.first + 'a');
		notation += static_cast<char>(m_coordinates.second + '1');

		notation += static_cast<char>(new_coordinates.first + 'a');
		notation += static_cast<char>(new_coordinates.second + '1');

		return notation;
	}







	friend std::ostream& operator<<(std::ostream& out, const Position& pos) {
		out << '(' << pos.m_coordinates.first << ", " << pos.m_coordinates.second << ')';

		return out;
	}

};







#endif // POSITION_H