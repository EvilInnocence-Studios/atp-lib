#ifndef lsys_random_init_h
#define lsys_random_init_h

#include "../initializer.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Environment;

			namespace Initializers
			{
				class Randomize : public Initializer
				{
					public:
						Randomize(Environment* env);

						LSYS_CLONE(Randomize);

						void init();
				};
			}
		}
	}
}

#endif
