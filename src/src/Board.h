#if !defined(BOARD_H)
#define BOARD_H

#include <array>
#include <memory>
#include <utility>

#include "Piece.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"
#include "Position.h"





class Board {
public:
	static constexpr int board_width{ 8 };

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


	static constexpr std::array white_icons{ "wP", "wR", "wK", "wB", "wQ", "WK" };
	static constexpr std::array black_icons{ "bP", "bR", "bK", "bB", "bQ", "BK" };

	static PiecePtr createPiece(Piece::PieceType type, Position pos, Piece::Color color);

	bool isCastle(const Position::Move& move) const;

	static Position::Coordinates inWhatSideCastle(const Position::Move& move);

public:
	Board() = default;

	void setByDefault();

	void draw() const;





	bool isMoveCorrect(Position::Move move);

	bool makeMove(Position::Move move);

	bool hasPiece(const Position::Coordinates& coordinates) const { return m_data[static_cast<std::size_t>(coordinates.first + board_width * coordinates.second)] != nullptr; }

	const Piece* getPiecePtr(const Position::Coordinates& coordinates) const { return m_data[static_cast<std::size_t>(coordinates.first + board_width * coordinates.second)].get(); }
};







#endif // BOARD_H