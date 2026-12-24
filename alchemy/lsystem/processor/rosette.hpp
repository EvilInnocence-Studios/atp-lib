#ifndef lsys_rosette_proc_h
#define lsys_rosette_proc_h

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
				class Rosette : public Processor
				{
					public:
						Rosette(Environment* env);

						LSYS_CLONE(Rosette);

						Rosette* setElement(std::string templateName);

						NodeList process();
				};
			}
		}
	}
}

#endif
