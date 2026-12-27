#if !defined(CHESS_BOARD_RENDERER_H)
#define CHESS_BOARD_RENDERER_H

#include <array>

#include "Renderer.h"
#include "../Board.h"



class CBRenderer final : public IRenderer<Board::Data> {
private:
	static constexpr std::array white_icons{ "wP", "wR", "wK", "wB", "wQ", "WK" };
	static constexpr std::array black_icons{ "bP", "bR", "bK", "bB", "bQ", "BK" };

public:

	explicit CBRenderer(const Board::Data& data) : IRenderer(data) {}

	void print() const override;

};



#endif // CHESS_BOARD_RENDERER_H