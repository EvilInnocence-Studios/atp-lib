#ifndef ATC_LOGGING_NULL_LOG
#define ATC_LOGGING_NULL_LOG

#include "logger.hpp"

namespace ATC
{
	namespace Logging
	{
		class NullLogger : public Logger
		{
			public:
				NullLogger(Level level = Logging::LOG_INFO);
				~NullLogger();

			protected:
				virtual void _log(std::string message, Level level = LOG_INFO);
		};

		Logger* getNullLogger();
	}
}

#endif
