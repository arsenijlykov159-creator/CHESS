#if !defined(RENDERER_H)
#define RENDERER_H

#include <cstddef>
#include <array>

#include "../Position.h"


template <typename T>
class IRenderer {
public:
	using Data = const T&;

private:
	Data m_data{};

public:

	explicit IRenderer(Data data) : m_data{ data } {}

	Data get() const { return m_data; }

	virtual void print(const Position::Move& last_move = { { -1, -1 },{ -1, -1 } }) const = 0;

};





#endif // RENDERER_H