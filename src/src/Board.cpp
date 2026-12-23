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

			if (!temp) std::cout << (isStart ? '\0' : '|') << ((j + i) % 2 == 0 ? "__" : "\033[107m__\033[0m");
			else {
				std::string current_symbol{};
				if ((i + j) % 2 == 0) current_symbol = (temp->color() == Piece::Color::white ? white_icons[static_cast<std::size_t>(temp->type()) - 1] : black_icons[static_cast<std::size_t>(temp->type()) - 1]);
				else {
					current_symbol += "\033[30;107m";
					current_symbol += (temp->color() == Piece::Color::white ? white_icons[static_cast<std::size_t>(temp->type()) - 1] : black_icons[static_cast<std::size_t>(temp->type()) - 1]);
					current_symbol += "\033[0m";
				}

				if (temp->color() == Piece::Color::white) {
					std::cout << (isStart ? '\0' : '|') << current_symbol;
				}
				else std::cout << (isStart ? '\0' : '|') << current_symbol;
			}

			isStart = false;
		}

		std::cout << "|\n";
	}

	std::cout << "   |_______________________|\n   |";
	for (auto c : letter) std::cout << c << " |";
}



bool Board::isMoveCorrect(Position::Move move) {
	if (!Position::isValidCoordinates(move.from) || !Position::isValidCoordinates(move.to)) return false;
	if (move.from == move.to) return false;

	using enum Piece::PieceType;
	using enum Piece::Color;

	auto start{ getPiecePtr(move.from) };
	auto end{ getPiecePtr(move.to) };

	if (!start) return false;
	if (start->color() != m_current_color) return false;

	// если ход - рокировка, не спрашиваем корректность хода у короля, проверяем ее здесь
	if (isCastle(move)) {
		// если мы здесь, значит start->type() == king
		if (start->hasMoved()) return false;
		if (!(move.to == Position::Coordinates{ 2, 0 } || move.to == Position::Coordinates{ 6, 0 } || move.to == Position::Coordinates{ 2, 7 } || move.to == Position::Coordinates{ 6, 7 })) return false;

		auto rook_coordinates{ inWhatSideCastle(move) };
		auto current_rook{ getPiecePtr(rook_coordinates) };
		if (!(current_rook->color() == start->color() && !current_rook->hasMoved())) return false;

		return current_rook->isLegalMove(*this, move.from);
	}

	if (isEnPassant(move)) {
		if (end || start->type() != Piece::PieceType::pawn) return false;

		Position::Move correct_last_move{ (m_current_color == Piece::Color::white) ? Position::Move{{ move.to.X, 6 }, { move.to.X, 4 }} : Position::Move{ { move.to.X, 1 },{ move.to.X, 3 } } };
		return (m_last_pawn_move == correct_last_move);
	}

	if (start->isLegalMove(*this, move.to)) return (hasPiece(move.to) ? (getPiecePtr(move.to)->color() != start->color()) : true);
	else return false;
}



bool Board::makeMove(Position::Move move) {
	using enum Piece::PieceType;

	if (!isMoveCorrect(move)) return false;

	auto start{ m_data[move.from.X + move.from.Y * board_width].get() };
	auto end{ m_data[move.to.X + move.to.Y * board_width].get() };

	if (!end) {
		if (isCastle(move)) {
			auto rook_coordinates{ inWhatSideCastle(move) };
			int side{ rook_coordinates.X == 0 ? 1 : -1 };

			m_data[rook_coordinates.X + rook_coordinates.Y * board_width]->makeAMove(Position::Coordinates{ move.to.X + side, move.to.Y });
			std::swap(m_data[rook_coordinates.X + rook_coordinates.Y * board_width], m_data[move.to.X + side + move.to.Y * board_width]);
		}
		else if (isEnPassant(move)) {
			auto diffX{ move.to.X - move.from.X };

			m_data[move.from.X + diffX + move.from.Y * board_width] = nullptr;
		}

		std::swap(m_data[move.to.X + move.to.Y * board_width], m_data[move.from.X + move.from.Y * board_width]);
	}
	else {
		m_data[move.to.X + move.to.Y* board_width] = std::move(m_data[move.from.X + move.from.Y * board_width]);
	}

	start->makeAMove(move.to);
	m_current_color = (m_current_color == Piece::Color::white ? Piece::Color::black : Piece::Color::white);

	if (start->type() == Piece::PieceType::pawn) m_last_pawn_move = move;
	return true;
}


// проверяем является ли ход попыткой рокировки, НЕ проверяем корректность рокировки
bool Board::isCastle(const Position::Move& move) const {
	auto start{ getPiecePtr(move.from) };
	if (!start) return false;
	if (start->type() != Piece::PieceType::king) return false;

	auto diffX{ move.to.X - move.from.X };
	auto diffY{ move.to.Y - move.from.Y };
	if (move.from.Y != 0 && move.from.Y != 7) return false;
	
	return (diffY == 0 && std::abs(diffX) == 2);
}

// проверяем является ли ход попыткой взятия на проходе, НЕ проверяем корректность взятия 
bool Board::isEnPassant(const Position::Move& move) const {
	auto start{ getPiecePtr(move.from) };
	auto end{ getPiecePtr(move.to) };

	auto diffX{ move.to.X - move.from.X };
	auto diffY{ move.to.Y - move.from.Y };

	return (!end && start && start->type() == Piece::PieceType::pawn && std::abs(diffX) == 1 && std::abs(diffY) == 1);
}


// подразумевается, что move будет корректным ходом рокировки
Position::Coordinates Board::inWhatSideCastle(const Position::Move& move) {
	auto diffX{ move.to.X - move.from.X };

	if (move.from.Y == 0) {
		return (diffX > 0 ? Board::Pieces_position::WHITE_ROOK : Board::Pieces_position::WHITE_ROOK_QS);
	}
	else return (diffX > 0 ? Board::Pieces_position::BLACK_ROOK : Board::Pieces_position::BLACK_ROOK_QS);
}



bool Board::hasPiece(const Position::Coordinates& coordinates) const {
	if (!Position::isValidCoordinates(coordinates)) return false;

	return m_data[static_cast<std::size_t>(coordinates.X + board_width * coordinates.Y)] != nullptr; 
}

const Piece* Board::getPiecePtr(const Position::Coordinates& coordinates) const { 
	if (!Position::isValidCoordinates(coordinates)) return nullptr;

	return m_data[static_cast<std::size_t>(coordinates.X + board_width * coordinates.Y)].get(); 
}