#ifndef ATC_GEOMETRY_HEIGHTMAP_LIB_INC
#define ATC_GEOMETRY_HEIGHTMAP_LIB_INC

#include "atc/geometry/mesh/mesh.hpp"
#include "atc/geometry/objects/object.hpp"

#include <map>

namespace ATC
{
	namespace Geometry
	{
		namespace Objects
		{
			class HeightMap : public ATC::Geometry::Object
			{
				public:
					HeightMap(unsigned int width, unsigned int height);

					void appendMesh(ATC::Geometry::Mesh* mesh);

					void altitude(unsigned int x, unsigned int y, float val);
					float altitude(unsigned int x, unsigned int y);

					unsigned int width();
					unsigned int height();

					ATC::Math::Vector location(unsigned int x, unsigned int y);

				private:
					unsigned int m_width, m_height;
					std::map<unsigned int, std::map<unsigned int, float> > m_altitudes;
			};
		}
	}
}

#endif
