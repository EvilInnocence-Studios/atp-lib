#include "signal_logger.hpp"

namespace ATC
{
	namespace Qt
	{
		SignalLogger::SignalLogger(ATC::Logging::Level level) : ATC::Logging::Logger(level)
		{
			setTemplate("{MESSAGE}");
		}

		SignalLogger::~SignalLogger()
		{
		}

		void SignalLogger::_log(std::string message, ATC::Logging::Level level)
		{
			emit logMessage(getCompiledMessage(message, level).c_str());
		}
	}
}
