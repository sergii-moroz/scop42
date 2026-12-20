#ifndef TRANSFORM_HPP
#define TRANSFORM_HPP

#include "vector3.hpp"
#include "matrix4.hpp"

class Transform {
	public:
		Vector3 position;

		Transform();
		~Transform();

		void translate(float x, float y, float z);
		void rotate(float x, float y, float z);
		void setPivot(const Vector3 &pivot);

		Matrix4 getModelMatrix() const;
		void reset();

	private:
		Matrix4 rotation_;
		Vector3 pivot_;
};

#endif
