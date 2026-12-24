#include "wavefront.hpp"

#include "../environment.hpp"

#include "atc/string.hpp"
#include "atc/geometry.hpp"
#include "atc/file.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Finalizers
			{
				Wavefront::Wavefront(Environment* env) :Finalizer(env)
				{
				}

				void Wavefront::finalize()
				{
					std::string objName = require("objectName");
					std::string objBase = require("objectPath", "\\runtime\\geometries\\Evilinnocence\\lsys\\");
					bool useRandom = require("useRandom", true);
					ATC::Math::Vector scale = require("objectScale", ATC::Math::Vector(1.0f, 1.0f, 1.0f));
					std::string meshName = require("meshName", Environment::defaultMeshName);

					ATC::Geometry::Mesh* mesh = (*env())[meshName];

					//Scale mesh
					ATC::Geometry::Operators::Transformer trans;
					trans.scale(scale);
					trans.transformMesh(mesh);

					//Weld mesh
					ATC::Geometry::Operators::Welder welder(mesh, 0.00001f);
					std::auto_ptr<ATC::Geometry::Mesh> weldedMesh = welder.weld(mesh);

					std::string randKey = ATC::String::toString<>(time(NULL));
					std::string objFile = useRandom
						? objBase + objName + "_" + randKey + ".obj"
						: objBase + objName + ".obj";
					ATC::Geometry::File::Wavefront::save(objFile, weldedMesh.get());
				}
			}
		}
	}
}