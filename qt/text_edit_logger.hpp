#ifndef QT_TEXT_EDIT_LOGGER_H
#define QT_TEXT_EDIT_LOGGER_H

#include <QtGui/QPlainTextEdit>
#include <QtGui/QSplashScreen>
#include <QtGui/QApplication>

#include "atc/logging/logger.hpp"

namespace ATC
{
	namespace Qt
	{
		class TextEditLogger : public ATC::Logging::Logger
		{
			public:
				TextEditLogger(QPlainTextEdit* bar = NULL);
				~TextEditLogger();

				void setEditBox(QPlainTextEdit* box);

			protected:
				virtual void _log(std::string message, ATC::Logging::Level level = ATC::Logging::LOG_INFO);

			private:
				QPlainTextEdit* m_editBox;
		};
	}
}

#endif
