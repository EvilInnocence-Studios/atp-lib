#ifndef alchemy_lsystem_finalizer_h
#define alchemy_lsystem_finalizer_h

#include "lsystem.hpp"
#include "property.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			class Environment;

			class Finalizer : public PropertyContainer
			{
				public:
					Finalizer(Environment* env);

					virtual Finalizer* clone(Environment* env) = 0;

					Environment* env();

					virtual void finalize() = 0;

				private:
					Environment* m_env;
			};
		}
	}
}

#endif
