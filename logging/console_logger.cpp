#include "console_logger.hpp"

namespace ATC
{
	namespace Logging
	{
		ConsoleLogger::ConsoleLogger(Level level) : Logger(level)
		{
		}

		ConsoleLogger::~ConsoleLogger()
		{
		}

		void ConsoleLogger::_log(std::string message, Level level)
		{
			std::cout << getCompiledMessage(message, level) << std::endl;
		}
	}
}
