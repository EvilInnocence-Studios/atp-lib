#include "generator.hpp"
#include "environment.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			Generator::Generator(Environment* env)
			{
				m_env = env;
			}

			Environment* Generator::env()
			{
				return m_env;
			}
		}
	}
}