
#include "text_edit_logger.hpp"

namespace ATC
{
	namespace Qt
	{
		TextEditLogger::TextEditLogger(QPlainTextEdit* bar)
		{
			setTemplate("{MESSAGE}");
			setEditBox(bar);
		}

		TextEditLogger::~TextEditLogger()
		{
		}

		void TextEditLogger::setEditBox(QPlainTextEdit* box)
		{
			m_editBox = box;
		}

		void TextEditLogger::_log(std::string message, ATC::Logging::Level level)
		{
			m_editBox->appendPlainText(getCompiledMessage(message,level).c_str());
		}
	}
}