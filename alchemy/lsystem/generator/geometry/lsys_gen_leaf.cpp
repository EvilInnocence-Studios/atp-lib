#include "leaf.hpp"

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
					Leaf::Leaf(Environment* env) : Geometry(env)
					{
					}

					std::auto_ptr<ATC::Geometry::Mesh> Leaf::getGeometry()
					{
						//Get relevant nodes
						AbstractNodePtr curNode = baseNode()->parent();
						AbstractNodePtr nextNode = (*curNode)["nextNode"];

						//Create cylinder
						ATC::Geometry::Objects::Cylinder cyl;
						cyl.sides((int)require("sides"));
						cyl.baseStartAngle((float)curNode->require("startAngle"));
						cyl.baseEndAngle((float)curNode->require("endAngle"));
						cyl.capStartAngle((float)nextNode->require("startAngle"));
						cyl.capEndAngle((float)nextNode->require("endAngle"));
						cyl.useCaps(false);

						//Transform cylinder
						cyl.capTransform().clear();
						cyl.capTransform().scale((*nextNode)["curRadius"]);
						cyl.capTransform().translate((ATC::Math::Vector)(*nextNode)["cylCenter"]);
						cyl.capTransform().append(nextNode->transform());

						cyl.baseTransform().clear();
						cyl.baseTransform().scale((*curNode)["curRadius"]);
						cyl.baseTransform().translate((ATC::Math::Vector)(*curNode)["cylCenter"]);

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
