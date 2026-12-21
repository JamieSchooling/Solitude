#include "Maths/Quaternion.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/quaternion.hpp>

#include <format>

glm::quat ToGLM(const Quaternion& q) { return { q.w, q.x, q.y, q.z }; }
Quaternion FromGLM(const glm::quat& q) { return { q.w, q.x, q.y, q.z }; }

Matrix4 MFromGLM(const glm::mat4& gmat)
{
	Matrix4 out;
	const float* ptr = glm::value_ptr(gmat);
	for (int c = 0; c < 4; ++c)
	{
		for (int r = 0; r < 4; ++r)
		{
			out.m[c][r] = *ptr++;
		}
	}
	return out;
}

Quaternion::Quaternion(const Vector3& axis, float radians)
{
	float halfAngle = radians * 0.5f;
	float sinHalfAngle = sin(halfAngle);
	Quaternion q(cos(halfAngle), axis.x * sinHalfAngle, axis.y * sinHalfAngle, axis.z * sinHalfAngle);
	q = q.Normalised();
	w = q.w; x = q.x; y = q.y; z = q.z;
}

Quaternion::Quaternion(const Vector3& eulerAngles)
{
	glm::quat q(glm::vec3(eulerAngles.x, eulerAngles.y, eulerAngles.z));
	w = q.w;
	x = q.x;
	y = q.y;
	z = q.z;
}

Quaternion Quaternion::Normalised() const
{
	return FromGLM(glm::normalize(ToGLM(*this)));
}

Vector3 Quaternion::EulerAngles() const
{
	glm::vec3 euler = glm::eulerAngles(ToGLM(*this));
	euler = glm::degrees(euler);
	return Vector3(euler.x, euler.y, euler.z);
}

Matrix4 Quaternion::ToMatrix4() const
{
	return MFromGLM(glm::toMat4(ToGLM(*this)));
}

Quaternion Quaternion::operator+(const Quaternion& other) const
{
	return FromGLM(ToGLM(*this) + ToGLM(other));
}

Quaternion Quaternion::operator-() const
{
	return Quaternion(this->w, -this->x, -this->y, -this->z);
}

Quaternion Quaternion::operator*(const Quaternion& other) const
{
	return FromGLM(ToGLM(*this) * ToGLM(other));
}

Quaternion Quaternion::operator*(float scalar) const
{
	return FromGLM(ToGLM(*this) * scalar);
}

Quaternion operator*(float scalar, Quaternion& other)
{
	return FromGLM(scalar * ToGLM(other));
}

Quaternion Quaternion::operator/(float scalar) const
{
	return FromGLM(ToGLM(*this) / scalar);
}

Quaternion& Quaternion::operator+=(const Quaternion& other)
{
	glm::quat result = ToGLM(*this) + ToGLM(other);
	w = result.w;
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Quaternion& Quaternion::operator*=(const Quaternion& other)
{
	glm::quat result = ToGLM(*this) * ToGLM(other);
	w = result.w;
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

bool Quaternion::operator==(Quaternion& other)
{
	return this->w == other.w && this->x == other.x && this->y == other.y && this->z == other.z;
}