#include "processor.hpp"
#include "environment.hpp"

namespace ATC
{
	namespace Alchemy
	{
		namespace Lsystem
		{
			Processor::Processor(Environment* env)
			{
				m_env = env;
			}

			Environment* Processor::env()
			{
				return m_env;
			}
		}
	}
}