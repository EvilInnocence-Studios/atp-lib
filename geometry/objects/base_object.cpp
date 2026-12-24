#include "object.hpp"

namespace ATC
{
	namespace Geometry
	{
		Object::Object()
		{
		}

		std::auto_ptr<ATC::Geometry::Mesh> Object::getMesh()
		{
			//Create the mesh
			std::auto_ptr<ATC::Geometry::Mesh> mesh(new ATC::Geometry::Mesh());
			appendMesh(mesh.get());
			return mesh;
		}

	}
}
