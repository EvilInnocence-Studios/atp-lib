#include "registry.hpp"

#include "generator\geometry.hpp"
#include "generator\poser_bone.hpp"
#include "generator\poser_prop.hpp"
#include "generator\geometry\plane.hpp"
#include "generator\geometry\sphere.hpp"
#include "generator\geometry\spline.hpp"
#include "generator\geometry\landscape.hpp"
#include "generator\geometry\leaf.hpp"

#include "initializer\branch.hpp"
#include "initializer\randomize.hpp"

#include "processor\array.hpp"
#include "processor\box.hpp"
#include "processor\compound.hpp"
#include "processor\grid.hpp"
#include "processor\branch.hpp"
#include "processor\scatter.hpp"
#include "processor\rosette.hpp"
#include "processor\leaf.hpp"

#include "finalizer\poser_prop.hpp"
#include "finalizer\wavefront.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			Registry::Registry(Environment* e)
			{
				if(e == NULL)
				{
					throw Exception::RegistryMissingEnvironment();
				}
					
				env(e);

				LSYS_REG_GEN("Landscape", Generators::Geom::Landscape);
				LSYS_REG_GEN("Leaf", Generators::Geom::Leaf);
				LSYS_REG_GEN("Plane", Generators::Geom::Plane);
				LSYS_REG_GEN("PoserBone", Generators::PoserBone);
				LSYS_REG_GEN("PoserProp", Generators::PoserProp);
				LSYS_REG_GEN("Sphere", Generators::Geom::Sphere);
				LSYS_REG_GEN("Spline", Generators::Geom::Spline);
				LSYS_REG_GEN("Wavefront", Generators::BasicGeometry);
				
				LSYS_REG_INIT("Branch", Initializers::Branch);
				LSYS_REG_INIT("Randomize", Initializers::Randomize);

				LSYS_REG_PROC("Array", Processors::Array);
				LSYS_REG_PROC("Box", Processors::Box);
				LSYS_REG_PROC("Branch", Processors::Branch);
				LSYS_REG_PROC("Compound", Processors::Compound);
				LSYS_REG_PROC("Grid", Processors::Grid);
				LSYS_REG_PROC("Leaf", Processors::Leaf);
				LSYS_REG_PROC("Scatter", Processors::Scatter);
				LSYS_REG_PROC("Rosette", Processors::Rosette);

				LSYS_REG_FIN("PoserProp", Finalizers::PoserProp);
				LSYS_REG_FIN("Wavefront", Finalizers::Wavefront);
			}

			Registry& Registry::getRegistry(Environment* e)
			{
				static Registry r(e);
				return r;
			}

			void Registry::env(Environment* e)
			{
				m_env = e;
			}

			Environment* Registry::env()
			{
				return m_env;
			}

			bool Registry::registerGenerator(std::string name, GenPtr obj)
			{
				m_generators[name] = obj;
				return true;
			}

			bool Registry::registerInitializer(std::string name, InitPtr obj)
			{
				m_initializers[name] = obj;
				return true;
			}

			bool Registry::registerProcessor(std::string name, ProcPtr obj)
			{
				m_processors[name] = obj;
				return true;
			}

			bool Registry::registerFinalizer(std::string name, FinPtr obj)
			{
				m_finalizers[name] = obj;
				return true;
			}

			GenPtr Registry::generator(std::string name)
			{
				return GenPtr(m_generators[name]->clone(m_env));
			}

			InitPtr Registry::initializer(std::string name)
			{
				return InitPtr(m_initializers[name]->clone(m_env));
			}

			ProcPtr Registry::processor(std::string name)
			{
				return ProcPtr(m_processors[name]->clone(m_env));
			}

			FinPtr Registry::finalizer(std::string name)
			{
				return FinPtr(m_finalizers[name]->clone(m_env));
			}
		}
	}
}