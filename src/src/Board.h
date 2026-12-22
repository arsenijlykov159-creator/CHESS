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


	//PiecePtr& operator[](int i, int j) { return m_data[i + j * board_width]; }

	static constexpr std::array white_icons{ "wP", "wR", "wK", "wB", "wQ", "WK" };
	static constexpr std::array black_icons{ "bP", "bR", "bK", "bB", "bQ", "BK" };

	static PiecePtr createPiece(Piece::PieceType type, Position pos, Piece::Color color) {
		using enum Piece::PieceType;

		switch (type) {
		case pawn: return std::make_unique<Pawn>(pos, color);
		case rook: return std::make_unique<Rook>(pos, color);
		case knight: return std::make_unique<Knight>(pos, color);
		case bishop: return std::make_unique<Bishop>(pos, color);
		case queen: return std::make_unique<Queen>(pos, color);
		case king: return std::make_unique<King>(pos, color);
		default: return nullptr;
		}
	}


public:
	Board() = default;

	void setByDefault() {
		using enum Piece::PieceType;
		using enum Piece::Color;

		constexpr std::array order{ rook, knight, bishop, queen, king, bishop, knight, rook };

		for (int i{ 0 }; i < board_width; ++i) {
			auto st_i{ static_cast<std::size_t>(i) };

			m_data[i] = createPiece(order[st_i], Position{ Position::Coordinates{ i, 0 } }, white);
			m_data[i + board_width] = createPiece(pawn, Position{ Position::Coordinates{ i, 1 } }, white);

			m_data[i + board_width * 6] = createPiece(pawn, Position{ Position::Coordinates{ i, 6 } }, black);
			m_data[i + board_width * 7] = createPiece(order[st_i], Position{ Position::Coordinates{ i, 7 } }, black);
		}
			
	}

	void draw() const {
		for (auto _{ 0 }; _ < 25; ++_) std::cout << '\n';

		static constexpr std::array letter{ 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H' };

		std::cout << "   _________________________\n";

		for (int i{ 7 }; i >= 0; --i) {
			std::cout << ' ' << i + 1 << " |";

			bool isStart{ true };
			for (std::size_t j{ 0 }; j < board_width; ++j) {
				auto temp{ m_data[j + i * board_width].get() };

				if (!temp) std::cout << (isStart ? '\0' : '|') << "__";
				else {

					if (temp->getColor() == "white") {
						std::cout << (isStart ? '\0' : '|') << white_icons[static_cast<std::size_t>(temp->type()) - 1];
					}
					else std::cout << (isStart ? '\0' : '|') << black_icons[static_cast<std::size_t>(temp->type()) - 1];
				}

				isStart = false;
			}

			std::cout << "|\n";
		}

		std::cout << "   |_______________________|\n   |";
		for (auto c : letter) std::cout << c << " |";
	}





	bool isMoveCorrect(Position::Move move) {
		if (!Position::isValidCoordinates(move.first) || !Position::isValidCoordinates(move.second)) return false;
		if (move.first == move.second) return false;
		using enum Piece::PieceType;
		using enum Piece::Color;

		auto start{ m_data[move.first.first + move.first.second * board_width].get() };
		auto end{ m_data[move.second.first + move.second.second * board_width].get() };

		if (!start) return false;

		if (end && (start->getColor() == end->getColor())) {
			if (start->type() != king || end->type() != rook) return false;

			return start->isLegalMove(*this, move.second);
		}

		return start->isLegalMove(*this, move.second);
	}


	bool makeMove(Position::Move move) {
		if (!isMoveCorrect(move)) return false;

		auto start{ m_data[move.first.first + move.first.second * board_width].get() };
		auto end{ m_data[move.second.first + move.second.second * board_width].get() };

		start->makeAMove(move.second);
		if (!end) {
			std::swap(m_data[move.second.first + move.second.second * board_width], m_data[move.first.first + move.first.second * board_width]);
		}
		else {
			m_data[move.second.first + move.second.second * board_width] = std::move(m_data[move.first.first + move.first.second * board_width]);
		}

		return true;
	}

	bool hasPiece(const Position::Coordinates& coordinates) const { return m_data[static_cast<std::size_t>(coordinates.first * board_width + coordinates.second)] != nullptr; }

	const Piece* getPiecePtr(const Position::Coordinates& coordinates) const { return m_data[static_cast<std::size_t>(coordinates.first * board_width + coordinates.second)].get(); }
};







#endif // BOARD_H