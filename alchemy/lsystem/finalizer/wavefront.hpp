#ifndef lsys_fin_wavefront_h
#define lsys_fin_wavefront_h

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
				class Wavefront : public Finalizer
				{
					public:
						Wavefront(Environment* env);

						LSYS_CLONE(Wavefront);

						void finalize();
				};
			}
		}
	}
}

#endif
