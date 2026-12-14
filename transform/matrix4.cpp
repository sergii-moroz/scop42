#include "matrix4.hpp"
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
