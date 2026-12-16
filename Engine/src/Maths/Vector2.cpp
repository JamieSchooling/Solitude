#include "Maths/Vector2.h"

#include <glm/glm.hpp> 
#include <glm/gtc/type_ptr.hpp>

glm::vec2 ToGLM(const Vector2& v) { return { v.x, v.y }; }
Vector2 FromGLM(const glm::vec2& v) { return { v.x, v.y }; }

Vector2 Vector2::Normalise(Vector2 vector)
{
	if (vector == Vector2(0.0f)) return Vector2(0.0f);
	return FromGLM(glm::normalize(ToGLM(vector)));
}

Vector2 Vector2::Up()
{
	return Vector2(0, 1);
}

Vector2 Vector2::Right()
{
	return Vector2(1, 0);
}

Vector2 Vector2::operator+(const Vector2& other) const
{
	return FromGLM(ToGLM(*this) + ToGLM(other));
}

Vector2 Vector2::operator-(const Vector2& other) const
{
	return FromGLM(ToGLM(*this) - ToGLM(other));
}

Vector2 Vector2::operator-() const
{
	return Vector2(-x, -y);
}

Vector2 Vector2::operator*(const Vector2& other) const
{
	return FromGLM(ToGLM(*this) * ToGLM(other));
}

Vector2 Vector2::operator*(float scalar) const
{
	return FromGLM(ToGLM(*this) * scalar);
}

Vector2 operator*(float scalar, Vector2& other)
{
	return FromGLM(scalar * ToGLM(other));
}

Vector2 Vector2::operator/(Vector2& other) const
{
	return FromGLM(ToGLM(*this) / ToGLM(other));
}

Vector2 Vector2::operator/(float scalar) const
{
	return FromGLM(ToGLM(*this) / scalar);
}

Vector2& Vector2::operator+=(const Vector2& other)
{
	glm::vec2 result = ToGLM(*this) + ToGLM(other);
	x = result.x;
	y = result.y;
	return *this;
}

Vector2& Vector2::operator-=(const Vector2& other)
{
	glm::vec2 result = ToGLM(*this) - ToGLM(other);
	x = result.x;
	y = result.y;
	return *this;
}

Vector2& Vector2::operator*=(const Vector2& other)
{
	glm::vec2 result = ToGLM(*this) * ToGLM(other);
	x = result.x;
	y = result.y;
	return *this;
}

Vector2& Vector2::operator/=(const Vector2& other)
{
	glm::vec2 result = ToGLM(*this) / ToGLM(other);
	x = result.x;
	y = result.y;
	return *this;
}

bool Vector2::operator==(Vector2& other)
{
	return (*this).x == other.x && (*this).y == other.y;
}