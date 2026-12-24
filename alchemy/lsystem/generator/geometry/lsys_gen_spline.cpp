#include "spline.hpp"

#include "../../environment.hpp"
#include "../../atom.hpp"

#include "atc/geometry/objects/cylinder.hpp"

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
					Spline::Spline(Environment* env) : Geometry(env)
					{
					}

					std::auto_ptr<ATC::Geometry::Mesh> Spline::getGeometry()
					{
						//Get relevant nodes
						AbstractNodePtr curNode = baseNode()->parent();
						AbstractNodePtr nextNode = (*curNode)["nextNode"];

						if(!nextNode)
						{
							return std::auto_ptr<ATC::Geometry::Mesh>(new ATC::Geometry::Mesh());
						}

						//Create cylinder
						ATC::Geometry::Objects::Cylinder cyl;
						cyl.sides((int)require("sides"));
						cyl.useCaps(false);

						//Transform cylinder
						cyl.capTransform().clear();
						cyl.capTransform().scale((*nextNode)["curRadius"]);
						cyl.capTransform().append(nextNode->transform());
						cyl.baseTransform().clear();
						cyl.baseTransform().scale((*curNode)["curRadius"]);

						//Get cylinder mesh
						std::auto_ptr<ATC::Geometry::Mesh> mesh = cyl.getMesh();

						//Rename groups and materials
						mesh->group("cylinder")->name(require("groupName", "cylinder"));
						mesh->material("default")->name(require("materialName", "default"));

						return mesh;
					}
				}
			}
		}
	}
}
