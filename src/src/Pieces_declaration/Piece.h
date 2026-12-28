#if !defined(PIECE_H)
#define PIECE_H

#include "../Position.h"
#include <iostream>
#include <string_view>
#include <array>

class Board;

using namespace std::literals;

class Piece {
public:
	enum class PieceType {
		unknown,
		pawn,
		rook,
		knight,
		bishop,
		queen,
		king,
		max_piece,
	};

	enum class Color {
		unknown_color,
		white,
		black,
		max_color,
	};

private:
	Position m_position{};
	Color m_color{};
	bool m_hasMoved{ false };

	

	static constexpr std::array piece_types{ "unknown"sv, "pawn"sv, "rook"sv, "knight"sv, "bishop"sv, "queen"sv, "king"sv };
	static_assert(piece_types.size() == static_cast<std::size_t>(PieceType::max_piece) && "Piece: array _piece_types_ does not cover all the pieces types");

	static constexpr std::array piece_colors{ "unknown_color"sv, "white"sv, "black"sv };
	static_assert(piece_colors.size() == static_cast<std::size_t>(Color::max_color) && "Piece: array _piece_colors_ does not cover all the pieces colors");
	

public:

	Piece(Position pos, Color color) : m_position{ pos }, m_color{ color } {}

	virtual bool isLegalMove(const Board&, const Position::Coordinates&) const = 0;

	void makeAMove(const Position::Coordinates& new_coordinates) {
		if (!Position::isValidCoordinates(new_coordinates)) return;

		setCoordinate(new_coordinates);
		set_hasMoved(true);
	}

	// для записи ходов в файл или в консоль
	virtual std::string_view getType() const = 0;
	std::string_view getColor() const { return strColor(m_color); }

	Position::Coordinates getCoordinates() const { return m_position.getCoord(); }
	void setCoordinate(const Position::Coordinates& new_coordinates) { m_position = Position{ new_coordinates }; }

	virtual ~Piece() = default;

	bool hasMoved() const { return m_hasMoved; };
	void set_hasMoved(bool hasMoved) { m_hasMoved = hasMoved; }

	// для проверки цвета и типа
	Color color() const { return m_color; }
	virtual PieceType type() const = 0;


	friend std::string_view strType(PieceType type);
	friend std::string_view strColor(Color color);

};


inline std::string_view strType(Piece::PieceType type) {
	return Piece::piece_types[static_cast<std::size_t>(type)];
}

inline std::string_view strColor(Piece::Color color) {
	return Piece::piece_colors[static_cast<std::size_t>(color)];
}


inline Piece::Color operator!(Piece::Color color) { return (color == Piece::Color::white ? Piece::Color::black : (color == Piece::Color::black ? Piece::Color::white : Piece::Color::unknown_color)); }


#endif