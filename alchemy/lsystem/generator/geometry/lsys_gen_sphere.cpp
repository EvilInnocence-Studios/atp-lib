#include "sphere.hpp"

#include "../../environment.hpp"
#include "../../atom.hpp"

#include "atc/geometry/objects/sphere.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Generators
			{
				namespace Geom
				{
					Sphere::Sphere(Environment* env) : Geometry(env)
					{
					}

					std::auto_ptr<ATC::Geometry::Mesh> Sphere::getGeometry()
					{
						ATC::Geometry::Objects::Sphere sphere;

						sphere.startAngle(require("startAngle", -1.57f));
						sphere.endAngle(require("endAngle", 1.57f));
						sphere.segments((int)require("segments", 8));
						sphere.radius(require("radius", 1.0f));

						std::auto_ptr<ATC::Geometry::Mesh> mesh = sphere.getMesh();

						mesh->group("sphere")->name(require("groupName"));
						mesh->material("default")->name(require("materialName"));

						return mesh;
					}
				}
			}
		}
	}
}