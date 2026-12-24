#ifndef lsys_branch_init_h
#define lsys_branch_init_h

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
				class Branch : public Initializer
				{
					public:
						Branch(Environment* env);

						LSYS_CLONE(Branch);

						void init();
				};
			}
		}
	}
}

#endif
