#include "matrix4.hpp"
#include "vector3.hpp"
#include <cmath>

Matrix4::Matrix4() {
		for (int i = 0; i < 4; i++) {
				for (int j = 0; j < 4; j++) {
						data[i][j] = 0.0f;
				}
		}
}

Matrix4::Matrix4(float diagonal) {
		for (int i = 0; i < 4; i++) {
				for (int j = 0; j < 4; j++) {
						data[i][j] = (i == j) ? diagonal : 0.0f;
				}
		}
}

Matrix4 Matrix4::identity() {
		return Matrix4(1.0f);
}

Matrix4 Matrix4::translation(float x, float y, float z) {
		Matrix4 result(1.0f);
		result.data[0][3] = x;
		result.data[1][3] = y;
		result.data[2][3] = z;
		return result;
}

Matrix4 Matrix4::rotationX(float angle) {
		Matrix4 result(1.0f);
		float rad = angle * 3.14159265358979323846f / 180.0f;
		result.data[1][1] = std::cos(rad);
		result.data[1][2] = -std::sin(rad);
		result.data[2][1] = std::sin(rad);
		result.data[2][2] = std::cos(rad);
		return result;
}

Matrix4 Matrix4::rotationY(float angle) {
		Matrix4 result(1.0f);
		float rad = angle * 3.14159265358979323846f / 180.0f;
		result.data[0][0] = std::cos(rad);
		result.data[0][2] = std::sin(rad);
		result.data[2][0] = -std::sin(rad);
		result.data[2][2] = std::cos(rad);
		return result;
}

Matrix4 Matrix4::rotationZ(float angle) {
		Matrix4 result(1.0f);
		float rad = angle * 3.14159265358979323846f / 180.0f;
		result.data[0][0] = std::cos(rad);
		result.data[0][1] = -std::sin(rad);
		result.data[1][0] = std::sin(rad);
		result.data[1][1] = std::cos(rad);
		return result;
}

Matrix4 Matrix4::operator*(const Matrix4 &other) const {
		Matrix4 result;
		for (int i = 0; i < 4; i++) {
				for (int j = 0; j < 4; j++) {
						result.data[i][j] = 0.0f;
						for (int k = 0; k < 4; k++) {
								result.data[i][j] += data[i][k] * other.data[k][j];
						}
				}
		}
		return result;
}

Matrix4 Matrix4::orthographic(float left, float right, float bottom, float top, float nearPlane, float farPlane) {
		Matrix4 result(1.0f);
		result.data[0][0] = 2.0f / (right - left);
		result.data[1][1] = 2.0f / (top - bottom);
		result.data[2][2] = -2.0f / (farPlane - nearPlane);
		result.data[0][3] = -(right + left) / (right - left);
		result.data[1][3] = -(top + bottom) / (top - bottom);
		result.data[2][3] = -(farPlane + nearPlane) / (farPlane - nearPlane);
		return result;
}

Matrix4 Matrix4::perspective(float fov, float aspectRatio, float nearPlane, float farPlane) {
		Matrix4 result(0.0f);
		float tanHalfFOV = std::tan(fov * 3.14159265358979323846f / 360.0f);
		result.data[0][0] = 1.0f / (aspectRatio * tanHalfFOV);
		result.data[1][1] = 1.0f / (tanHalfFOV);
		result.data[2][2] = -(farPlane + nearPlane) / (farPlane - nearPlane);
		result.data[2][3] = -(2.0f * farPlane * nearPlane) / (farPlane - nearPlane);
		result.data[3][2] = -1.0f;
		return result;
}

Matrix4 Matrix4::lookAt(const Vector3 &eye, const Vector3 &center, const Vector3 &up) {
	const Vector3 forward = Vector3::normalize(center - eye);
	const Vector3 right = Vector3::normalize(Vector3::cross(forward, up));
	const Vector3 cameraUp = Vector3::cross(right, forward);

	Matrix4 result(1.0f);
	result.data[0][0] = right.x;
	result.data[0][1] = right.y;
	result.data[0][2] = right.z;
	result.data[0][3] = -Vector3::dot(right, eye);

	result.data[1][0] = cameraUp.x;
	result.data[1][1] = cameraUp.y;
	result.data[1][2] = cameraUp.z;
	result.data[1][3] = -Vector3::dot(cameraUp, eye);

	result.data[2][0] = -forward.x;
	result.data[2][1] = -forward.y;
	result.data[2][2] = -forward.z;
	result.data[2][3] = Vector3::dot(forward, eye);

	return result;
}

// Matrix4 &Matrix4::multiply(const Matrix4 &a, const Matrix4 &b) {
// 	Matrix4 c(0.0f);
// 	for (std::size_t i = 0; i < 4; i++) {
// 		for (std::size_t j= 0; j < 4; j++) {
// 			for (std::size_t k= 0; j < 4; j++) {
// 				c.data[i][j] += a.data[i][k] * b.data[k][j];
// 			}
// 		}
// 	}
// 	return c;
// }
