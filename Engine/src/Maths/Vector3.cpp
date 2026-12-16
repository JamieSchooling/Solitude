#include "Maths/Vector3.h"

#include <glm/glm.hpp> 
#include <glm/gtc/type_ptr.hpp>

glm::vec3 ToGLM(const Vector3& v) { return { v.x, v.y, v.z }; }
Vector3   FromGLM(const glm::vec3& v) { return { v.x, v.y, v.z }; }

Vector3 Vector3::Normalise(Vector3 vector)
{
	if (vector == Vector3(0.0f)) return Vector3(0.0f);
	return FromGLM(glm::normalize(ToGLM(vector)));
}

Vector3 Vector3::Forward()
{
	return Vector3(0, 0, -1);
}

Vector3 Vector3::Up()
{
	return Vector3(0, 1, 0);
}

Vector3 Vector3::Right()
{
	return Vector3(1, 0, 0);
}

Vector3 Vector3::operator+(const Vector3& other) const
{
	return FromGLM(ToGLM(*this) + ToGLM(other));
}

Vector3 Vector3::operator-(const Vector3& other) const
{
	return FromGLM(ToGLM(*this) - ToGLM(other));
}

Vector3 Vector3::operator-() const
{
	return Vector3(-x, -y, -z);
}

Vector3 Vector3::operator*(const Vector3& other) const
{
	return FromGLM(ToGLM(*this) * ToGLM(other));
}

Vector3 Vector3::operator*(float scalar) const
{
	return FromGLM(ToGLM(*this) * scalar);
}

Vector3 operator*(float scalar, Vector3& other)
{
	return FromGLM(scalar * ToGLM(other));
}

Vector3 Vector3::operator/(Vector3& other) const
{
	return FromGLM(ToGLM(*this) / ToGLM(other));
}

Vector3 Vector3::operator/(float scalar) const
{
	return FromGLM(ToGLM(*this) / scalar);
}

Vector3& Vector3::operator+=(const Vector3& other)
{
	glm::vec3 result = ToGLM(*this) + ToGLM(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector3& Vector3::operator-=(const Vector3& other)
{
	glm::vec3 result = ToGLM(*this) - ToGLM(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector3& Vector3::operator*=(const Vector3& other)
{
	glm::vec3 result = ToGLM(*this) * ToGLM(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Vector3& Vector3::operator/=(const Vector3& other)
{
	glm::vec3 result = ToGLM(*this) / ToGLM(other);
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

bool Vector3::operator==(Vector3& other)
{
	return (*this).x == other.x && (*this).y == other.y && (*this).z == other.z;
}