#ifndef ATC_GEOM_WELDER_H
#define ATC_GEOM_WELDER_H

#include "atc/geometry/mesh/mesh.hpp"

#include <vector>
#include <set>

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			class Welder
			{
				public:
					Welder(ATC::Geometry::Mesh* mesh, float tolerance);

					std::auto_ptr<ATC::Geometry::Mesh> weld(ATC::Geometry::Mesh* mesh);

				private:
					std::vector<std::set<unsigned int> > m_vertexMapping;
			};
		}
	}
}

#endif
