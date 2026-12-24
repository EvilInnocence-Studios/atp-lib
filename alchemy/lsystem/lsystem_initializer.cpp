#include "initializer.hpp"
#include "environment.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			Initializer::Initializer(Environment* env)
			{
				m_env = env;
			}

			Environment* Initializer::env()
			{
				return m_env;
			}
		}
	}
}