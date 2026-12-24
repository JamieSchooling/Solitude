#pragma once

#include <format>
#include <span>

#include "solitude.h"

class SLTD_API Vector3
{
public:
	float x, y, z;

	constexpr Vector3() : x(0), y(0), z(0) {}
	constexpr Vector3(float x, float y, float z) : x(x), y(y), z(z) {}
	constexpr Vector3(float scalar) : x(scalar), y(scalar), z(scalar) {}
	constexpr explicit Vector3(std::span<const float> values)
	{
		if (values.size() > 0) x = values[0];
		if (values.size() > 1) y = values[1];
		if (values.size() > 2) z = values[2];
	}

	static Vector3 normalise(Vector3 vector);
	static Vector3 forward();
	static Vector3 up();
	static Vector3 right();

	Vector3 operator+(const Vector3& other) const;
	Vector3 operator-(const Vector3& other) const;
	Vector3 operator-() const;
	Vector3 operator*(const Vector3& other) const;
	Vector3 operator*(float scalar) const;
	friend Vector3 operator*(float scalar, Vector3& other);
	Vector3 operator/(Vector3& other) const;
	Vector3 operator/(float scalar) const;

	Vector3& operator+=(const Vector3& other);
	Vector3& operator-=(const Vector3& other);
	Vector3& operator*=(const Vector3& other);
	Vector3& operator/=(const Vector3& other);
	bool operator==(Vector3& other);
};

template <>
struct std::formatter<Vector3> : std::formatter<std::string>
{
    constexpr auto format(const Vector3& value, std::format_context& ctx) const
    {
        return std::format_to(ctx.out(), "({}, {}, {})", value.x, value.y, value.z);
    }
};