#if !defined(ANALYZER_H)
#define ANALYZER_H

#include <array>

#include "../Board.h"
#include "../Pieces_declaration/Piece.h"



class Analyzer {
private:
	static constexpr std::array pawn_evaluation{
		0,  0,  0,  0,  0,  0,  0,  0,
		5, 10, 10,-20,-20, 10, 10,  5,
		5, -5,-10,  0,  0,-10, -5,  5,
		0,  0,  0, 20, 20,  0,  0,  0,
		5,  5, 10, 25, 25, 10,  5,  5,
		10, 10, 20, 30, 30, 20, 10, 10,
		50, 50, 50, 50, 50, 50, 50, 50,
		0,  0,  0,  0,  0,  0,  0,  0
	};

	static constexpr std::array rook_evaluation{
		0,  0,  0,  5,  5,  0,  0,  0,
		-5,  0,  0,  0,  0,  0,  0, -5,
		-5,  0,  0,  0,  0,  0,  0, -5,
		-5,  0,  0,  0,  0,  0,  0, -5,
		-5,  0,  0,  0,  0,  0,  0, -5,
		-5,  0,  0,  0,  0,  0,  0, -5,
		5, 10, 10, 10, 10, 10, 10,  5,
		0,  0,  0,  0,  0,  0,  0,  0
	};

	static constexpr std::array knight_evaluation{
		-50,-40,-30,-30,-30,-30,-40,-50,
		-40,-20,  0,  5,  5,  0,-20,-40,
		-30,  5, 10, 15, 15, 10,  5,-30,
		-30,  0, 15, 20, 20, 15,  0,-30,
		-30,  5, 15, 20, 20, 15,  5,-30,
		-30,  0, 10, 15, 15, 10,  0,-30,
		-40,-20,  0,  0,  0,  0,-20,-40,
		-50,-40,-30,-30,-30,-30,-40,-50
	};

	static constexpr std::array bishop_evaluation{
		-20,-10,-10,-10,-10,-10,-10,-20,
		-10,  5,  0,  0,  0,  0,  5,-10,
		-10, 10, 10, 10, 10, 10, 10,-10,
		-10,  0, 10, 10, 10, 10,  0,-10,
		-10,  5,  5, 10, 10,  5,  5,-10,
		-10,  0,  5, 10, 10,  5,  0,-10,
		-10,  0,  0,  0,  0,  0,  0,-10,
		-20,-10,-10,-10,-10,-10,-10,-20
	};

	static constexpr std::array queen_evaluation{
		-20,-10,-10, -5, -5,-10,-10,-20,
		-10,  0,  5,  0,  0,  0,  0,-10,
		-10,  5,  5,  5,  5,  5,  0,-10,
		0,  0,  5,  5,  5,  5,  0, -5,
		-5,  0,  5,  5,  5,  5,  0, -5,
		-10,  0,  5,  5,  5,  5,  0,-10,
		-10,  0,  0,  0,  0,  0,  0,-10,
		-20,-10,-10, -5, -5,-10,-10,-20
	};

	static constexpr std::array king_evaluation_start{
		20, 30, 10,  0,  0, 10, 30, 20,
		20, 20,  0,  0,  0,  0, 20, 20,
		-10,-20,-20,-20,-20,-20,-20,-10,
		-20,-30,-30,-40,-40,-30,-30,-20,
		-30,-40,-40,-50,-50,-40,-40,-30,
		-30,-40,-40,-50,-50,-40,-40,-30,
		-30,-40,-40,-50,-50,-40,-40,-30,
		-30,-40,-40,-50,-50,-40,-40,-30
	};

	static constexpr std::array king_evaluation_end{
		-50,-30,-30,-30,-30,-30,-30,-50,
		-30,-30,  0,  0,  0,  0,-30,-30,
		-30,-10, 20, 30, 30, 20,-10,-30,
		-30,-10, 30, 40, 40, 30,-10,-30,
		-30,-10, 30, 40, 40, 30,-10,-30,
		-30,-10, 20, 30, 30, 20,-10,-30,
		-30,-20,-10,  0,  0,-10,-20,-30,
		-50,-40,-30,-20,-20,-30,-40,-50
	};


	static constexpr std::array pieces_price{ 100, 500, 300, 300, 900 };

	bool isEndGame(const Board& board) const {
		int sum{};

		for (int i{ 0 }; i < Board::board_width; ++i) {
			for (int j{ 0 }; j < Board::board_width; ++j) {
				auto temp{ board.getPiecePtr({ i, j }) };

				if (!temp || temp->type() == Piece::PieceType::pawn || temp->type() == Piece::PieceType::king) continue;

				sum += pieces_price[static_cast<std::size_t>(temp->type()) - 2];
			}
		}

		return (sum <= 1500);
	}


	// специально не меняем внутренние поля board, они изменятся в getBestMove()
	void undoCastle(Board& board, const Position::Move& move, const Position::Move& last_move, Piece::Color color) const {
		board.UnDo(move, nullptr, false);

		auto rook_coordinates{ Board::inWhatSideCastle(move) };
		int side{ rook_coordinates.X == 0 ? 1 : -1 };
		
		board.m_data[move.to.X + side + move.to.Y * Board::board_width]->makeAMove(rook_coordinates);
		board.m_data[move.to.X + side + move.to.Y * Board::board_width]->set_hasMoved(false);
		std::swap(board.m_data[rook_coordinates.X + rook_coordinates.Y * Board::board_width], board.m_data[move.to.X + side + move.to.Y * Board::board_width]);
	}

	void unMake(Board& board, const Position::Move& move, bool isCastle, bool isEnPassant, bool isPromote, const Position::Move& last_move, bool prev_hasMoved, Board::PiecePtr eatenPiece, Piece::Color color) const;


public:

	int getPositionEvaluation(const Board& board, Piece::Color color) const;

	Position::Move getBestMove(Board& board, Piece::Color color, int depth) const;

	int negamax(Board& board, Piece::Color color, int depth) const;

};









#endif // ANALYZER_H