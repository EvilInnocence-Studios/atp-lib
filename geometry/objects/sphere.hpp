#ifndef atc_geom_sphere_h
#define atc_geom_sphere_h

#include "object.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			class Sphere : public ATC::Geometry::Object
			{
				public:
					Sphere();

					Sphere* radius(float r);
					float radius();

					Sphere* startAngle(float a);
					float startAngle();

					Sphere* endAngle(float a);
					float endAngle();

					Sphere* segments(unsigned int s);
					unsigned int segments();

					void appendMesh(ATC::Geometry::Mesh* mesh);

				private:
					float m_radius;
					float m_startAngle;
					float m_endAngle;
					unsigned int m_segments;
			};
		}
	}
}

#endif
