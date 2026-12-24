#ifndef lsys_gen_geom_leaf_h
#define lsys_gen_geom_leaf_h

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
					class Leaf : public Generators::Geometry
					{
						public:
							Leaf(Environment* env);

							LSYS_CLONE(Leaf);

							std::auto_ptr<ATC::Geometry::Mesh> getGeometry();
					};
				}
			}
		}
	}
}

#endif
