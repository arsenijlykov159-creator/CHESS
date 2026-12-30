#include "Board.h"
#include <exception>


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

Board::PiecePtr Board::createPiece(const Piece* ptr) {
	if (!ptr) return nullptr;

	auto temp{ createPiece(ptr->type(), Position{ ptr->getCoordinates() }, ptr->color()) };
	temp->set_hasMoved(ptr->hasMoved());
	return temp;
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




bool Board::isMoveCorrect(Position::Move move) const {
	if (!Position::isValidCoordinates(move.from) || !Position::isValidCoordinates(move.to)) return false;
	if (move.from == move.to) return false;

	auto start{ getPiecePtr(move.from) };
	auto end{ getPiecePtr(move.to) };

	if (!start || start->color() != m_current_color) return false;
	if (end && end->type() == Piece::PieceType::king) return false;

	if (isCastle(move) || isEnPassant(move)) return true;

	if (start->isLegalMove(*this, move.to)) return (end ? (getPiecePtr(move.to)->color() != start->color()) : true);
	return false;
}



std::optional<Board::AfterMove> Board::makeMove(Position::Move move) {
	if (!isMoveCorrect(move)) return {};

	auto start{ m_data[move.from.X + move.from.Y * board_width].get() };
	auto end{ m_data[move.to.X + move.to.Y * board_width].get() };

	PiecePtr eatenPiece{ nullptr };
	bool prev_hasMoved{ start->hasMoved() };

	bool wasCastle{ false };
	bool wasEnPassant{ false };
	bool wasPromote{};

	if (isCastle(move)) {
		auto rook_coordinates{ inWhatSideCastle(move) };
		int side{ rook_coordinates.X == 0 ? 1 : -1 };

		m_data[rook_coordinates.X + rook_coordinates.Y * board_width]->makeAMove({ move.to.X + side, move.to.Y });
		std::swap(m_data[rook_coordinates.X + rook_coordinates.Y * board_width], m_data[move.to.X + side + move.to.Y * board_width]);

		wasCastle = true;
	}
	else if (isEnPassant(move)) {
		auto diffX{ move.to.X - move.from.X };
		eatenPiece = std::move(m_data[move.from.X + diffX + move.from.Y * board_width]);
		if (!eatenPiece) return {};

		wasEnPassant = true;
	}
	else {
		eatenPiece = std::move(m_data[move.to.X + move.to.Y * board_width]);
	}

	m_data[move.to.X + move.to.Y * board_width] = std::move(m_data[move.from.X + move.from.Y * board_width]);

	if (start->type() == Piece::PieceType::pawn && (move.to.Y == 7 || move.to.Y == 0)) wasPromote = true;
	start->makeAMove(move.to);

	if (isKingInCheck(start->color())) {
		UnDo(move, wasCastle, wasEnPassant, std::move(eatenPiece), prev_hasMoved);
		return {};
	}

	if (wasPromote) m_data[move.to.X + move.to.Y * board_width] = createPiece(Piece::PieceType::queen, Position{ move.to }, m_current_color);

	m_current_color = !m_current_color;
	m_last_move = move;

	if (isCheckMate(m_current_color)) return Board::AfterMove::Mate;
	if (isStalemate(m_current_color)) return Board::AfterMove::Stalemate;
	if (isKingInCheck(m_current_color)) return Board::AfterMove::Check;
	return Board::AfterMove::Quite;
}


bool Board::isCastle(const Position::Move& move) const {
	// если добавлять кастомные позиции, включить проверку на позицию короля, а не на hasMoved()

	auto start{ getPiecePtr(move.from) };
	if (!start || start->type() != Piece::PieceType::king || start->hasMoved()) return false;

	auto diffX{ move.to.X - move.from.X };
	auto diffY{ move.to.Y - move.from.Y };
	if (diffY != 0 || std::abs(diffX) != 2) return false;
	
	auto rook_coordinates{ inWhatSideCastle(move) };
	auto current_rook{ getPiecePtr(rook_coordinates) };
	if (!current_rook) return false;
	if (!(current_rook->color() == start->color() && !current_rook->hasMoved())) return false;

	for (int i{ std::min(move.from.X, rook_coordinates.X) }; i <= std::max(move.from.X, rook_coordinates.X); ++i) {
		if (isUnderAtack({ i, start->getCoordinates().Y }, (m_current_color == Piece::Color::white ? Piece::Color::black : Piece::Color::white))) return false;
	}

	return current_rook->isLegalMove(*this, move.from);
}


bool Board::isEnPassant(const Position::Move& move) const {
	auto start{ getPiecePtr(move.from) };
	auto end{ getPiecePtr(move.to) };

	if (!start || start->color() == Piece::Color::white && move.from.Y != 4) return false;
	if (start->color() == Piece::Color::black && move.from.Y != 3) return false;

	auto diffX{ move.to.X - move.from.X };
	auto diffY{ move.to.Y - move.from.Y };
	bool isCorrectdiffY{ (start->color() == Piece::Color::white ? diffY == 1 : diffY == -1) };

	Position::Move correct_last_move{ (m_current_color == Piece::Color::white) ? Position::Move{ { move.to.X, 6 },{ move.to.X, 4 } } : Position::Move{ { move.to.X, 1 },{ move.to.X, 3 } } };
	if (!hasPiece(correct_last_move.to) || getPiecePtr(correct_last_move.to)->color() == start->color()) return false;

	return (!end && start->type() == Piece::PieceType::pawn && std::abs(diffX) == 1 && isCorrectdiffY && m_last_move == correct_last_move);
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

const Piece* Board::getPiecePtr(int index) const {
	if (index >= board_width * board_width || index < 0) return nullptr;

	return getPiecePtr({ index % board_width, index / board_width });
}



Position::Coordinates Board::getKing(Piece::Color color) const {
	for (int i{ 0 }; i < board_width; ++i) {
		for (int j{ 0 }; j < board_width; ++j) {
			auto index{ static_cast<std::size_t>(i + j * board_width) };

			if (!m_data[index]) continue;
			if (m_data[index]->type() == Piece::PieceType::king && m_data[index]->color() == color) return Position::Coordinates{ i, j };
		}
	}

	std::string str{ "There is no " };
	str += strColor(color);
	str += " king in board!";
	throw std::logic_error(str);
}



bool Board::isKingInCheck(Piece::Color color) const {
	Position::Coordinates king_coordinates{};

	try {
		king_coordinates = getKing(color);
	}
	catch (const std::logic_error& lerror) { std::cerr << lerror.what() << '\n'; std::exit(1); }
	catch (...) { std::cerr << "Unknown error!\n"; std::exit(-1); }

	for (std::size_t i{ 0 }; i < board_width * board_width; ++i) {
		if (!m_data[i] || m_data[i]->color() == color) continue;

		if (m_data[i]->isLegalMove(*this, king_coordinates)) return true;
	}

	return false;
}



bool Board::hasAnyMove(Piece::Color color) {
	bool isValidMove{};

	for (int i{ 0 }; i < board_width; ++i) {
		for (int j{ 0 }; j < board_width; ++j) {

			for (int k{ 0 }; k < board_width; ++k) {
				for (int n{ 0 }; n < board_width; ++n) {
					Position::Move move{ { i, j },{ k, n } };
					if (!isMoveCorrect(move)) continue;

					auto piece{ getPiecePtr({ i, j }) };
					if (!piece || piece->color() != color) continue;

					int index_from{ i + j * board_width };
					int index_to{ k + n * board_width };

					auto temp{ std::move(m_data[index_to]) };
					m_data[index_to] = std::move(m_data[index_from]);
					m_data[index_to]->setCoordinate({ k, n });

					if (!isKingInCheck(color)) isValidMove = true;

					m_data[index_from] = std::move(m_data[index_to]);
					m_data[index_from]->setCoordinate({ i, j });
					m_data[index_to] = std::move(temp);

					if (isValidMove) return true;
				}
			}
		}
	}

	return false;
}



bool Board::isUnderAtack(Position::Coordinates coordinates, Piece::Color color) const {
	for (int i{ 0 }; i < board_width * board_width; ++i) {
		auto piece{ getPiecePtr(i) };
		if (!piece || piece->color() != color) continue;

		if (piece->type() == Piece::PieceType::pawn && piece->getCoordinates().X == coordinates.X) continue;
		if (piece->isLegalMove(*this, coordinates)) return true;
	}

	return false;
}



void Board::UnDo(const Position::Move& last_move, bool wasCastle, bool wasEnPassant, PiecePtr eatenPiece, bool prev_hasMoved) {
	auto from_index{ last_move.from.X + last_move.from.Y * board_width };
	int to_index{ last_move.to.X + last_move.to.Y * board_width };
	if (!m_data[to_index]) return;

	m_data[from_index] = std::move(m_data[to_index]);
	m_data[to_index] = std::move(eatenPiece);

	m_data[from_index]->setCoordinate(last_move.from);
	m_data[from_index]->set_hasMoved(prev_hasMoved);

	if (wasCastle) {
		auto rook_coordinates{ Board::inWhatSideCastle(last_move) };
		int side{ rook_coordinates.X == 0 ? 1 : -1 };

		m_data[last_move.to.X + side + last_move.to.Y * board_width]->makeAMove(rook_coordinates);
		m_data[last_move.to.X + side + last_move.to.Y * board_width]->set_hasMoved(false);
		std::swap(m_data[rook_coordinates.X + rook_coordinates.Y * board_width], m_data[last_move.to.X + side + last_move.to.Y * board_width]);
	}
	else if (wasEnPassant) {
		std::swap(m_data[last_move.to.X + last_move.from.Y * board_width], m_data[last_move.to.X + last_move.to.Y * board_width]);
		m_data[last_move.to.X + last_move.from.Y * board_width]->setCoordinate({ last_move.to.X, last_move.from.Y });
	}
}