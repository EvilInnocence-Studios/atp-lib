#ifndef lsys_gen_geom_landscape_h
#define lsys_gen_geom_landscape_h

#include "../geometry.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Environment;
			class Atom;

			namespace Generators
			{
				namespace Geom
				{
					class Landscape : public Generators::Geometry
					{
						public:
							Landscape(Environment* env);

							LSYS_CLONE(Landscape);

							std::auto_ptr<ATC::Geometry::Mesh> getGeometry();
					};
				}
			}
		}
	}
}

#endif
