#ifndef alchemy_lsys_gen_geom_h
#define alchemy_lsys_gen_geom_h

#include "../lsystem.hpp"
#include "../generator.hpp"

#include <memory>
#include <string>

namespace ATC
{
	namespace Geometry
	{
		class Mesh;
	}
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Environment;
			class Atom;

			namespace Generators
			{
				class Regrouper
				{
					public:
						Regrouper(Environment* env);

						Environment* env();

						void regroup(AbstractNode* atom, ATC::Geometry::Mesh* mesh);

					protected:
						virtual std::string newGroup(AbstractNode* atom, std::string oldGroup) = 0;

					private:
						Environment* m_env;
				};

				class Geometry : public Generator
				{
					public:
						Geometry(Environment* env);

						Geometry* mesh(std::string meshName);
						Geometry* regrouper(Regrouper* r);

						void generate();

					protected:
						ATC::Geometry::Mesh* mesh();
						virtual std::auto_ptr<ATC::Geometry::Mesh> getGeometry() = 0;

					private:
						ATC::Geometry::Mesh* m_mesh;
						Regrouper* m_regrouper;
				};

				class BasicGeometry : public Geometry
				{
					public:
						BasicGeometry(Environment* env);

						LSYS_CLONE(BasicGeometry);

						BasicGeometry* load(std::string fileName);

						static AtomPtr atom(Environment* env, std::string file, std::string meshName = "", Regrouper* regrouper = NULL);

					protected:
						std::auto_ptr<ATC::Geometry::Mesh> getGeometry();

					private:
						std::auto_ptr<ATC::Geometry::Mesh> m_loadedMesh;
				};
			}
		}
	}
}

#endif
