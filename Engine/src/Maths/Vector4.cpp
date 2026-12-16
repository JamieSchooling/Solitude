#include "Maths/Vector4.h"

#include <glm/glm.hpp> 
#include <glm/gtc/type_ptr.hpp>

glm::vec4 ToGLM(const Vector4& v) { return { v.x, v.y, v.z, v.w }; }
Vector4 FromGLM(const glm::vec4& v) { return { v.x, v.y, v.z, v.w }; }

Vector4 Vector4::Normalise(Vector4 vector)
{
	if (vector == Vector4(0.0f)) return Vector4(0.0f);
	return FromGLM(glm::normalize(ToGLM(vector)));
}

Vector4 Vector4::operator+(const Vector4& other) const
{
	glm::vec4 result = ToGLM(*this) + ToGLM(other);
	return FromGLM(result);
}

Vector4 Vector4::operator-(const Vector4& other) const
{
	return FromGLM(ToGLM(*this) - ToGLM(other));
}

Vector4 Vector4::operator-() const
{
	return Vector4(-x, -y, -z, -w);
}

Vector4 Vector4::operator*(const Vector4& other) const
{
	return FromGLM(ToGLM(*this) * ToGLM(other));
}

Vector4 Vector4::operator*(float scalar) const
{
	return FromGLM(ToGLM(*this) * scalar);
}

Vector4 operator*(float scalar, Vector4& other)
{
	return FromGLM(scalar * ToGLM(other));
}

Vector4 Vector4::operator/(Vector4& other) const
{
	return FromGLM(ToGLM(*this) / ToGLM(other));
}

Vector4 Vector4::operator/(float scalar) const
{
	return FromGLM(ToGLM(*this) / scalar);
}

Vector4& Vector4::operator+=(const Vector4& other)
{
	glm::vec4 result = ToGLM(*this) + ToGLM(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector4& Vector4::operator-=(const Vector4& other)
{
	glm::vec4 result = ToGLM(*this) - ToGLM(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector4& Vector4::operator*=(const Vector4& other)
{
	glm::vec4 result = ToGLM(*this) * ToGLM(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector4& Vector4::operator/=(const Vector4& other)
{
	glm::vec4 result = ToGLM(*this) / ToGLM(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

bool Vector4::operator==(Vector4& other)
{
	return (*this).x == other.x && (*this).y == other.y && (*this).z == other.z && (*this).w == other.w;
}