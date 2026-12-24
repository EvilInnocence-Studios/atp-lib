#ifndef ATC_MATH_COORDINATE_SYSTEM
#define ATC_MATH_COORDINATE_SYSTEM

#include "vector.hpp"
#include "affine_transform.hpp"
#include "matrix.hpp"

namespace ATC
{
	namespace Math
	{
		class CoordinateSystem
		{
			public:
				CoordinateSystem(Vector origin = Vector::Null, Vector x = Vector::X_AXIS, Vector y = Vector::Y_AXIS, Vector z = Vector::Z_AXIS);

				Vector origin();
				CoordinateSystem* origin(Vector v);

				Vector xAxis();
				CoordinateSystem* xAxis(Vector v);

				Vector yAxis();
				CoordinateSystem* yAxis(Vector v);

				Vector zAxis();
				CoordinateSystem* zAxis(Vector v);

				Vector convertToAbsolute(Vector vRelative);
				Vector convertToRelative(Vector vAbsolute);

				CoordinateSystem* transform(AffineTransform t);

			private:
				Vector m_origin;
				Vector m_xAxis, m_yAxis, m_zAxis;
		};
	}
}

#endif
