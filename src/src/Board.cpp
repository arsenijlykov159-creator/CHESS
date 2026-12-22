#include "Board.h"



Board::PiecePtr Board::createPiece(Piece::PieceType type, Position pos, Piece::Color color) {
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



void Board::setByDefault() {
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



void Board::draw() const {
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



bool Board::isMoveCorrect(Position::Move move) {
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



bool Board::makeMove(Position::Move move) {
	using enum Piece::PieceType;

	if (!isMoveCorrect(move)) return false;

	auto start{ m_data[move.first.first + move.first.second * board_width].get() };
	auto end{ m_data[move.second.first + move.second.second * board_width].get() };

	if (!end) {
	
		std::cout << "aaa\n";
		if (isCastle(move)) {
			std::cout << "bbb\n";
			auto rook_coordinates{ inWhatSideCastle(move) };
			int side{ rook_coordinates.first == 0 ? 1 : -1 };

			m_data[rook_coordinates.first + rook_coordinates.second * board_width]->makeAMove(Position::Coordinates{ move.second.first + side, move.second.second });
			std::swap(m_data[rook_coordinates.first + rook_coordinates.second * board_width], m_data[move.second.first + side + move.second.second * board_width]);
		}

		std::swap(m_data[move.second.first + move.second.second * board_width], m_data[move.first.first + move.first.second * board_width]);
	}
	else {
		m_data[move.second.first + move.second.second * board_width] = std::move(m_data[move.first.first + move.first.second * board_width]);
	}

	start->makeAMove(move.second);
	return true;
}



bool Board::isCastle(const Position::Move& move) const {
	std::cout << move << '\n';

	auto start{ getPiecePtr(move.first) };
	if (!start) return false;

	auto diffX{ move.second.first - move.first.first };
	auto diffY{ move.second.second - move.first.second };

	if (move.first.second != 0 && move.first.second != 7) return false;

	std::cout << (start->type() == Piece::PieceType::king && diffY == 0 && std::abs(diffX) == 2) << '\n';
	
	return (start->type() == Piece::PieceType::king && diffY == 0 && std::abs(diffX) == 2);
}


// подразумевается, что move будет корректным ходом рокировки
Position::Coordinates Board::inWhatSideCastle(const Position::Move& move) {
	auto diffX{ move.second.first - move.first.first };

	if (move.first.second == 0) {
		return (diffX > 0 ? Board::Pieces_position::WHITE_ROOK : Board::Pieces_position::WHITE_ROOK_QS);
	}
	else return (diffX > 0 ? Board::Pieces_position::BLACK_ROOK : Board::Pieces_position::BLACK_ROOK_QS);
}