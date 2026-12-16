#pragma once

#include <ostream>

#include "Maths/Vector3.h"

#include "Solitude.h"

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

	static Matrix4 Identity();

	static Matrix4 Translate(Matrix4 mat, Vector3 translation);
	static Matrix4 Scale(Matrix4 mat, Vector3 scale);
	static Matrix4 Rotate(Matrix4 mat, float angleRadians, Vector3& axis);

	static Matrix4 Perspective(float fovRadians, float aspectRatio, float zNear, float zFar);
	static Matrix4 LookAt(Vector3 eye, Vector3 center, Vector3 up);

	Matrix4 operator*(const Matrix4& other) const;
};