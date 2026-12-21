#pragma once

#include "Maths/Vector3.h"
#include "Maths/Matrix4.h"

#include <format>

#include "Solitude.h"

class SLTD_API Quaternion
{
public:
	float w, x, y, z;

	constexpr Quaternion() : w(1), x(0), y(0), z(0) {}
	constexpr Quaternion(float w, float x, float y, float z) : w(w), x(x), y(y), z(z) {}
	Quaternion(const Vector3& axis, float radians);
	Quaternion(const Vector3& eulerAngles);

	Quaternion Normalised() const;
	Vector3 EulerAngles() const;
	Matrix4 ToMatrix4() const;

	Quaternion operator+(const Quaternion& other) const;
	Quaternion operator-() const;
	Quaternion operator*(const Quaternion& other) const;
	Quaternion operator*(float scalar) const;
	friend Quaternion operator*(float scalar, Quaternion& other);
	Quaternion operator/(float scalar) const;

	Quaternion& operator+=(const Quaternion& other);
	Quaternion& operator*=(const Quaternion& other);
	bool operator==(Quaternion& other);
};

template <>
struct std::formatter<Quaternion> : std::formatter<std::string>
{
    constexpr auto format(const Quaternion& value, std::format_context& ctx) const
    {
        return std::format_to(ctx.out(), "({}, {}, {}, {})", value.x, value.y, value.z, value.w);
    }
};