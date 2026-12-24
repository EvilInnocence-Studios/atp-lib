#include "composite_logger.hpp"

#include "atc/atc.hpp"

namespace ATC
{
	namespace Logging
	{
		CompositeLogger::CompositeLogger(Level level) : Logger(level)
		{
		}

		CompositeLogger::~CompositeLogger()
		{
		}

		void CompositeLogger::addLogger(std::shared_ptr<ATC::Logging::Logger> logger)
		{
			m_loggers.insert(logger);
		}

		void CompositeLogger::removeLogger(Logger* oldLogger)
		{
			FOREACH(m_loggers, logger)
			{
				if((*logger).get() == oldLogger)
				{
					m_loggers.erase(logger);
					return;
				}
			}
		}

		void CompositeLogger::_log(std::string message, Level level)
		{
			FOREACH(m_loggers,logger)
			{
				try {
					(*logger)->log(message, level);
				}
				catch(...) {
					//Don't let problems with one logger stop the others from logging
				}
			}
		}
	}
}
