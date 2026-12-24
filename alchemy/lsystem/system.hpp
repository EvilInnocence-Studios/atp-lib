#ifndef atc_lsys_system_h
#define atc_lsys_system_h

#include "environment.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Environment;

			class System
			{
				public:
					System(Environment* env);

					Environment* env();

					virtual void generate() = 0;

				private:
					Environment* m_env;
			};
		}
	}
}

#endif
