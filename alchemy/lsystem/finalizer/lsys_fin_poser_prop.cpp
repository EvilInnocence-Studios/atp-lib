#include "poser_prop.hpp"

#include "../environment.hpp"

#include "atc/string.hpp"
#include "atc/poser.hpp"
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
				PoserProp::PoserProp(Environment* env) :Finalizer(env)
				{
				}

				void PoserProp::finalize()
				{
					std::string runtime = require("runtimeRoot", ATC::Poser::getRuntimeRoot(ATC::File::fullPath("")));
					std::string objName = require("objectName");
					std::string objBase = require("objectPath", "\\runtime\\geometries\\Evilinnocence\\lsys\\");
					ATC::Math::Vector scale = require("objectScale", ATC::Math::Vector(1.0f, 1.0f, 1.0f));
					std::string propName = require("propName");
					std::string propBase = require("propFile", "\\runtime\\libraries\\props\\EvilInnocence\\Digital Alchemy\\Last Generated Object.pp2");
					std::string templateFile = require("templateFile", "template.pp2");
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
					std::string objFile = objBase + objName + "_" + randKey + ".obj";
					ATC::Geometry::File::Wavefront::save(runtime + objFile, weldedMesh.get());

					std::string propFile = runtime + propBase;
					ATC::Poser::Nodes::RootNode prop;
					prop.loadFromFile(ATC::File::fullPath(templateFile));
					prop.stubProp(propName)->clearSubNodes();
					prop.stubProp(propName)->addSubNode("storageOffset 0 0.3487 0");
					prop.stubProp(propName)->addSubNode(std::string("objFileGeom 0 0 ") + ATC::String::str_replace(objFile,"\\",":"));
					prop.saveToFile(propFile);
				}
			}
		}
	}
}