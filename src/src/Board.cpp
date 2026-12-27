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



bool Board::isMoveCorrect(Position::Move move) const {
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
		if (!current_rook) return false;
		if (!(current_rook->color() == start->color() && !current_rook->hasMoved())) return false;

		for (int i{ std::min(move.from.X, rook_coordinates.X) + 1 }; i < std::max(move.from.X, rook_coordinates.X); ++i) {
			std::cout << "a\n";
			if (isUnderAtack({ i, start->getCoordinates().Y }, (m_current_color == Piece::Color::white ? Piece::Color::black : Piece::Color::white))) return false;
		}

		return current_rook->isLegalMove(*this, move.from);
	}

	if (isEnPassant(move)) {
		if (end || start->type() != Piece::PieceType::pawn) return false;

		Position::Move correct_last_move{ (m_current_color == Piece::Color::white) ? Position::Move{{ move.to.X, 6 }, { move.to.X, 4 }} : Position::Move{ { move.to.X, 1 },{ move.to.X, 3 } } };
		return (m_last_move == correct_last_move);
	}

	if (start->isLegalMove(*this, move.to)) return (hasPiece(move.to) ? (getPiecePtr(move.to)->color() != start->color()) : true);
	return false;
}



std::optional<Board::AfterMove> Board::makeMove(Position::Move move) {
	using enum Piece::PieceType;
	using enum Board::AfterMove;

	if (!isMoveCorrect(move)) return {};

	auto start{ m_data[move.from.X + move.from.Y * board_width].get() };
	auto end{ m_data[move.to.X + move.to.Y * board_width].get() };

	PiecePtr eatenPiece{ nullptr };
	bool prev_hasMoved{ start->hasMoved() };
	bool wasEnPassant{ false };
	bool isNewPiece{};

	if (isCastle(move) && isKingInCheck(m_current_color)) return {};

	if (!end) {
		if (isCastle(move)) {
			auto rook_coordinates{ inWhatSideCastle(move) };
			int side{ rook_coordinates.X == 0 ? 1 : -1 };

			m_data[rook_coordinates.X + rook_coordinates.Y * board_width]->makeAMove({ move.to.X + side, move.to.Y });
			std::swap(m_data[rook_coordinates.X + rook_coordinates.Y * board_width], m_data[move.to.X + side + move.to.Y * board_width]);
		}
		else if (isEnPassant(move)) {
			auto diffX{ move.to.X - move.from.X };
			eatenPiece = std::move(m_data[move.from.X + diffX + move.from.Y * board_width]);

			wasEnPassant = true;
		}
		
		std::swap(m_data[move.to.X + move.to.Y * board_width], m_data[move.from.X + move.from.Y * board_width]);
	}
	else {
		eatenPiece = std::move(m_data[move.to.X + move.to.Y * board_width]);
		m_data[move.to.X + move.to.Y * board_width] = std::move(m_data[move.from.X + move.from.Y * board_width]);
	}

	if (start->type() == Piece::PieceType::pawn && ((move.to.Y == 7 && m_current_color == Piece::Color::white) || (move.to.Y == 0 && m_current_color == Piece::Color::black))) isNewPiece = true;
	start->makeAMove(move.to);

	if (isKingInCheck(start->color())) {
		UnDo(move, std::move(eatenPiece), prev_hasMoved);

		if (wasEnPassant) std::swap(m_data[move.to.X + move.from.Y * board_width], m_data[move.to.X + move.to.Y * board_width]);
		return {};
	}
	else {
		if (isNewPiece) m_data[move.to.X + move.to.Y * board_width] = createPiece(Piece::PieceType::queen, Position{ move.to }, m_current_color);

		m_current_color = (m_current_color == Piece::Color::white ? Piece::Color::black : Piece::Color::white);
		m_last_move = move;

		if (isCheckMate(m_current_color)) return Mate;
		if (isKingInCheck(m_current_color)) return Check;
		return Quite;
	}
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


Position::Coordinates Board::getKing(Piece::Color color) const {
	for (int i{ 0 }; i < board_width; ++i) {
		for (int j{ 0 }; j < board_width; ++j) {
			auto index{ static_cast<std::size_t>(i + j * board_width) };

			if (!m_data[index]) continue;
			if (m_data[index]->type() == Piece::PieceType::king && m_data[index]->color() == color) return Position::Coordinates{ i, j };
		}
	}

	std::string str{ "There is no " };
	str += (color == Piece::Color::white ? "white" : "black");
	str += " king in board!";
	throw std::logic_error(str);
}


//Board::SameLine Board::isInSameEmptyLineWithKing(const Position::Coordinates& coordinates) {
//	using enum Board::SameLine;
//
//	if (!Position::isValidCoordinates(coordinates)) return NotInSameEmptyLine;
//
//	auto piece{ getPiecePtr(coordinates) };
//	if (!piece) return NotInSameEmptyLine;
//
//	Position::Coordinates king_coordinates{};
//	try {
//		king_coordinates = getKing(piece->color());
//	}
//	catch (const std::logic_error& error) { std::cerr << error.what() << '\n'; std::exit(1); }
//	catch (...) { std::cerr << "Unexpected error!\n"; std::exit(2); }
//
//	auto diffX{ piece->getCoordinates().X - king_coordinates.X };
//	auto diffY{ piece->getCoordinates().Y - king_coordinates.Y };
//
//	if (diffX == 0 && diffY == 0) return NotInSameEmptyLine;
//	if (!(diffX == 0 || diffY == 0 || std::abs(diffX) == std::abs(diffY))) return NotInSameEmptyLine;
//
//	// сначала копируем нынешнюю фигуру в новый указатель, затем ставим на место прежней фигуры ферзя и проверяем, что на линии нет других фигур, после чего снова возвращаем прежнюю фигуру на доску
//	auto index{ static_cast<std::size_t>(coordinates.X + coordinates.Y * board_width) };
//
//	PiecePtr temp{ std::move(m_data[index])};
//	m_data[index] = createPiece(Piece::PieceType::queen, Position{ coordinates }, piece->color());
//	if (!m_data[index]->isLegalMove(*this, king_coordinates)) {
//		m_data[index] = std::move(temp);
//		return NotInSameEmptyLine;
//	}
//	m_data[index] = std::move(temp);
//	
//
//	if (diffX == 0) return (diffY > 0 ? VerticalTop : VerticalBottom);
//	if (diffY == 0) return (diffX > 0 ? HorizontalTop : HorizontalBottom);
//	
//	// если дошли до сюда, то std::abs(diffX) == std::abs(diffY)
//	if (diffX > 0) return (diffY > 0 ? UpTop : DownTop);
//	return (diffY > 0 ? DownBottom : UpBottom);
//}


//std::string_view Board::str(Board::SameLine sl) const {
//	switch (sl) {
//	case SameLine::NotInSameEmptyLine: return "NotInSameEmptyLine";
//	case SameLine::DownTop:            return "DownTop";
//	case SameLine::DownBottom:         return "DownBottom";
//	case SameLine::UpTop:              return "UpTop";
//	case SameLine::UpBottom:           return "UpBottom";
//	case SameLine::VerticalTop:        return "VerticalTop";
//	case SameLine::VerticalBottom:     return "VerticalBottom";
//	case SameLine::HorizontalTop:      return "HorizontalTop";
//	case SameLine::HorizontalBottom:   return "HorizontalBottom";
//	case SameLine::max_SameLine:       return "max_SameLine";
//	}
//	return "Unknown";
//}


// есть ли шах королю прямо сейчас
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



//bool Board::isCheckMate(Piece::Color color) const{
//	auto isCheck{ isKingInCheck(color) };
//	if (!isCheck) return false;
//
//	Position::Coordinates king_coordinates{};
//
//	try {
//		king_coordinates = getKing(color);
//	}
//	catch (const std::logic_error& lerror) { std::cerr << lerror.what() << '\n'; std::exit(1); }
//	catch (...) { std::cerr << "Unknown error!\n"; std::exit(-1); }
//
//	for (int i{ -1 }; i < 2; ++i) {
//		for (int j{ -1 }; j < 2; ++j) {
//			if (isMoveCorrect(Position::Move{king_coordinates, Position::Coordinates{king_coordinates.X + i, king_coordinates.Y + j}})) return false;
//		}
//	}
//
//	auto diffX{ isCheck.value()->getCoordinates().X - king_coordinates.X };
//	auto diffY{ isCheck.value()->getCoordinates().Y - king_coordinates.Y };
//	auto i{ diffX >= 0 ? (diffX > 0 ? 1 : 0) : -1 };
//	auto j{ diffY >= 0 ? (diffY > 0 ? 1 : 0) : -1 };
//
//	for (Position::Coordinates k{ king_coordinates.X + i, king_coordinates.Y + j }; k != isCheck.value()->getCoordinates(); k.X += i, k.Y += j) {
//		auto any_pieces{ allPiecesCanMoveTo(k, color) };
//		if (!any_pieces.empty()) return false;
//	}
//
//	return allPiecesCanMoveTo(isCheck.value()->getCoordinates(), color).empty();
//}



bool Board::isCheckMate(Piece::Color color) {
	if (!isKingInCheck(color)) return false;

	for (int i{ 0 }; i < board_width; ++i) {
		for (int j{ 0 }; j < board_width; ++j) {
			auto piece{ getPiecePtr({ i, j }) };
			if (!piece || piece->color() != color) continue;

			for (int k{ 0 }; k < board_width; ++k) {
				for (int n{ 0 }; n < board_width; ++n) {
					int index_from{ i + j * board_width };
					int index_to{ k + n * board_width };

					bool hasMoved_from{ m_data[index_from]->hasMoved() };
					std::optional<bool> hasMoved_to{ m_data[index_to] ? std::optional{ m_data[index_to]->hasMoved() } : std::nullopt };

					if (isMoveCorrect(Position::Move{ { i, j },{ k, n } })) {
						auto temp{ std::move(m_data[index_to]) };
						m_data[index_to] = std::move(m_data[index_from]);
						m_data[index_to]->makeAMove({k, n});

						if (!isKingInCheck(color)) {
							m_data[index_from] = std::move(m_data[index_to]);
							m_data[index_from]->makeAMove({ i, j });
							m_data[index_to] = std::move(temp);

							if (!hasMoved_from) m_data[index_from]->set_hasMoved(false);
							if (m_data[index_to] && !hasMoved_to.value()) m_data[index_to]->set_hasMoved(false);
							return false;
						}
						m_data[index_from] = std::move(m_data[index_to]);
						m_data[index_from]->makeAMove({ i, j });
						m_data[index_to] = std::move(temp);

						if (!hasMoved_from) m_data[index_from]->set_hasMoved(false);
						if (m_data[index_to] && !hasMoved_to.value()) m_data[index_to]->set_hasMoved(false);
					}
				}
			}
		}
	}

	return true;
}


//std::vector<const Piece*> Board::allPiecesCanMoveTo(const Position::Coordinates& coordinates, Piece::Color color) const {
//	if (!Position::isValidCoordinates(coordinates)) return {};
//	std::vector<const Piece*> result{};
//
//	for (int i{ 0 }; i < board_width * board_width; ++i) {
//		auto piece{ m_data[i].get() };
//		if (!piece) continue;
//
//		if (piece->color() == color && piece->isLegalMove(*this, coordinates)) result.push_back(piece);
//	}
//
//	return result;
//}



bool Board::isUnderAtack(Position::Coordinates coordinates, Piece::Color color) const {
	for (int i{ 0 }; i < board_width * board_width; ++i) {
		auto piece{ getPiecePtr(i) };
		if (!piece || piece->color() != color) continue;

		if (piece->type() == Piece::PieceType::pawn && piece->getCoordinates().X == coordinates.X) continue;
		if (piece->isLegalMove(*this, coordinates)) return true;
	}

	return false;
}