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


public:

	explicit Position(Coordinates coord = std::pair{ -1, -1 }) : m_coordinates{isValidCoordinates(coord) ? coord : Coordinates{-1, -1}} {}

	static auto fromNotation(const std::string& notation) -> std::expected<Move, CoordinateError>;

	std::optional<std::string> toNotation(const Coordinates& new_coordinates);

	static bool isValidCoordinates(const Coordinates& move) { return !((move.first < 0) || (move.first > 7) || (move.second < 0) || (move.second > 7)); }


	Coordinates getCoord() const { return m_coordinates; }

	friend std::ostream& operator<<(std::ostream& out, const Position& pos);

};


std::ostream& operator<<(std::ostream& out, const Position::Coordinates& coord);

std::ostream& operator<<(std::ostream& out, const Position::Move& pair);


#endif // POSITION_H