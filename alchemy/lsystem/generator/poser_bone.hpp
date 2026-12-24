#ifndef alchemy_lsys_gen_bone_h
#define alchemy_lsys_gen_bone_h

#include "../lsystem.hpp"
#include "../generator.hpp"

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
				class PoserBone : public Generator
				{
					public:
						PoserBone(Environment* env);

						LSYS_CLONE(PoserBone);

						void generate();
				};
			}
		}
	}
}

#endif
