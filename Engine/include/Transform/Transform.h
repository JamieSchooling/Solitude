#pragma once

#include "Maths/Vector3.h"
#include "Maths/Quaternion.h"

#include "Reflection/Reflection.h"

struct Transform
{
	REFLECT(Transform);

	Vector3 Position{ Vector3(0.f) };
	PROPERTY(Position);

	Quaternion Rotation{ Quaternion(Vector3(0.f)) };
	PROPERTY(Rotation);

	Vector3 Scale{ Vector3(1.f) };
	PROPERTY(Scale, Min(0.0f));

private:
	Vector3 m_EulerAngles{ Vector3(0.f) };
	PROPERTY(m_EulerAngles, HideInInspector());

public:
	END_REFLECT(Transform);

	Vector3 Right() const
	{
		Matrix4 mat = GetTransformMatrix();
		return Vector3::Normalise(-Vector3(mat.m[0]));
	}

	Vector3 Up() const
	{
		Matrix4 mat = GetTransformMatrix();
		return Vector3::Normalise(-Vector3(mat.m[1]));
	}

	Vector3 Forward() const
	{
		Matrix4 mat = GetTransformMatrix();
		return Vector3::Normalise(-Vector3(mat.m[2]));
	}

	Vector3 EulerAngles()
	{
		return Rotation.EulerAngles();
	}

	Matrix4 GetTransformMatrix() const
	{
		Matrix4 T = Matrix4::Translate(Matrix4(1.f), Position);
		Matrix4 R = Rotation.ToMatrix4();
		Matrix4 S = Matrix4::Scale(Matrix4(1.f), Scale);

		return T * R * S;
	}
};