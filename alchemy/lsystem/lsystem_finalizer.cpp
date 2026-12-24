#include "finalizer.hpp"
#include "environment.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			Finalizer::Finalizer(Environment* env)
			{
				m_env = env;
			}

			Environment* Finalizer::env()
			{
				return m_env;
			}
		}
	}
}