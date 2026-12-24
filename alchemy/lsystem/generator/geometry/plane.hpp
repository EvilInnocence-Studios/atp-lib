#ifndef lsys_gen_geom_plane_h
#define lsys_gen_geom_plane_h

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
					class Plane : public Generators::Geometry
					{
						public:
							Plane(Environment* env);

							LSYS_CLONE(Plane);

							std::auto_ptr<ATC::Geometry::Mesh> getGeometry();
					};
				}
			}
		}
	}
}

#endif
