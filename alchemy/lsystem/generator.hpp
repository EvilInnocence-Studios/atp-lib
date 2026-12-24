#ifndef alchemy_lsystem_gen_h
#define alchemy_lsystem_gen_h

#include "property.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Atom;
			class Environment;

			class Generator : public PropertyContainer
			{
				public:
					Generator(Environment* env);

					virtual Generator* clone(Environment* env) = 0;

					Environment* env();

					virtual void generate() = 0;

				private:
					Environment* m_env;
			};
		}
	}
}

#endif
