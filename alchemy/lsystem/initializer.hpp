#ifndef alchemy_lsystem_init_h
#define alchemy_lsystem_init_h

#include "property.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class AbstractNode;
			class Environment;

			class Initializer : public PropertyContainer
			{
				public:
					Initializer(Environment* env);

					virtual Initializer* clone(Environment* env) = 0;

					Environment* env();

					virtual void init() = 0;

				private:
					Environment* m_env;
			};
		}
	}
}

#endif
