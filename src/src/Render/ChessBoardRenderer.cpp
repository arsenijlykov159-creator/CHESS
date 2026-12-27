#include "ChessBoardRenderer.h"



void CBRenderer::print() const {
	const Board::Data& data{ IRenderer::get() };

	for (auto _{ 0 }; _ < 25; ++_) std::cout << '\n';

	static constexpr std::array letter{ 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H' };

	std::cout << "   _________________________\n";

	for (int i{ 7 }; i >= 0; --i) {
		std::cout << ' ' << i + 1 << " |";

		bool isStart{ true };
		for (std::size_t j{ 0 }; j < Board::board_width; ++j) {
			auto temp{ data[j + i * Board::board_width].get() };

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
	std::cout << '\n';
}