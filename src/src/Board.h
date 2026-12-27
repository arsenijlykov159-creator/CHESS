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

private:
	Data m_data{};
	Piece::Color m_current_color{ Piece::Color::white };

	Position::Move m_last_move{};


	static constexpr std::array white_icons{ "wP", "wR", "wK", "wB", "wQ", "WK" };
	static constexpr std::array black_icons{ "bP", "bR", "bK", "bB", "bQ", "BK" };


	static PiecePtr createPiece(Piece::PieceType type, Position pos, Piece::Color color);
	//static PiecePtr createPiece(const Piece* piece) { return createPiece(piece->type(), Position{ piece->getCoordinates() }, piece->color()); }

	bool isCastle(const Position::Move& move) const;

	bool isEnPassant(const Position::Move& move) const;

	static Position::Coordinates inWhatSideCastle(const Position::Move& move);

	Position::Coordinates getKing(Piece::Color color) const;

	void UnDo(const Position::Move& last_move, PiecePtr eatenPiece, bool prev_hasMoved) {
		using enum Piece::PieceType;

		auto from_index{ last_move.from.X + last_move.from.Y * board_width };
		auto to_index{ last_move.to.X + last_move.to.Y * board_width };
		m_data[from_index] = std::move(m_data[to_index]);
		m_data[to_index] = std::move(eatenPiece);

		m_data[from_index]->setCoordinate(last_move.from);
		m_data[from_index]->set_hasMoved(prev_hasMoved);
	}

	bool isUnderAtack(Position::Coordinates coordinates, Piece::Color color) const;

	//std::vector<const Piece*> allPiecesCanMoveTo(const Position::Coordinates& coordinates, Piece::Color color) const;

	// будем считать диагональ нижней (down), если при движении вправо координата Y уменьшается; если увеличивается - диагональ верхняя (up)
	// будем считать, что фигура сверху (top) короля, если она на одной диагонали с ним, но выше, иначе - фигура снизу короля (bottom)
	// если фигура на одной вертикали (vertical) или горизонтали (horizontal) с королем, обозначения аналогичные
	//enum class SameLine {
	//	NotInSameEmptyLine,
	//	DownTop,
	//	DownBottom,
	//	UpTop,
	//	UpBottom,
	//	VerticalTop,
	//	VerticalBottom,
	//	HorizontalTop,
	//	HorizontalBottom,
	//	max_SameLine,
	//};

	

public:
	Board() = default;

	void setByDefault();

	void draw() const;

	//SameLine isInSameEmptyLineWithKing(const Position::Coordinates& coordinates);
	//std::string_view str(Board::SameLine sl) const;

	enum class AfterMove {
		Quite,
		Mate,
		Check,
		Stalemate,
		max_AfterMove,
	};
	

	bool isMoveCorrect(Position::Move move) const;

	std::optional<Board::AfterMove> makeMove(Position::Move move);

	bool hasPiece(const Position::Coordinates& coordinates) const;

	const Piece* getPiecePtr(const Position::Coordinates& coordinates) const;
	const Piece* getPiecePtr(int index) const {
		if (index >= board_width * board_width || index < 0) return nullptr;
		return getPiecePtr({ index % board_width, index / board_width }); 
	}

	bool isKingInCheck(Piece::Color color) const;

	bool isCheckMate(Piece::Color color);
};







#endif // BOARD_H