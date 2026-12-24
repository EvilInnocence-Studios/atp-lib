#include "affine_transform.hpp"

#include <boost/assign/list_of.hpp>

#include <math.h>

#define _USE_MATH_DEFINES

namespace ATC
{
	namespace Math
	{
		AffineTransform::AffineTransform() : m_transformMatrix(4,4), m_reverseTransformMatrix(4, 4)
		{
			clear();
		}

		AffineTransform::~AffineTransform()
		{
		}

		AffineTransform* AffineTransform::clear()
		{
			Matrix t(4, 4);
			t.populate(
				boost::assign::list_of
				(1.0f)(0.0f)(0.0f)(0.0f)
				(0.0f)(1.0f)(0.0f)(0.0f)
				(0.0f)(0.0f)(1.0f)(0.0f)
				(0.0f)(0.0f)(0.0f)(1.0f)
			);
			_setTransform(t);

			return this;
		}

		AffineTransform* AffineTransform::translate(Vector& t)
		{
			Matrix transMatrix(4,4);

			transMatrix.populate(
				boost::assign::list_of
				(1.0f)(0.0f)(0.0f)( t.x)
				(0.0f)(1.0f)(0.0f)( t.y)
				(0.0f)(0.0f)(1.0f)( t.z)
				(0.0f)(0.0f)(0.0f)(1.0f)
			);

			_setTransform(transMatrix * m_transformMatrix);

			return this;
		}

		AffineTransform* AffineTransform::rotate(Vector& r, RotationOrder order)
		{
			Matrix xRot(4,4), yRot(4,4), zRot(4,4);

			xRot.populate(
				boost::assign::list_of
				(1.0f)(  0.0f  )(   0.0f  )(0.0f)
				(0.0f)(cos(r.x))(-sin(r.x))(0.0f)
				(0.0f)(sin(r.x))( cos(r.x))(0.0f)
				(0.0f)(  0.0f  )(   0.0f  )(1.0f)
			);

			yRot.populate(
				boost::assign::list_of
				( cos(r.y))(0.0f)(sin(r.y))(0.0f)
				(   0.0f  )(1.0f)(  0.0f  )(0.0f)
				(-sin(r.y))(0.0f)(cos(r.y))(0.0f)
				(   0.0f  )(0.0f)(  0.0f  )(1.0f)
			);

			zRot.populate(
				boost::assign::list_of
				(cos(r.z))(-sin(r.z))(0.0f)(0.0f)
				(sin(r.z))( cos(r.z))(0.0f)(0.0f)
				(  0.0f  )(   0.0f  )(1.0f)(0.0f)
				(  0.0f  )(   0.0f  )(0.0f)(1.0f)
			);

			switch(order)
			{
				case XYZ: _setTransform(zRot * yRot * xRot * m_transformMatrix); break;
				case XZY: _setTransform(yRot * zRot * xRot * m_transformMatrix); break;
				case YXZ: _setTransform(zRot * xRot * yRot * m_transformMatrix); break;
				case YZX: _setTransform(xRot * zRot * yRot * m_transformMatrix); break;
				case ZXY: _setTransform(yRot * xRot * zRot * m_transformMatrix); break;
				case ZYX: _setTransform(xRot * yRot * zRot * m_transformMatrix); break;
			}

			return this;
		}

		AffineTransform* AffineTransform::axisRotate(Vector axis, float angle)
		{
			axis = axis.normalize();

			float l, m, n, c, s;

			l = axis.x;
			m = axis.y;
			n = axis.z;
			c = cos(angle);
			s = sin(angle);

			Matrix rot(4,4);
			rot.populate(
				boost::assign::list_of
				(l*l*(1.0f-c)+c)   (m*l*(1.0f-c)-n*s) (n*l*(1.0f-c)+m*s) (0.0f)
				(l*m*(1.0f-c)+n*s) (m*m*(1.0f-c)+c)   (n*m*(1.0f-c)-l*s) (0.0f)
				(l*n*(1.0f-c)-m*s) (m*n*(1.0f-c)+l*s) (n*n*(1.0f-c)+c)   (0.0f)
				(0.0f)             (0.0f)             (0.0f)             (1.0f)
			);

			_setTransform(rot * m_transformMatrix);

			return this;
		}

		AffineTransform* AffineTransform::scale(Vector& s)
		{
			Matrix scaleMatrix(4,4);

			scaleMatrix.populate(
				boost::assign::list_of
				( s.x)(0.0f)(0.0f)(0.0f)
				(0.0f)( s.y)(0.0f)(0.0f)
				(0.0f)(0.0f)(s.z)(0.0f)
				(0.0f)(0.0f)(0.0f)(1.0f)
			);

			_setTransform(scaleMatrix * m_transformMatrix);

			return this;
		}

		AffineTransform* AffineTransform::scale(float s)
		{
			return scale(ATC::Math::Vector(s,s,s));
		}

		AffineTransform* AffineTransform::shearX(float y, float z)
		{
			return shear(y,z,0,0,0,0);
		}

		AffineTransform* AffineTransform::shearY(float x, float z)
		{
			return shear(0,0,x,z,0,0);
		}

		AffineTransform* AffineTransform::shearZ(float x, float y)
		{
			return shear(0,0,0,0,x,y);
		}

		AffineTransform* AffineTransform::shear(float xy, float xz, float yx, float yz, float zx, float zy)
		{
			Matrix shearMatrix(4,4);

			shearMatrix.populate(
				boost::assign::list_of
				(1.0f)( xy )( xz )(0.0f)
				( yx )(1.0f)( yz )(0.0f)
				( zx )( zy )(1.0f)(0.0f)
				(0.0f)(0.0f)(0.0f)(1.0f)
			);

			_setTransform(shearMatrix * m_transformMatrix);

			return this;
		}

		Vector AffineTransform::transform(Vector& src)
		{
			return _transform(src, m_transformMatrix);
		}

		Vector AffineTransform::reverseTransform(Vector& src)
		{
			return _transform(src, m_reverseTransformMatrix);
		}

		Vector AffineTransform::_transform(Vector& src, Matrix& m)
		{
			Matrix vMatrix(4,1);

			vMatrix.populate(
				boost::assign::list_of
				(src.x)
				(src.y)
				(src.z)
				(1.0f)
			);

			vMatrix = m * vMatrix;

			return Vector(vMatrix(0,0),vMatrix(1,0),vMatrix(2,0));
		}

		AffineTransform* AffineTransform::composeWith(const AffineTransform& other)
		{
			_setTransform(m_transformMatrix * other.m_transformMatrix);
			return this;
		}

		AffineTransform* AffineTransform::append(const AffineTransform& other)
		{
			_setTransform(other.m_transformMatrix * m_transformMatrix);
			return this;
		}

		AffineTransform operator*(const AffineTransform& t1, const AffineTransform& t2)
		{
			AffineTransform t(t1);
			t.composeWith(t2);
			return t;
		}

		void AffineTransform::_setTransform(Matrix m)
		{
			m_transformMatrix = m;
			if(m.determinant() != 0.0f) m_reverseTransformMatrix = m.inverse();
		}
	}
}
