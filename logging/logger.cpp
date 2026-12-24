#include "logger.hpp"

#include <time.h>
#include <ctime>

#include "atc/string.hpp"
#include "null_logger.hpp"

#include "boost/thread.hpp"

namespace ATC
{
	namespace Logging
	{
		Logger::Logger(Level level)
		{
			setTemplate("[{LEVEL}]\t[{THREAD}] {TIME}\t{MESSAGE}");
			minLevel(level);
			enable();
		}

		Logger::~Logger()
		{
		}

		void Logger::log(std::string message, Level level)
		{
			if(level < minLevel() || !enabled()) return;

			_log(message, level);
		}

		void Logger::minLevel(Level level)
		{
			m_minLevel = level;
		}

		Level Logger::minLevel()
		{
			return m_minLevel;
		}

		void Logger::enable()
		{
			m_enabled = true;
		}

		void Logger::disable()
		{
			m_enabled = false;
		}

		bool Logger::enabled()
		{
			return m_enabled;
		}

		std::string Logger::getCurTime()
		{
			time_t curTime = time(NULL);
			tm localTime;
			localtime_s(&localTime,&curTime);

			std::string hours = ATC::String::toString<>(localTime.tm_hour);
			if(localTime.tm_hour < 10) hours = "0" + hours;

			std::string minutes = ATC::String::toString<>(localTime.tm_min);
			if(localTime.tm_min < 10) minutes = "0" + minutes;

			std::string seconds = ATC::String::toString<>(localTime.tm_sec);
			if(localTime.tm_sec < 10) seconds = "0" + seconds;

			std::string time = ATC::String::toString<>((double)clock() / (double)CLOCKS_PER_SEC);

			return hours + ":" + minutes + ":" + seconds + " " + time;
		}

		std::string Logger::getLevel(Level level)
		{
			switch(level)
			{
				case LOG_DEBUG:		return "Debug";		break;
				case LOG_INFO:		return "Info";		break;
				case LOG_WARNING:	return "Warning";	break;
				case LOG_ERROR:		return "Error";		break;
				case LOG_CRITICAL:	return "Critical";	break;
			}

			return "";
		}

		void Logger::setTemplate(std::string t)
		{
			m_template = t;
		}

		std::string Logger::getTemplate()
		{
			return m_template;
		}

		std::string Logger::getCompiledMessage(std::string message, Level level)
		{
			std::string msgCompiled = m_template;

			msgCompiled = ATC::String::str_replace(msgCompiled,"{LEVEL}",getLevel(level));
			msgCompiled = ATC::String::str_replace(msgCompiled,"{THREAD}", ATC::String::toString<>(boost::this_thread::get_id()));
			msgCompiled = ATC::String::str_replace(msgCompiled,"{TIME}",getCurTime());
			msgCompiled = ATC::String::str_replace(msgCompiled,"{MESSAGE}",message);

			return msgCompiled;
		}
	}
}
