#pragma once

#include "maths/vector4.h"

#include "solitude.h"

struct SLTD_API Colour
{
	Colour(Vector4 colour_ = WHITE) : colour(colour_) {}
	Vector4 colour;

	static constexpr Vector4 WHITE = Vector4(1.0f);
	static constexpr Vector4 BLACK = Vector4(0.0f, 0.0f, 0.0f, 1.0f);
	static constexpr Vector4 RED = Vector4(1.0f, 0.0f, 0.0f, 1.0f);
	static constexpr Vector4 GREEN = Vector4(0.0f, 1.0f, 0.0f, 1.0f);
	static constexpr Vector4 BLUE = Vector4(0.0f, 0.0f, 1.0f, 1.0f);
};