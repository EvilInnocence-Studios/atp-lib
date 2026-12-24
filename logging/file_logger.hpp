#ifndef ATC_LOGGING_FILE_LOG
#define ATC_LOGGING_FILE_LOG

#include <memory>
#include <string>
#include <iostream>
#include <fstream>

#include "logger.hpp"

namespace ATC
{
	namespace Logging
	{
		class FileLogger : public Logger
		{
			public:
				FileLogger(std::string fileName, Level level = Logging::LOG_INFO);
				~FileLogger();

			protected:
				virtual void _log(std::string message, Level level = LOG_INFO);

			private:
				std::auto_ptr<std::ofstream> m_outFile;
		};
	}
}

#endif
