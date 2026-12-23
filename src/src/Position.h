#if !defined(POSITION_H)
#define POSITION_H

#include <optional>
#include <utility>
#include <string>
#include <sstream>
#include <expected>


class Position {
public:
	//using Coordinates = std::pair<int, int>;
	//using Move = std::pair<Coordinates, Coordinates>;

	struct Coordinates {
		int X{};
		int Y{};
	};

	struct Move {
		Coordinates from{};
		Coordinates to{};
	};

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

	explicit Position(Coordinates coord = { -1, -1 }) : m_coordinates{isValidCoordinates(coord) ? coord : Coordinates{-1, -1}} {}

	static auto fromNotation(const std::string& notation) -> std::expected<Move, CoordinateError>;

	std::optional<std::string> toNotation(const Coordinates& new_coordinates);

	static bool isValidCoordinates(const Coordinates& coordinates) { return !((coordinates.X < 0) || (coordinates.X > 7) || (coordinates.Y < 0) || (coordinates.Y > 7)); }


	Coordinates getCoord() const { return m_coordinates; }

	friend std::ostream& operator<<(std::ostream& out, const Position& pos);

};


inline bool operator==(const Position::Coordinates& first, const Position::Coordinates& second) { return (first.X == second.X && first.Y == second.Y); }

inline bool operator==(const Position::Move& first, const Position::Move& second) { return (first.from == second.from && first.to == second.to); }

std::ostream& operator<<(std::ostream& out, const Position::Coordinates& coord);

std::ostream& operator<<(std::ostream& out, const Position::Move& pair);


#endif // POSITION_H