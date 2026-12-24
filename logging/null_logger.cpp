#include "null_logger.hpp"

namespace ATC
{
	namespace Logging
	{
		NullLogger::NullLogger(Level level) : Logger(level)
		{
		}

		NullLogger::~NullLogger()
		{
		}

		void NullLogger::_log(std::string message, Level level)
		{
			//Do nothing
		}

		Logger* getNullLogger()
		{
			static NullLogger* logger = NULL;
			
			if(logger==NULL)
			{
				logger = new NullLogger();
			}

			return dynamic_cast<Logger*>(logger);
		}
	}
}
