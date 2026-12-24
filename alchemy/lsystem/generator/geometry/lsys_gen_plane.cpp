#include "plane.hpp"

#include "../../environment.hpp"
#include "../../atom.hpp"
#include "../../registry.hpp"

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
					Plane::Plane(Environment* env) : Geometry(env)
					{
					}

					std::auto_ptr<ATC::Geometry::Mesh> Plane::getGeometry()
					{
						ATC::Geometry::Objects::Plane plane;

						float width = require("width", 1.0f);
						float height = require("height", 1.0f);
						int rows = require("rows", 1);
						int columns = require("columns", 1);

						plane.width(width);
						plane.height(height);
						plane.rows(rows);
						plane.columns(columns);

						std::auto_ptr<ATC::Geometry::Mesh> mesh = plane.getMesh();

						ATC::Geometry::Operators::Transformer trans;
						trans.translate(ATC::Math::Vector(0.0f, height / 2.0f, 0.0f));
						trans.transformMesh(mesh.get());

						mesh->group("plane")->name(require("groupName"));
						mesh->material("default")->name(require("materialName"));

						return mesh;
					}
				}
			}
		}
	}
}