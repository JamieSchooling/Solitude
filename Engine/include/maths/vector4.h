#pragma once

#include <format>
#include <span>

#include "solitude.h"

class SLTD_API Vector4
{
public:
	float x, y, z, w;

	constexpr Vector4() : x(0), y(0), z(0), w(0) {}
	constexpr Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
	constexpr Vector4(float scalar) : x(scalar), y(scalar), z(scalar), w(scalar) {}
	constexpr explicit Vector4(std::span<const float> values)
	{
		if (values.size() > 0) x = values[0];
		if (values.size() > 1) y = values[1];
		if (values.size() > 2) z = values[2];
		if (values.size() > 3) z = values[3];
	}

	static Vector4 normalise(Vector4 vector);

	Vector4 operator+(const Vector4& other) const;
	Vector4 operator-(const Vector4& other) const;
	Vector4 operator-() const;
	Vector4 operator*(const Vector4& other) const;
	Vector4 operator*(float scalar) const;
	friend Vector4 operator*(float scalar, Vector4& other);
	Vector4 operator/(Vector4& other) const;
	Vector4 operator/(float scalar) const;

	Vector4& operator+=(const Vector4& other);
	Vector4& operator-=(const Vector4& other);
	Vector4& operator*=(const Vector4& other);
	Vector4& operator/=(const Vector4& other);
	bool operator==(Vector4& other);
};

template <>
struct std::formatter<Vector4> : std::formatter<std::string>
{
    constexpr auto format(const Vector4& value, std::format_context& ctx) const
    {
        return std::format_to(ctx.out(), "({}, {}, {}, {})", value.x, value.y, value.z, value.w);
    }
};