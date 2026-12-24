#ifndef MATH_AFFINE_TRANSFORM
#define MATH_AFFINE_TRANSFORM

#include "matrix.hpp"
#include "vector.hpp"

namespace ATC
{
	namespace Math
	{
		class AffineTransform
		{
			public:
				enum RotationOrder {XYZ, XZY, YXZ, YZX, ZXY, ZYX};

				AffineTransform();
				~AffineTransform();

				AffineTransform* clear();

				AffineTransform* translate(Vector& t);
				AffineTransform* rotate(Vector& r, RotationOrder order = XYZ);
				AffineTransform* axisRotate(Vector axis, float angle);
				AffineTransform* scale(Vector& s);
				AffineTransform* scale(float s);

				AffineTransform* shearX(float y, float z);
				AffineTransform* shearY(float x, float z);
				AffineTransform* shearZ(float x, float y);
				AffineTransform* shear(float xy, float xz, float yx, float yz, float zx, float zy);

				Vector transform(Vector& src);
				Vector reverseTransform(Vector& src);

				AffineTransform* composeWith(const AffineTransform& other);
				AffineTransform* append(const AffineTransform& other);

			private:
				Vector _transform(Vector& src, Matrix& m);
				void _setTransform(Matrix m);
				Matrix m_transformMatrix;
				Matrix m_reverseTransformMatrix;
		};

		AffineTransform operator*(const AffineTransform& t1, const AffineTransform& t2);
	}
}

#endif
