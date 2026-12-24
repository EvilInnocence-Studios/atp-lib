#ifndef lsys_grid_proc_h
#define lsys_grid_proc_h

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
				class Grid : public Processor
				{
					public:
						Grid(Environment* env);

						LSYS_CLONE(Grid);

						Grid* setElement(std::string templateName);

						NodeList process();
				};
			}
		}
	}
}

#endif
