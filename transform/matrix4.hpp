#ifndef MATRIX4_HPP
#define MATRIX4_HPP

class Vector3;

class Matrix4 {
	public:
		float data[4][4];

		Matrix4();
		Matrix4(float diagonal);

		static Matrix4 identity();
		static Matrix4 translation(float x, float y, float z);

		static Matrix4 rotationX(float angle);
		static Matrix4 rotationY(float angle);
		static Matrix4 rotationZ(float angle);

		// static Matrix4 scale(float x, float y, float z);
		static Matrix4 perspective(float fov, float aspectRatio, float nearPlane, float farPlane);
		static Matrix4 orthographic(float left, float right, float bottom, float top, float nearPlane, float farPlane);
		static Matrix4 lookAt(const Vector3 &eye, const Vector3 &center, const Vector3 &up);
		// static Matrix4& multiply(const Matrix4 &a, const Matrix4 &b);
		Matrix4 operator*(const Matrix4 &other) const;
};

#endif
