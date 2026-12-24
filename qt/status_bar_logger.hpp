#ifndef QT_STATUS_LOGGER_H
#define QT_STATUS_LOGGER_H

#include <QtGui/QStatusBar>
#include <QtGui/QSplashScreen>
#include <QtGui/QApplication>

#include "atc/logging/logger.hpp"

namespace ATC
{
	namespace Qt
	{
		class StatusBarLogger : public ATC::Logging::Logger
		{
			public:
				StatusBarLogger(QStatusBar* bar = NULL);
				~StatusBarLogger();

				void setStatusBar(QStatusBar* bar);

			protected:
				virtual void _log(std::string message, ATC::Logging::Level level = ATC::Logging::LOG_INFO);

			private:
				QStatusBar* m_statusBar;
		};
	}
}

#endif
