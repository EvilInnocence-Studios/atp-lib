#ifndef atc_geom_cyl_h
#define atc_geom_cyl_h

#include "object.hpp"
#include "atc/math/affine_transform.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			class Cylinder : public ATC::Geometry::Object
			{
				public:
					Cylinder();

					ATC::Math::AffineTransform& baseTransform();
					ATC::Math::AffineTransform& capTransform();

					Cylinder* useCaps(bool u);
					bool useCaps();

					Cylinder* sides(unsigned int s);
					unsigned int sides();

					Cylinder* heightSegments(unsigned int h);
					unsigned int heightSegments();

					Cylinder* capSegments(unsigned int s);
					unsigned int capSegments();

					Cylinder* smoothSides(bool s);
					bool smoothSides();

					Cylinder* baseStartAngle(float a);
					float baseStartAngle();

					Cylinder* baseEndAngle(float a);
					float baseEndAngle();

					Cylinder* capStartAngle(float a);
					float capStartAngle();

					Cylinder* capEndAngle(float a);
					float capEndAngle();

					void appendMesh(ATC::Geometry::Mesh* mesh);

				private:
					ATC::Math::AffineTransform m_baseTransform, m_capTransform;
					bool m_useCaps;
					unsigned int m_sides, m_heightSegments, m_capSegments;
					bool m_smoothSides;
					float m_baseStartAngle, m_baseEndAngle, m_capStartAngle, m_capEndAngle;
					bool m_joinLastVertices;
			};
		}
	}
}

#endif
