#pragma once

#include <format>
#include <span>

#include "Solitude.h"

class SLTD_API Vector2
{
public:
	float x, y;

	constexpr Vector2() : x(0), y(0) {}
	constexpr Vector2(float x, float y) : x(x), y(y) {}
	constexpr Vector2(float scalar) : x(scalar), y(scalar) {}
	constexpr explicit Vector2(std::span<const float> values)
	{
		if (values.size() > 0) x = values[0];
		if (values.size() > 1) y = values[1];
	}

	static Vector2 Normalise(Vector2 vector);
	static Vector2 Up();
	static Vector2 Right();

	Vector2 operator+(const Vector2& other) const;
	Vector2 operator-(const Vector2& other) const;
	Vector2 operator-() const;
	Vector2 operator*(const Vector2& other) const;
	Vector2 operator*(float scalar) const;
	friend Vector2 operator*(float scalar, Vector2& other);
	Vector2 operator/(Vector2& other) const;
	Vector2 operator/(float scalar) const;

	Vector2& operator+=(const Vector2& other);
	Vector2& operator-=(const Vector2& other);
	Vector2& operator*=(const Vector2& other);
	Vector2& operator/=(const Vector2& other);
	bool operator==(Vector2& other);
};

template <>
struct std::formatter<Vector2> : std::formatter<std::string>
{
    constexpr auto format(const Vector2& value, std::format_context& ctx) const
    {
        return std::format_to(ctx.out(), "({}, {})", value.x, value.y);
    }
};