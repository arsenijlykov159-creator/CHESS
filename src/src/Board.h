#if !defined(BOARD_H)
#define BOARD_H

#include <array>
#include <memory>
#include <utility>
#include <optional>
#include <vector>

#include "Pieces_declaration/Piece.h"
#include "Pieces_declaration/Pawn.h"
#include "Pieces_declaration/Rook.h"
#include "Pieces_declaration/Knight.h"
#include "Pieces_declaration/Bishop.h"
#include "Pieces_declaration/Queen.h"
#include "Pieces_declaration/King.h"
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

	enum class AfterMove {
		Quite,
		Mate,
		Check,
		Stalemate,
		max_AfterMove,
	};

private:
	friend class Analyzer;

	Data m_data{};
	Piece::Color m_current_color{ Piece::Color::white };

	Position::Move m_last_move{};


	static PiecePtr createPiece(Piece::PieceType type, Position pos, Piece::Color color);
	static PiecePtr createPiece(const Piece* ptr);

	static Position::Coordinates inWhatSideCastle(const Position::Move& move);

	Position::Coordinates getKing(Piece::Color color) const;

	bool isUnderAtack(Position::Coordinates coordinates, Piece::Color color) const;

	bool isKingInCheck(Piece::Color color) const;

	bool isCheckMate(Piece::Color color) { return (isKingInCheck(color) && !hasAnyMove(color)); }

	bool isStalemate(Piece::Color color) { return !isKingInCheck(color) && !hasAnyMove(color); }

	bool hasAnyMove(Piece::Color color);


public:

	Board() = default;

	void setByDefault();


	const Data& get() const { return m_data; }

	Piece::Color currentColor() const { return m_current_color; }
	Position::Move lastMove() const { return m_last_move; }

	bool isCastle(const Position::Move& move) const;

	bool isEnPassant(const Position::Move& move) const;

	bool isMoveCorrect(Position::Move move) const;

	std::optional<Board::AfterMove> makeMove(Position::Move move);
	
	void UnDo(const Position::Move& last_move, bool wasCastle, bool wasEnPassant, PiecePtr eatenPiece, bool prev_hasMoved);

	bool hasPiece(const Position::Coordinates& coordinates) const;

	const Piece* getPiecePtr(const Position::Coordinates& coordinates) const;
	const Piece* getPiecePtr(int index) const;
};


inline int index(int i, int j) { return i + j * Board::board_width; }
inline int index(Position::Coordinates coordinates) { return index(coordinates.X, coordinates.Y); }




#endif // BOARD_H