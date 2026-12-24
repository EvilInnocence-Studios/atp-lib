#include "command.hpp"

#include "boost/thread.hpp"

namespace ATC
{
	namespace Windows
	{
		namespace ContextMenu
		{
			void Command::_createMenu(HMENU hMenu, UINT indexMenu, UINT idCmdFirst, UINT idCmdLast, UINT uFlags, UINT idCmdCurrent)
			{
				InsertMenu(hMenu, indexMenu, MF_STRING|MF_BYPOSITION, idCmdCurrent, (LPCWSTR)text().c_str());
			}

			MenuBase* Command::getMenu(UINT_PTR idCmd)
			{
				return (id() == idCmd) ? this : NULL;
			}

			void Command::process(std::vector<std::string> files)
			{
				m_fileList = files;
				m_curFileIndex = 0;

				m_status.setStatus("Starting...");
				m_status.setPercentDone(0.0);

				m_processingThread = boost::thread(boost::bind(&Command::_process,this));
			}

			void Command::_process()
			{
				for(m_curFileIndex = 0; m_curFileIndex < m_fileList.size(); m_curFileIndex++)
				{
					m_status.setPercentDone(0.0);

					char statusText[255];
					::sprintf_s(statusText,255,"Processing file %d of %d", m_curFileIndex + 1, m_fileList.size());
					m_status.setStatus(std::string(statusText));
				}

				m_status.setStatus("Done");
			}

			bool Command::isDone()
			{
				return m_status.getStatus() == "Done";
			}

			void Command::cancel()
			{
				ATC::Concurrency::Thread::kill(&m_processingThread);
				m_status.setStatus("Done");
				m_status.setPercentDone(0.0);
				m_curFileIndex = 0;
				m_fileList.clear();
			}

			std::string Command::getStatus()
			{
				return m_status.getStatus();
			}

			float Command::getPercentDoneFile()
			{
				return m_status.getPercentDone();
			}

			float Command::getPercentDoneTotal()
			{
				return m_status.getPercentDone()/(float)m_fileList.size() + (float)m_curFileIndex/(float)m_fileList.size();
			}

			std::string Command::getCurrentFile()
			{
				return m_fileList[m_curFileIndex];
			}
		}
	}
}
