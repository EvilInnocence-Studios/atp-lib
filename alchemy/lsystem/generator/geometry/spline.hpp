#ifndef lsys_gen_geom_spline_h
#define lsys_gen_geom_spline_h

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
					class Spline : public Generators::Geometry
					{
						public:
							Spline(Environment* env);

							LSYS_CLONE(Spline);

							std::auto_ptr<ATC::Geometry::Mesh> getGeometry();
					};
				}
			}
		}
	}
}

#endif
