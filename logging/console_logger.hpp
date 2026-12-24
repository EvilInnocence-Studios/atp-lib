#ifndef ATC_LOGGING_CONSOLE_LOG
#define ATC_LOGGING_CONSOLE_LOG

#include <memory>
#include <string>
#include <iostream>

#include "logger.hpp"

namespace ATC
{
	namespace Logging
	{
		class ConsoleLogger : public Logger
		{
			public:
				ConsoleLogger(Level level = Logging::LOG_INFO);
				~ConsoleLogger();

			protected:
				virtual void _log(std::string message, Level level = LOG_INFO);
		};
	}
}

#endif
