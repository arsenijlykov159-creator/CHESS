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

	enum class CoordinateError {
		UndefinedError,
		NotACoordinate,
		maxError,
	};

private:
	Coordinates m_coordinates{};

	//constexpr static std::size_t moveLength{ 4 };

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

public:

	Position(int X, int Y) : m_coordinates{ X, Y } {};

	static auto fromNotation(const std::string& notation) -> std::expected<std::pair<Coordinates, Coordinates>, CoordinateError> {
		std::pair<Coordinates, Coordinates> result{ {'\0', -1} , {'\0', -1} };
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
};







#endif // POSITION_H