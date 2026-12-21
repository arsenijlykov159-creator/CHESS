#if !defined(BOARD_H)
#define BOARD_H

#include <array>
#include <memory>
#include "Piece.h"
#include "Position.h"





class Board {
public:
	static constexpr std::size_t board_width{ 8 };

	using PiecePtr = std::unique_ptr<Piece>;

	using Data = std::array<PiecePtr, board_width * board_width>;

	struct Pieces_position {
		static constexpr Position::Coordinates WHITE_KING{ 4, 0 };
		static constexpr Position::Coordinates WHITE_ROOK_QS{ 0, 0 };
		static constexpr Position::Coordinates WHITE_ROOK{ 7, 0 };

		static constexpr Position::Coordinates BLACK_KING{ 4, 7 };
		static constexpr Position::Coordinates BLACK_ROOK_QS{ 0, 7 };
		static constexpr Position::Coordinates BLACK_ROOK{ 7, 7 };
	};

private:
	Data m_data{};

public:
	Board() = default;

	//void set() {
	//	m_data[0] = std::make_unique<
	//}

	bool hasPiece(const Position::Coordinates& coordinates) const { return m_data[static_cast<std::size_t>(coordinates.first * board_width + coordinates.second)] != nullptr; }

	const Piece* getPiecePtr(const Position::Coordinates& coordinates) const { return m_data[static_cast<std::size_t>(coordinates.first * board_width + coordinates.second)].get(); }
};







#endif // BOARD_H