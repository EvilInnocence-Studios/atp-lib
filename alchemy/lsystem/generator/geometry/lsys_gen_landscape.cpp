#include "landscape.hpp"

#include "../../environment.hpp"
#include "../../atom.hpp"
#include "../../registry.hpp"

#include "atc/alchemy/adaptive_landscape.hpp"
#include "atc/graphics/procedural/awe/heightmap.hpp"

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
					Landscape::Landscape(Environment* env) : Geometry(env)
					{
					}

					std::auto_ptr<ATC::Geometry::Mesh> Landscape::getGeometry()
					{
						std::string code = require("code");
						float size = require("size", 1.0f);
						int resolution = require("resolution", 10000);
						int maxDepth = require("maxDepth", 35);
						bool zeroOrigin = require("zeroOrigin", true);
						std::string group = require("groupName", "landscape");
						std::string material = require("materialName", "landscape");

						ATC::AWE::HeightMap heightmap;
						heightmap.setCode(code);

						ATC::Alchemy::AdaptiveLandscape landscape(&heightmap);
						landscape.reset(size, size);
						landscape.maxDepth(maxDepth);
						landscape.maxTriangles(resolution);
						landscape.tesselate();

						std::auto_ptr<ATC::Geometry::Mesh> mesh = landscape.getObject();
						
						mesh->group("landscape")->name(group);
						mesh->material("landscape")->name(material);

						if(zeroOrigin)
						{
							ATC::Geometry::Operators::Transformer trans;
							trans.translate(ATC::Math::Vector(0.0f, -heightmap.getHeight(0.0f, 0.0f), 0.0f));
							trans.transformMesh(mesh.get());
						}

						return mesh;
					}
				}
			}
		}
	}
}
