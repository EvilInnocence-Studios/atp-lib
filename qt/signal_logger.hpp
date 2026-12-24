#ifndef QT_SIGNAL_LOGGER_H
#define QT_SIGNAL_LOGGER_H

#include <QtGui/QStatusBar>
#include <QtGui/QSplashScreen>
#include <QtGui/QApplication>

#include "atc/logging/logger.hpp"

namespace ATC
{
	namespace Qt
	{
		class SignalLogger : public QObject, public ATC::Logging::Logger
		{
			Q_OBJECT;

			public:
				SignalLogger(ATC::Logging::Level level = ATC::Logging::LOG_INFO);
				~SignalLogger();

			signals:
				void logMessage(QString);

			protected:
				virtual void _log(std::string message, ATC::Logging::Level level = ATC::Logging::LOG_INFO);
		};
	}
}

#endif
