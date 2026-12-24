#ifndef alchemy_lsystem_proc_h
#define alchemy_lsystem_proc_h

#include "lsystem.hpp"
#include "property.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Node;
			class Environment;

			class Processor : public PropertyContainer
			{
				public:
					Processor(Environment* env);

					virtual Processor* clone(Environment* env) = 0;

					Environment* env();

					virtual NodeList process() = 0;

				private:
					Environment* m_env;
			};
		}
	}
}

#endif
