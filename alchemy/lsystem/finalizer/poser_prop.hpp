#ifndef lsys_fin_poser_prop_h
#define lsys_fin_poser_prop_h

#include "../lsystem.hpp"
#include "../finalizer.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			namespace Finalizers
			{
				class PoserProp : public Finalizer
				{
					public:
						PoserProp(Environment* env);

						LSYS_CLONE(PoserProp);

						void finalize();
				};
			}
		}
	}
}

#endif
