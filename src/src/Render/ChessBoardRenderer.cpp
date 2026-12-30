#include "ChessBoardRenderer.h"



void CBRenderer::print(const Position::Move& last_move) const {
	const Board::Data& data{ IRenderer::get() };

	for (auto _{ 0 }; _ < 25; ++_) std::cout << '\n';

	static constexpr std::array letter{ 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H' };

	std::cout << "   _________________________\n";

	for (int i{ 7 }; i >= 0; --i) {
		std::cout << ' ' << i + 1 << " |";

		bool isStart{ true };
		for (int j{ 0 }; j < Board::board_width; ++j) {
			auto temp{ data[j + i * Board::board_width].get() };

			if (!temp) std::cout << (isStart ? '\0' : '|') << (isInMove(last_move, { j, i }) ? "\033[48;5;208m__\033[0m" : ((j + i) % 2 == 0 ? "__" : "\033[107m__\033[0m")); //48;5;208m - оранжевый фон
			else {
				std::string current_symbol{};
				if ((i + j) % 2 == 0) {
					current_symbol += (isInMove(last_move, { j, i }) ? "\033[48;5;208;30m" : "");
					current_symbol += (temp->color() == Piece::Color::white ? white_icons[static_cast<std::size_t>(temp->type()) - 1] : black_icons[static_cast<std::size_t>(temp->type()) - 1]);
					current_symbol += (isInMove(last_move, { j, i }) ? "\033[0m" : "");
				}
				else {
					current_symbol += (isInMove(last_move, { j, i }) ? "\033[48;5;208;30m" : "\033[30;107m"); //38;5;208 - оранжевый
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
	std::cout << '\n';
}