#if !defined(BOARD_H)
#define BOARD_H

#include <array>
#include <memory>
#include "Piece.h"





class Board {
public:
	using Data = std::array<std::unique_ptr<Piece>, 64>;

private:
	Data m_data{};

public:
	Board() = default;

	void set() {
		m_data[0] = std::make_unique<
	}
};







#endif // BOARD_H