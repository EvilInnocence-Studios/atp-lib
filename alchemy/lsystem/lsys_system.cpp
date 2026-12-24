#include "system.hpp"

#include "environment.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			System::System(Environment* env)
			{
				m_env = env;
			}

			Environment* System::env()
			{
				return m_env;
			}
		}
	}
}