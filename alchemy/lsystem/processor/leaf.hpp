#ifndef lsys_leaf_proc_h
#define lsys_leaf_proc_h

#include "../processor.hpp"

#include <string>

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Environment;

			namespace Processors
			{
				class Leaf : public Processor
				{
					public:
						Leaf(Environment* env);

						LSYS_CLONE(Leaf);

						NodeList process();
				};
			}
		}
	}
}

#endif
