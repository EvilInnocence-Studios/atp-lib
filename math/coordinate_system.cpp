#include "coordinate_system.hpp"

#include "matrix.hpp"

namespace ATC
{
	namespace Math
	{
		CoordinateSystem::CoordinateSystem(Vector origin, Vector x, Vector y, Vector z)
		{
			this->origin(origin);
			xAxis(x);
			yAxis(y);
			zAxis(z);
		}

		Vector CoordinateSystem::origin()
		{
			return m_origin;
		}

		CoordinateSystem* CoordinateSystem::origin(Vector v)
		{
			m_origin = v;
			return this;
		}

		Vector CoordinateSystem::xAxis()
		{
			return m_xAxis;
		}

		CoordinateSystem* CoordinateSystem::xAxis(Vector v)
		{
			m_xAxis = v;
			return this;
		}

		Vector CoordinateSystem::yAxis()
		{
			return m_yAxis;
		}

		CoordinateSystem* CoordinateSystem::yAxis(Vector v)
		{
			m_yAxis = v;
			return this;
		}

		Vector CoordinateSystem::zAxis()
		{
			return m_zAxis;
		}

		CoordinateSystem* CoordinateSystem::zAxis(Vector v)
		{
			m_zAxis = v;
			return this;
		}

		Vector CoordinateSystem::convertToAbsolute(Vector vRelative)
		{
			return origin()
				+ xAxis() * vRelative.x
				+ yAxis() * vRelative.y
				+ zAxis() * vRelative.z;
		}

		Vector CoordinateSystem::convertToRelative(Vector vAbsolute)
		{
			Matrix m(3, 3);
			m(0, 0) = xAxis().x; m(0, 1) = yAxis().x; m(0, 2) = zAxis().x;
			m(1, 0) = xAxis().y; m(1, 1) = yAxis().y; m(1, 2) = zAxis().y;
			m(2, 0) = xAxis().z; m(2, 1) = yAxis().z; m(2, 2) = zAxis().z;

			Matrix v(3, 1);
			v(0, 0) = vAbsolute.x - origin().x;
			v(1, 0) = vAbsolute.y - origin().y;
			v(2, 0) = vAbsolute.z - origin().z;

			Matrix mRelative = m.inverse() * v;

			return Vector(mRelative(0, 0), mRelative(1, 0), mRelative(2, 0));
		}

		CoordinateSystem* CoordinateSystem::transform(AffineTransform t)
		{
			ATC::Math::Vector o, x, y, z;

			o = t.transform(origin());
			x = t.transform(origin() + xAxis()) - o;
			y = t.transform(origin() + yAxis()) - o;
			z = t.transform(origin() + zAxis()) - o;

			origin(o);
			xAxis(x);
			yAxis(y);
			zAxis(z);

			return this;
		}
	}
}
