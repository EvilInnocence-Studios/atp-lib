#include "geometry.hpp"
#include "../environment.hpp"

#include "atc/geometry.hpp"
#include "../atom.hpp"
#include "../property.hpp"

#include "atc/logging.hpp"
#include "atc/atc.hpp"
#include "atc/file.hpp"
#include "atc/geometry/operators/coordinate_transformer.hpp"

#include <set>
#include <string>

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Generators
			{
				Geometry::Geometry(Environment* env) : Generator(env)
				{
					m_regrouper = NULL;
					m_mesh = NULL;
				}

				Geometry* Geometry::mesh(std::string meshName)
				{
					m_mesh = (*env())[meshName];
					return this;
				}

				Geometry* Geometry::regrouper(Regrouper* r)
				{
					m_regrouper = r;
					return this;
				}

				void Geometry::generate()
				{
					std::auto_ptr<ATC::Geometry::Mesh> newMesh = getGeometry();

					//Rescale texture maps
					ATC::Math::Vector uvScale = require("textureScale", ATC::Math::Vector(1.0f, 1.0f, 1.0f));
					ATC::Math::Vector textureOffset = require("textureOffset", ATC::Math::Vector::Null);
					unsigned int textureCount = newMesh->textures().size();
					for(unsigned int i=0; i<textureCount; i++)
					{
						ATC::Geometry::Vertex* texture = newMesh->texture(i);
						texture->location().x /= uvScale.x;
						texture->location().y /= uvScale.y;
						texture->location().z /= uvScale.z;

						texture->location() += textureOffset;
					}

					//Regroup object
					if(m_regrouper) m_regrouper->regroup(baseNode().get(), newMesh.get());

					ATC::Geometry::Operators::CoordinateTransformer trans;
					trans.system().origin(require("origin"));
					trans.system().xAxis(require("xAxis"));
					trans.system().yAxis(require("yAxis"));
					trans.system().zAxis(require("zAxis"));

					trans.toAbsolute(newMesh.get());

					if(m_mesh == NULL)
					{
						if(hasProperty("mesh"))
						{
							mesh((*this)["mesh"]);
						}
						else
						{
							mesh(Environment::defaultMeshName);
						}
					}

					mesh()->append(*(newMesh), false);
				}

				ATC::Geometry::Mesh* Geometry::mesh()
				{
					return m_mesh;
				}

				//----------------------------------------//

				BasicGeometry::BasicGeometry(Environment* env) : Geometry(env)
				{
					m_loadedMesh.reset(NULL);
				}

				BasicGeometry* BasicGeometry::load(std::string fileName)
				{
					(*this)["geometry"] = fileName;
					return this;
				}

				std::auto_ptr<ATC::Geometry::Mesh> BasicGeometry::getGeometry()
				{
					if(m_loadedMesh.get() == NULL) m_loadedMesh = ATC::Geometry::File::Wavefront::load(ATC::File::fullPath(require("geometry")));

					LOG_DEBUG("Generating geometry for \"" + baseNode()->fullName() + "\"");
					return std::auto_ptr<ATC::Geometry::Mesh>(new ATC::Geometry::Mesh(m_loadedMesh.get()));
				}

				AtomPtr BasicGeometry::atom(Environment* env, std::string file, std::string meshName, Regrouper* regrouper)
				{
					AtomPtr a(new Atom(env));
					GenPtr g(new Generators::BasicGeometry(env));
					dynamic_cast<Generators::BasicGeometry*>(g.get())
						->load(file)
						->mesh(meshName == "" ? Environment::defaultMeshName : meshName)
						->regrouper(regrouper);
					a->addGenerator(g);

					return a;
				}

				//----------------------------------------//

				Regrouper::Regrouper(Environment* env)
				{
					m_env = env;
				}

				Environment* Regrouper::env()
				{
					return m_env;
				}

				void Regrouper::regroup(AbstractNode* atom, ATC::Geometry::Mesh* mesh)
				{
					std::set<std::string> groups = mesh->groupNames();

					FOREACH(groups, groupName)
					{
						std::string newGroupName = newGroup(atom, *groupName);

						(*atom)["group"] = newGroupName;

						if(newGroupName == *groupName) continue;

						mesh->group(*groupName)->name(newGroupName);
					}
				}

			}
		}
	}
}