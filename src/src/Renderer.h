#if !defined(IRENDERER_H)
#define IRENDERER_H

#include <array>


template <typename T, std::size_t N>
class IRenderer {
public:
	using Data = const std::array<T, N>&;

private:
	Data m_data{};

public:

	explicit IRenderer(const std::array<T, N>& data) : m_data{ data } {}

	void print() const = 0;

};


#endif