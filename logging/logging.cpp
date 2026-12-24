#include "../logging.hpp"
#include "composite_logger.hpp"

namespace ATC
{
	namespace Logging
	{
		CompositeLogger logger(Logging::LOG_DEBUG);

		void log(std::string msg, Level level)
		{
			#pragma omp critical
			{
				try {
					logger.log(msg, level);
				}
				catch(...) {
					//Don't let logger exceptions crash the program
				}
			}
		}

		void addLogger(std::shared_ptr<Logger> newLogger)
		{
			logger.addLogger(newLogger);
		}

		void removeLogger(Logger* oldLogger)
		{
			logger.removeLogger(oldLogger);
		}
	}
}