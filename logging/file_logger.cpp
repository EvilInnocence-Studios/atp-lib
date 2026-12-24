#include "file_logger.hpp"

namespace ATC
{
	namespace Logging
	{
		FileLogger::FileLogger(std::string fileName, Level level) : Logger(level)
		{
			m_outFile.reset(new std::ofstream(fileName.c_str()));
		}

		FileLogger::~FileLogger()
		{
			m_outFile->close();
		}

		void FileLogger::_log(std::string message, Level level)
		{
			(*m_outFile) << getCompiledMessage(message, level) << std::endl;
		}
	}
}
