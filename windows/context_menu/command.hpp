#ifndef CONTEXT_MENU_COMMAND_H
#define CONTEXT_MENU_COMMAND_H

#include <direct.h>
#include <io.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <vector>
#include <string>
#include "base.hpp"

#include "atc/concurrency.hpp"

namespace ATC
{
	namespace Windows
	{
		namespace ContextMenu
		{
			class Command : public MenuBase
			{
				public:
					Command(){}
					Command(std::string text, std::string help, std::string verb) : MenuBase(text,help,verb){}
					~Command(){}

					STDMETHODIMP createMenu(HMENU hMenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags, UINT idCmdCurrent = 0);
					MenuBase* getMenu(UINT_PTR idCmd);

					void process(std::vector<std::string> files);
					void cancel();
					std::string getStatus();
					float getPercentDoneFile();
					float getPercentDoneTotal();
					std::string getCurrentFile();
					bool isDone();

				protected:
					void _createMenu(HMENU hMenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags,  UINT idCmdCurrent);
					virtual void _process();
					virtual void _processFile(std::string fileName) = 0;

					ATC::Concurrency::Status m_status;

				private:
					unsigned int m_curFileIndex;
					std::vector<std::string> m_fileList;
					boost::thread m_processingThread;
			};
		}
	}
}

#endif
