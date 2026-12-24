#include "maths/vector3.h"

#include <glm/glm.hpp> 
#include <glm/gtc/type_ptr.hpp>

glm::vec3 to_glm(const Vector3& v) { return { v.x, v.y, v.z }; }
Vector3   from_glm(const glm::vec3& v) { return { v.x, v.y, v.z }; }

Vector3 Vector3::normalise(Vector3 vector)
{
	if (vector == Vector3(0.0f)) return Vector3(0.0f);
	return from_glm(glm::normalize(to_glm(vector)));
}

Vector3 Vector3::forward()
{
	return Vector3(0, 0, -1);
}

Vector3 Vector3::up()
{
	return Vector3(0, 1, 0);
}

Vector3 Vector3::right()
{
	return Vector3(1, 0, 0);
}

Vector3 Vector3::operator+(const Vector3& other) const
{
	return from_glm(to_glm(*this) + to_glm(other));
}

Vector3 Vector3::operator-(const Vector3& other) const
{
	return from_glm(to_glm(*this) - to_glm(other));
}

Vector3 Vector3::operator-() const
{
	return Vector3(-x, -y, -z);
}

Vector3 Vector3::operator*(const Vector3& other) const
{
	return from_glm(to_glm(*this) * to_glm(other));
}

Vector3 Vector3::operator*(float scalar) const
{
	return from_glm(to_glm(*this) * scalar);
}

Vector3 operator*(float scalar, Vector3& other)
{
	return from_glm(scalar * to_glm(other));
}

Vector3 Vector3::operator/(Vector3& other) const
{
	return from_glm(to_glm(*this) / to_glm(other));
}

Vector3 Vector3::operator/(float scalar) const
{
	return from_glm(to_glm(*this) / scalar);
}

Vector3& Vector3::operator+=(const Vector3& other)
{
	glm::vec3 result = to_glm(*this) + to_glm(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector3& Vector3::operator-=(const Vector3& other)
{
	glm::vec3 result = to_glm(*this) - to_glm(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector3& Vector3::operator*=(const Vector3& other)
{
	glm::vec3 result = to_glm(*this) * to_glm(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector3& Vector3::operator/=(const Vector3& other)
{
	glm::vec3 result = to_glm(*this) / to_glm(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

bool Vector3::operator==(Vector3& other)
{
	return (*this).x == other.x && (*this).y == other.y && (*this).z == other.z;
}