#ifndef ATC_LOGGING_LOGGABLE
#define ATC_LOGGING_LOGGABLE

#include "../logging.hpp"

#include <string>

namespace ATC
{
	namespace Logging
	{
		class Logger
		{
			public:
				Logger(Level level = LOG_INFO);
				~Logger();

				void log(std::string message, Level level = LOG_INFO);

				void minLevel(Level level);
				Level minLevel();

				bool enabled();
				void enable();
				void disable();

				void setTemplate(std::string t);
				std::string getTemplate();

			protected:
				virtual void _log(std::string message, Level level = LOG_INFO) = 0;

				std::string getCurTime();
				std::string getLevel(Level level);
				std::string getCompiledMessage(std::string message, Level level);

			private:
				Level m_minLevel;
				std::string m_template;
				bool m_enabled;
		};
	}
}

#endif
