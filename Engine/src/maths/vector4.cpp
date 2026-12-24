#include "maths/vector4.h"

#include <glm/glm.hpp> 
#include <glm/gtc/type_ptr.hpp>

glm::vec4 to_glm(const Vector4& v) { return { v.x, v.y, v.z, v.w }; }
Vector4 from_glm(const glm::vec4& v) { return { v.x, v.y, v.z, v.w }; }

Vector4 Vector4::normalise(Vector4 vector)
{
	if (vector == Vector4(0.0f)) return Vector4(0.0f);
	return from_glm(glm::normalize(to_glm(vector)));
}

Vector4 Vector4::operator+(const Vector4& other) const
{
	glm::vec4 result = to_glm(*this) + to_glm(other);
	return from_glm(result);
}

Vector4 Vector4::operator-(const Vector4& other) const
{
	return from_glm(to_glm(*this) - to_glm(other));
}

Vector4 Vector4::operator-() const
{
	return Vector4(-x, -y, -z, -w);
}

Vector4 Vector4::operator*(const Vector4& other) const
{
	return from_glm(to_glm(*this) * to_glm(other));
}

Vector4 Vector4::operator*(float scalar) const
{
	return from_glm(to_glm(*this) * scalar);
}

Vector4 operator*(float scalar, Vector4& other)
{
	return from_glm(scalar * to_glm(other));
}

Vector4 Vector4::operator/(Vector4& other) const
{
	return from_glm(to_glm(*this) / to_glm(other));
}

Vector4 Vector4::operator/(float scalar) const
{
	return from_glm(to_glm(*this) / scalar);
}

Vector4& Vector4::operator+=(const Vector4& other)
{
	glm::vec4 result = to_glm(*this) + to_glm(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector4& Vector4::operator-=(const Vector4& other)
{
	glm::vec4 result = to_glm(*this) - to_glm(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector4& Vector4::operator*=(const Vector4& other)
{
	glm::vec4 result = to_glm(*this) * to_glm(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector4& Vector4::operator/=(const Vector4& other)
{
	glm::vec4 result = to_glm(*this) / to_glm(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

bool Vector4::operator==(Vector4& other)
{
	return (*this).x == other.x && (*this).y == other.y && (*this).z == other.z && (*this).w == other.w;
}