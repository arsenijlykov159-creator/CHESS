#if !defined(BOARD_H)
#define BOARD_H

#include <array>
#include <memory>
#include "Piece.h"
#include "Position.h"





class Board {
public:
	static constexpr std::size_t board_width{ 8 };

	using Data = std::array<std::unique_ptr<Piece>, board_width * board_width>;

	

private:
	Data m_data{};

public:
	Board() = default;

	//void set() {
	//	m_data[0] = std::make_unique<
	//}

	bool hasPiece(const Position::Coordinates& coordinates) const { return m_data[static_cast<std::size_t>(coordinates.first * board_width + coordinates.second)] != nullptr; }
};







#endif // BOARD_H