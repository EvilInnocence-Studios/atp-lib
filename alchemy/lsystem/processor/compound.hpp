#ifndef lsys_compound_proc_h
#define lsys_compound_proc_h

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
				class Compound : public Processor
				{
					public:
						Compound(Environment* env);

						LSYS_CLONE(Compound);

						Compound* addElement(std::string templateName);
						NodeList process();
				};
			}
		}
	}
}

#endif
