#include "Maths/Matrix4.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

glm::mat4 ToGLM(const Matrix4& mat)
{
	return glm::make_mat4(&mat.m[0][0]);
}

Matrix4 FromGLM(const glm::mat4& gmat)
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

Matrix4::Matrix4()
{
	*this = Identity();
}

constexpr Matrix4::Matrix4(float c0r0, float c0r1, float c0r2, float c0r3,
	float c1r0, float c1r1, float c1r2, float c1r3,
	float c2r0, float c2r1, float c2r2, float c2r3,
	float c3r0, float c3r1, float c3r2, float c3r3)
{
	m[0][0] = c0r0;  m[0][1] = c0r1;  m[0][2] = c0r2;  m[0][3] = c0r3;
	m[1][0] = c1r0;  m[1][1] = c1r1;  m[1][2] = c1r2;  m[1][3] = c1r3;
	m[2][0] = c2r0;  m[2][1] = c2r1;  m[2][2] = c2r2;  m[2][3] = c2r3;
	m[3][0] = c3r0;  m[3][1] = c3r1;  m[3][2] = c3r2;  m[3][3] = c3r3;
}

Matrix4::Matrix4(float scalar)
{
	*this = FromGLM(glm::mat4(scalar));
}

Matrix4 Matrix4::Identity()
{
	return Matrix4(
		1.0, 1.0, 1.0, 1.0,
		1.0, 1.0, 1.0, 1.0,
		1.0, 1.0, 1.0, 1.0,
		1.0, 1.0, 1.0, 1.0
	);
}

Matrix4 Matrix4::operator*(const Matrix4& other) const
{
	return FromGLM(ToGLM(*this) * ToGLM(other));
}

Matrix4 Matrix4::Translate(Matrix4 mat, Vector3 t)
{
	glm::mat4 gmat = glm::translate(ToGLM(mat), glm::vec3(t.x, t.y, t.z));
	return FromGLM(gmat);
}

Matrix4 Matrix4::Scale(Matrix4 mat, Vector3 s)
{
	glm::mat4 gmat = glm::scale(ToGLM(mat), glm::vec3(s.x, s.y, s.z));
	return FromGLM(gmat);
}

Matrix4 Matrix4::Rotate(Matrix4 mat, float angleRadians, Vector3& axis)
{
	glm::mat4 gmat = glm::rotate(ToGLM(mat), angleRadians, glm::vec3(axis.x, axis.y, axis.z));
	return FromGLM(gmat);
}

Matrix4 Matrix4::Perspective(float fovRadians, float aspectRatio, float zNear, float zFar)
{
	return FromGLM(glm::perspective(fovRadians, aspectRatio, zNear, zFar));
}

Matrix4 Matrix4::LookAt(Vector3 eye, Vector3 center, Vector3 up)
{
	return FromGLM(glm::lookAt(glm::vec3(eye.x, eye.y, eye.z), glm::vec3(center.x, center.y, center.z), glm::vec3(up.x, up.y, up.z)));
}