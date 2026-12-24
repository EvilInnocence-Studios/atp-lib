#include "splash_logger.hpp"

namespace ATC
{
	namespace Qt
	{
		SplashLogger::SplashLogger(QApplication* app, QSplashScreen* screen)
		{
			setTemplate("{MESSAGE}");
			setSplashScreen(screen);
			m_app = app;
		}

		SplashLogger::~SplashLogger()
		{
		}

		void SplashLogger::setAlignment(int alignment)
		{
			m_alignment = alignment;
		}

		void SplashLogger::setColor(QColor color)
		{
			m_color = color;
		}

		void SplashLogger::setSplashScreen(QSplashScreen* screen)
		{
			m_screen = screen;
		}

		void SplashLogger::_log(std::string message, ATC::Logging::Level level)
		{
			m_screen->showMessage(getCompiledMessage(message, level).c_str(),m_alignment, m_color);
			m_app->processEvents();
		}
	}
}