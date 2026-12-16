#pragma once

#include "Maths/Vector4.h"

#include "Solitude.h"

struct SLTD_API Colour
{
	Colour(Vector4 colour = White) : ColourValue(colour) {}
	Vector4 ColourValue;

	static constexpr Vector4 White = Vector4(1.0f);
	static constexpr Vector4 Black = Vector4(0.0f, 0.0f, 0.0f, 1.0f);
	static constexpr Vector4 Red = Vector4(1.0f, 0.0f, 0.0f, 1.0f);
	static constexpr Vector4 Green = Vector4(0.0f, 1.0f, 0.0f, 1.0f);
	static constexpr Vector4 Blue = Vector4(0.0f, 0.0f, 1.0f, 1.0f);
};