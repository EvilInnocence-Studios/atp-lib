#include "timer.hpp"

#include "atc\atc.hpp"

bool ATC::Profiling::Timer::m_isProfilingOn = false;
ATC::Profiling::Timer* ATC::Profiling::Timer::m_curTimer = NULL;
std::string ATC::Profiling::Timer::m_fileName = "";
boost::date_time::microsec_clock<boost::posix_time::ptime> ATC::Profiling::Timer::m_clock;

namespace ATC
{
	namespace Profiling
	{
		void Timer::init(std::string fileName)
		{
			m_isProfilingOn = true;
			start("ROOT");
			m_curTimer->m_parent = NULL;

			m_fileName = fileName;
		}

		void Timer::start(std::string name)
		{
			if(!m_isProfilingOn) return;
			Timer* newTimer = new Timer();
			newTimer->m_name = name;
			newTimer->m_parent = m_curTimer;
			newTimer->m_startTime = m_clock.universal_time();
			if(m_curTimer != NULL)
			{
				m_curTimer->m_subTimers.push_back(newTimer);
			}
			else
			{
				m_curTimer = newTimer;
			}

		}

		void Timer::end()
		{
			if(!m_isProfilingOn) return;
			m_curTimer->m_endTime = m_clock.universal_time();
			m_curTimer->m_duration = m_curTimer->m_endTime - m_curTimer->m_endTime;
			m_curTimer = m_curTimer->m_parent;
		}

		bool Timer::less(Timer* first, Timer* second)
		{
			return first->m_duration < second->m_duration;
		}

		void Timer::save(std::ofstream& outFile)
		{
			if(!m_isProfilingOn) return;
			std::string offset = "";
			Timer* parent = m_parent;
			while(parent != NULL)
			{
				offset += "\t";
				parent = parent->m_parent;
			}

			outFile << std::setw(50) << offset + m_name << m_duration << "\n";

			std::sort(m_subTimers.begin(), m_subTimers.end(), less);
			FOREACH(m_subTimers, timer)
			{
				(*timer)->save(outFile);
			}
		}

		Timer::Timer()
		{
		}

		Timer::~Timer()
		{
			if(!m_isProfilingOn) return;
			if(m_parent != NULL) return;

			end();

			std::ofstream outFile;
			outFile.open(m_fileName.c_str());
			save(outFile);
			outFile.close();
		}
	}
}
