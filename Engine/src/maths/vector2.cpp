#include "maths/vector2.h"

#include <glm/glm.hpp> 
#include <glm/gtc/type_ptr.hpp>

glm::vec2 to_glm(const Vector2& v) { return { v.x, v.y }; }
Vector2 from_glm(const glm::vec2& v) { return { v.x, v.y }; }

Vector2 Vector2::normalise(Vector2 vector)
{
	if (vector == Vector2(0.0f)) return Vector2(0.0f);
	return from_glm(glm::normalize(to_glm(vector)));
}

Vector2 Vector2::up()
{
	return Vector2(0, 1);
}

Vector2 Vector2::right()
{
	return Vector2(1, 0);
}

Vector2 Vector2::operator+(const Vector2& other) const
{
	return from_glm(to_glm(*this) + to_glm(other));
}

Vector2 Vector2::operator-(const Vector2& other) const
{
	return from_glm(to_glm(*this) - to_glm(other));
}

Vector2 Vector2::operator-() const
{
	return Vector2(-x, -y);
}

Vector2 Vector2::operator*(const Vector2& other) const
{
	return from_glm(to_glm(*this) * to_glm(other));
}

Vector2 Vector2::operator*(float scalar) const
{
	return from_glm(to_glm(*this) * scalar);
}

Vector2 operator*(float scalar, Vector2& other)
{
	return from_glm(scalar * to_glm(other));
}

Vector2 Vector2::operator/(Vector2& other) const
{
	return from_glm(to_glm(*this) / to_glm(other));
}

Vector2 Vector2::operator/(float scalar) const
{
	return from_glm(to_glm(*this) / scalar);
}

Vector2& Vector2::operator+=(const Vector2& other)
{
	glm::vec2 result = to_glm(*this) + to_glm(other);
	x = result.x;
	y = result.y;
	return *this;
}

Vector2& Vector2::operator-=(const Vector2& other)
{
	glm::vec2 result = to_glm(*this) - to_glm(other);
	x = result.x;
	y = result.y;
	return *this;
}

Vector2& Vector2::operator*=(const Vector2& other)
{
	glm::vec2 result = to_glm(*this) * to_glm(other);
	x = result.x;
	y = result.y;
	return *this;
}

Vector2& Vector2::operator/=(const Vector2& other)
{
	glm::vec2 result = to_glm(*this) / to_glm(other);
	x = result.x;
	y = result.y;
	return *this;
}

bool Vector2::operator==(Vector2& other)
{
	return (*this).x == other.x && (*this).y == other.y;
}