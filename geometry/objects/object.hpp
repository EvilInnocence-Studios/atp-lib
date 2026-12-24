#ifndef ATC_GEOMETRY_OBJECTS_LIB_INC
#define ATC_GEOMETRY_OBJECTS_LIB_INC

#include <string>

#include "atc/geometry/mesh/mesh.hpp"

#include "boost/shared_ptr.hpp"

namespace ATC
{
	namespace Geometry
	{
		class Object
		{
			public:
				Object();

				std::auto_ptr<ATC::Geometry::Mesh> getMesh();

				virtual void appendMesh(ATC::Geometry::Mesh* mesh) = 0;
		};
	}
}

#endif
