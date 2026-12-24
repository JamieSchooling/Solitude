#pragma once

#include "maths/vector3.h"
#include "maths/quaternion.h"

#include "reflection/reflection.h"

struct Transform
{
	Vector3 position{ Vector3(0.f) };

	Quaternion rotation{ Quaternion(Vector3(0.f)) };

	Vector3 scale{ Vector3(1.f) };

private:
	Vector3 m_euler_angles{ Vector3(0.f) };

public:
	Vector3 right() const
	{
		Matrix4 mat = get_transformation_matrix();
		return Vector3::normalise(-Vector3(mat.m[0]));
	}

	Vector3 up() const
	{
		Matrix4 mat = get_transformation_matrix();
		return Vector3::normalise(-Vector3(mat.m[1]));
	}

	Vector3 forward() const
	{
		Matrix4 mat = get_transformation_matrix();
		return Vector3::normalise(-Vector3(mat.m[2]));
	}

	Vector3 euler_angles()
	{
		return rotation.euler_angles();
	}

	Matrix4 get_transformation_matrix() const
	{
		Matrix4 t = Matrix4::translate(Matrix4(1.f), position);
		Matrix4 r = rotation.to_matrix_4();
		Matrix4 s = Matrix4::scale(Matrix4(1.f), scale);

		return t * r * s;
	}
};
RUNTIME_REFLECT(Transform)