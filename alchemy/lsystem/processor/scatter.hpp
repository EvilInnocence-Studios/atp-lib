#ifndef lsys_scatter_proc_h
#define lsys_scatter_proc_h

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
				class Scatter : public Processor
				{
					public:
						Scatter(Environment* env);

						LSYS_CLONE(Scatter);

						Scatter* setElement(std::string templateName);

						NodeList process();
				};
			}
		}
	}
}

#endif
