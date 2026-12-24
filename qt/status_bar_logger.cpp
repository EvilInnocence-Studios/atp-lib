#include "status_bar_logger.hpp"

namespace ATC
{
	namespace Qt
	{
		StatusBarLogger::StatusBarLogger(QStatusBar* bar)
		{
			setTemplate("{MESSAGE}");
			setStatusBar(bar);
		}

		StatusBarLogger::~StatusBarLogger()
		{
		}

		void StatusBarLogger::setStatusBar(QStatusBar* bar)
		{
			m_statusBar = bar;
		}

		void StatusBarLogger::_log(std::string message, ATC::Logging::Level level)
		{
			m_statusBar->showMessage(getCompiledMessage(message, level).c_str());
		}
	}
}