#pragma once

#include "maths/vector3.h"

#include "solitude.h"

class SLTD_API Matrix4
{
public:
	float m[4][4];

	Matrix4();

	constexpr Matrix4(float c0r0, float c0r1, float c0r2, float c0r3,
		float c1r0, float c1r1, float c1r2, float c1r3,
		float c2r0, float c2r1, float c2r2, float c2r3,
		float c3r0, float c3r1, float c3r2, float c3r3);
	Matrix4(float scalar);

	static Matrix4 identity();

	static Matrix4 translate(Matrix4 matrix, Vector3 translation);
	static Matrix4 scale(Matrix4 matrix, Vector3 scale);
	static Matrix4 rotate(Matrix4 matrix, float angle_radians, Vector3& axis);

	static Matrix4 perspective(float fov_radians, float aspect_ratio, float z_near, float z_far);
	static Matrix4 look_at(Vector3 eye, Vector3 center, Vector3 up);

	Matrix4 operator*(const Matrix4& other) const;
};