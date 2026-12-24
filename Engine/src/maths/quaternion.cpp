#include "maths/quaternion.h"

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/quaternion.hpp>

glm::quat to_glm(const Quaternion& q) { return { q.w, q.x, q.y, q.z }; }
Quaternion from_glm(const glm::quat& q) { return { q.w, q.x, q.y, q.z }; }

Matrix4 Mfrom_glm(const glm::mat4& gmat)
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
	q = q.normalised();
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

Quaternion Quaternion::normalised() const
{
	return from_glm(glm::normalize(to_glm(*this)));
}

Vector3 Quaternion::euler_angles() const
{
	glm::vec3 euler = glm::eulerAngles(to_glm(*this));
	euler = glm::degrees(euler);
	return Vector3(euler.x, euler.y, euler.z);
}

Matrix4 Quaternion::to_matrix_4() const
{
	return Mfrom_glm(glm::toMat4(to_glm(*this)));
}

Quaternion Quaternion::operator+(const Quaternion& other) const
{
	return from_glm(to_glm(*this) + to_glm(other));
}

Quaternion Quaternion::operator-() const
{
	return Quaternion(this->w, -this->x, -this->y, -this->z);
}

Quaternion Quaternion::operator*(const Quaternion& other) const
{
	return from_glm(to_glm(*this) * to_glm(other));
}

Quaternion Quaternion::operator*(float scalar) const
{
	return from_glm(to_glm(*this) * scalar);
}

Quaternion operator*(float scalar, Quaternion& other)
{
	return from_glm(scalar * to_glm(other));
}

Quaternion Quaternion::operator/(float scalar) const
{
	return from_glm(to_glm(*this) / scalar);
}

Quaternion& Quaternion::operator+=(const Quaternion& other)
{
	glm::quat result = to_glm(*this) + to_glm(other);
	w = result.w;
	x = result.x;
	y = result.y;
	z = result.z;
	return *this;
}

Quaternion& Quaternion::operator*=(const Quaternion& other)
{
	glm::quat result = to_glm(*this) * to_glm(other);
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