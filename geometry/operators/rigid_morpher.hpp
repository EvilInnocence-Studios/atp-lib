#ifndef GEOMETRY_RIGID_MORPHER_H
#define GEOMETRY_RIGID_MORPHER_H

#include "atc/geometry/mesh/mesh.hpp"

#include <set>
#include <string>

namespace ATC
{
	namespace Geometry
	{
		namespace Operators
		{
			class RigidMorpher
			{
				public:
					RigidMorpher();

					void makeRigid(ATC::Geometry::Mesh* originalObject, ATC::Geometry::Mesh* newObject, std::set<std::string> rigidGroups, bool conformToRigid = true);

				private:
					void transformRigidGroups(ATC::Geometry::Mesh* originalObject, ATC::Geometry::Mesh* newObject);

					std::vector<std::set<unsigned int> > getRigidGroups(ATC::Geometry::Mesh* object, std::set<std::string> rigidGroups);

					void getAvgDelta(
						ATC::Geometry::Mesh* originalObject,
						ATC::Geometry::Mesh* newObject,
						std::set<unsigned int> vertices,
						ATC::Math::Vector& avgInitial,
						ATC::Math::Vector& avgFinal
					);

					void getAvgRotation(
						ATC::Geometry::Mesh* originalObject,
						ATC::Geometry::Mesh* newObject,
						std::set<unsigned int> vertices,
						ATC::Math::Vector avgInitial,
						ATC::Math::Vector avgFinal,
						ATC::Math::Vector& axis,
						float& angle
					);

					float getAvgScaling(
						ATC::Geometry::Mesh* originalObject,
						ATC::Geometry::Mesh* newObject,
						std::set<unsigned int> vertices,
						ATC::Math::Vector avgInitial,
						ATC::Math::Vector avgFinal
					);
			};
		}
	}
}

#endif
