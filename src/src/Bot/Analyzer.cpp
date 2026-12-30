#include "utility"
#include <limits>

#include "Analyzer.h"



int Analyzer::getPositionEvaluation(const Board& board, Piece::Color color) const {
	using enum Piece::PieceType;

	bool is_endgame{ isEndGame(board) };
	int result{};

	for (int i{ 0 }; i < Board::board_width; ++i) {
		for (int j{ 0 }; j < Board::board_width; ++j) {
			auto piece{ board.getPiecePtr({ i, j }) };
			if (!piece) continue;

			if (piece->color() == Piece::Color::black) {
				switch (piece->type()) {
				case pawn: (result -= pawn_evaluation[i + (Board::board_width - 1 - j) * Board::board_width]) -= pieces_price[0]; break;
				case rook: (result -= rook_evaluation[i + (Board::board_width - 1 - j) * Board::board_width]) -= pieces_price[1]; break;
				case knight: (result -= knight_evaluation[i + (Board::board_width - 1 - j) * Board::board_width]) -= pieces_price[2]; break;
				case bishop: (result -= bishop_evaluation[i + (Board::board_width - 1 - j) * Board::board_width]) -= pieces_price[3]; break;
				case queen: (result -= queen_evaluation[i + (Board::board_width - 1 - j) * Board::board_width]) -= pieces_price[4]; break;
				case king: result -= (is_endgame ? king_evaluation_end[i + (Board::board_width - 1 - j) * Board::board_width] : king_evaluation_start[i + (Board::board_width - 1 - j) * Board::board_width]); break;
				}

				continue;
			}

			switch (piece->type()) {
			case pawn: (result += pawn_evaluation[i + j * Board::board_width]) += pieces_price[0]; break;
			case rook: (result += rook_evaluation[i + j * Board::board_width]) += pieces_price[1]; break;
			case knight: (result += knight_evaluation[i + j * Board::board_width]) += pieces_price[2]; break;
			case bishop: (result += bishop_evaluation[i + j * Board::board_width]) += pieces_price[3]; break;
			case queen: (result += queen_evaluation[i + j * Board::board_width]) += pieces_price[4]; break;
			case king: result += (is_endgame ? king_evaluation_end[i + j * Board::board_width] : king_evaluation_start[i + j * Board::board_width]); break;
			}
		}
	}

	return (color == Piece::Color::white) ? result : -result;
}



void Analyzer::unMake(Board& board, const Position::Move& move, bool isCastle, bool isEnPassant, bool isPromote, const Position::Move& last_move, bool prev_hasMoved, Board::PiecePtr eatenPiece, Piece::Color color) const {
	if (isEnPassant && !eatenPiece) std::cerr << "AAAAAAAAAAAAA\n";
	
	if (isCastle) undoCastle(board, move, last_move, color);
	else board.UnDo(move, std::move(eatenPiece), prev_hasMoved);

	if (isEnPassant) {
		//board.m_data[move.to.X + move.to.Y * Board::board_width]->setCoordinate({ move.to.X, move.from.Y });
		std::swap(board.m_data[move.to.X + move.from.Y * Board::board_width], board.m_data[move.to.X + move.to.Y * Board::board_width]);
	}
	else if (isPromote) board.m_data[move.from.X + move.from.Y * Board::board_width] = Board::createPiece(Piece::PieceType::pawn, Position{ move.from }, color);

	board.m_data[move.from.X + move.from.Y * Board::board_width]->set_hasMoved(prev_hasMoved);
	board.m_last_move = last_move;
	board.m_current_color = color;
}



Position::Move Analyzer::getBestMove(Board& board, Piece::Color color, int depth) const {
	if (depth < 1) return {};

	std::pair<Position::Move, int> result{};
	result.second = { std::numeric_limits<int>::min() + 1 };

	for (int i{ 0 }; i < Board::board_width; ++i) {
		for (int j{ 0 }; j < Board::board_width; ++j) {

			auto current_piece{ board.getPiecePtr({ i, j }) };
			if (!current_piece || current_piece->color() != color) continue;

			for (int m{ 0 }; m < Board::board_width; ++m) {
				for (int n{ 0 }; n < Board::board_width; ++n) {
					if (!board.isMoveCorrect(Position::Move{ { i, j },{ m, n } })) continue;

					current_piece = board.getPiecePtr({ i, j });
					if (!current_piece || current_piece->color() != color) continue;

					bool isEnPassant{ board.isEnPassant(Position::Move{ { i, j },{ m, n } }) };
					bool isCastle{board.isCastle(Position::Move{ { i, j },{ m, n } }) };
					bool isPromote{current_piece->type() == Piece::PieceType::pawn && (n == 7 || n == 0)};

					Position::Move last_move{ board.m_last_move };
					auto temp{ isEnPassant ? board.getPiecePtr({ m, j }) : board.getPiecePtr({ m, n }) };

					Board::PiecePtr eatenPiece{ Board::createPiece(temp) };
					bool prev_hasMoved{ current_piece->hasMoved() };
					
					if (!board.makeMove(Position::Move{ { i, j },{ m, n } })) continue;
					int current_count{ -negamax(board, !color, depth - 1) };

					if (current_count > result.second) {
						result.second = current_count;
						result.first = Position::Move{ { i, j },{ m, n } };
					}

					unMake(board, Position::Move{ { i, j },{ m, n } }, isCastle, isEnPassant, isPromote, last_move, prev_hasMoved, std::move(eatenPiece), color);
				}
			}
		}
	}

	return result.first;
}



int Analyzer::negamax(Board& board, Piece::Color color, int depth) const {
	if (depth < 1) return getPositionEvaluation(board, color);

	int result{ std::numeric_limits<int>::min() + 1 };
	bool hasAnyMoves{};

	for (int i{ 0 }; i < Board::board_width * Board::board_width; ++i) {

		for (int j{ 0 }; j < Board::board_width * Board::board_width; ++j) {
			Position::Coordinates move_from{ i % 8, i / 8 };
			Position::Coordinates move_to{ j % 8, j / 8 };
			Position::Move move{ move_from, move_to };
			if (!board.isMoveCorrect(move)) continue;

			auto piece{ board.getPiecePtr(i) };
			if (!piece || piece->color() != color) continue;

			bool isEnPassant{ board.isEnPassant(move) };
			bool isCastle{ board.isCastle(move) };
			bool isPromote{ piece->type() == Piece::PieceType::pawn && (move.to.Y == 7 || move.to.Y == 0) };

			Position::Move last_move{ board.m_last_move };
			auto temp{ isEnPassant ? board.getPiecePtr({ move.to.X, move.from.Y }) : board.getPiecePtr(move.to) };
			//if (!temp) continue;

			Board::PiecePtr eatenPiece{ Board::createPiece(temp) };
			bool prev_hasMoved{ piece->hasMoved() };

			if (!board.makeMove(move)) continue;
			hasAnyMoves = true;

			int score{ depth - 1 > 0 ? -negamax(board, !color, depth - 1) : getPositionEvaluation(board, color) };
			result = std::max(result, score);

			unMake(board, move, isCastle, isEnPassant, isPromote, last_move, prev_hasMoved, std::move(eatenPiece), color);
		}
	}

	if (!hasAnyMoves) return (board.isKingInCheck(color) ? -100000 : 0);

	return result;
}