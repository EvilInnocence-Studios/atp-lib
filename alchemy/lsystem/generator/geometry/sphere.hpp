#ifndef lsys_gen_geom_sphere_h
#define lsys_gen_geom_sphere_h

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
					class Sphere : public Generators::Geometry
					{
						public:
							Sphere(Environment* env);

							LSYS_CLONE(Sphere);

							std::auto_ptr<ATC::Geometry::Mesh> getGeometry();
					};
				}
			}
		}
	}
}

#endif
