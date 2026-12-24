#ifndef ATC_GEOMETRY_PLANE_LIB_INC
#define ATC_GEOMETRY_PLANE_LIB_INC

#include "atc/geometry/mesh/mesh.hpp"
#include "atc/geometry/objects/object.hpp"

#include "boost/shared_ptr.hpp"

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			class Plane : public ATC::Geometry::Object
			{
				public:
					Plane(float w = 1.0, float h = 1.0, unsigned int r = 1, unsigned int c = 1);

					void appendMesh(ATC::Geometry::Mesh* mesh);

					float width();
					void width(float w);

					float height();
					void height(float h);

					unsigned int rows();
					void rows(unsigned int r);

					unsigned int columns();
					void columns(unsigned int c);

					unsigned int vertexOffset(unsigned int x, unsigned int y);

				private:
					float m_width;
					float m_height;
					unsigned int m_rows;
					unsigned int m_cols;
			};
		}
	}
}

#endif
