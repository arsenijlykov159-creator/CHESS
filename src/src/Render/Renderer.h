#if !defined(RENDERER_H)
#define RENDERER_H

#include <cstddef>
#include <array>


template <typename T>
class IRenderer {
public:
	using Data = const T&;

private:
	Data m_data{};

public:

	explicit IRenderer(Data data) : m_data{ data } {}

	Data get() const { return m_data; }

	virtual void print() const = 0;

};





#endif // RENDERER_H