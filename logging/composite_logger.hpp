#ifndef ATC_LOGGING_COMPOSITE_LOG
#define ATC_LOGGING_COMPOSITE_LOG

#include "logger.hpp"

#include <set>

namespace ATC
{
	namespace Logging
	{
		class CompositeLogger : public Logger
		{
			public:
				CompositeLogger(Level level = Logging::LOG_INFO);
				~CompositeLogger();

				void addLogger(std::shared_ptr<ATC::Logging::Logger> logger);
				void removeLogger(Logger* oldLogger);

			protected:
				virtual void _log(std::string message, Level level = LOG_INFO);

			private:
				std::set<std::shared_ptr<ATC::Logging::Logger> > m_loggers;
		};
	}
}

#endif
