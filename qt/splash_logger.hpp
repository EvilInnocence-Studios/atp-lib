#ifndef QT_SPLASH_LOGGER_H
#define QT_SPLASH_LOGGER_H

#include <QtGui/QStatusBar>
#include <QtGui/QSplashScreen>
#include <QtGui/QApplication>

#include "atc/logging/logger.hpp"

namespace ATC
{
	namespace Qt
	{
		class SplashLogger : public ATC::Logging::Logger
		{
			public:
				SplashLogger(QApplication* app, QSplashScreen* screen);
				~SplashLogger();

				void setAlignment(int alignment);
				void setColor(QColor color);

				void setSplashScreen(QSplashScreen* screen);

			protected:
				virtual void _log(std::string message, ATC::Logging::Level level = ATC::Logging::LOG_INFO);

			private:
				QSplashScreen* m_screen;
				QApplication* m_app;
				int m_alignment;
				QColor m_color;
		};
	}
}

#endif
