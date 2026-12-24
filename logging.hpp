#ifndef atc_logging_h
#define atc_logging_h

#include <string>
#include <memory>

#define LOG_DEBUG(msg) ATC::Logging::log(msg, ATC::Logging::LOG_DEBUG)			//Information useful when debugging issues
#define LOG_INFO(msg) ATC::Logging::log(msg, ATC::Logging::LOG_INFO)			//Information about what's going on that should be shown to users
#define LOG_WARNING(msg) ATC::Logging::log(msg, ATC::Logging::LOG_WARNING)		//Something isn't as expected, but processing can continue
#define LOG_ERROR(msg) ATC::Logging::log(msg, ATC::Logging::LOG_ERROR)			//Something went wrong, and should be fixed
#define LOG_CRITICAL(msg) ATC::Logging::log(msg, ATC::Logging::LOG_CRITICAL)	//Some thing broke badly, and things are probably messed up.

namespace ATC
{
	namespace Logging
	{
		class Logger;

		enum Level {LOG_DEBUG, LOG_INFO, LOG_WARNING, LOG_ERROR, LOG_CRITICAL};

		void log(std::string msg, Level level = LOG_INFO);
		void addLogger(std::shared_ptr<Logger> newLogger);
		void removeLogger(Logger* oldLogger);
	}
}

#endif
