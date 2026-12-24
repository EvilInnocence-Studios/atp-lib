#ifndef atc_profiling_timer
#define atc_profiling_timer

#include <string>
#include <vector>
#include <iostream>
#include <fstream>

#include "boost\date_time.hpp"
#include "boost\date_time\posix_time\posix_time.hpp"

#define PROFILE_START(text) ATC::Profiling::Timer::start(text)
#define PROFILE_END() ATC::Profiling::Timer::end()

namespace ATC
{
	namespace Profiling
	{
		class Timer
		{
			public:
				static void init(std::string fileName);
				static void start(std::string name);
				static void end();

				static bool less(Timer* first, Timer* second);

				Timer();
				~Timer();

				void save(std::ofstream& outFile);

			private:
				static bool m_isProfilingOn;
				static Timer* m_curTimer;
				static std::string m_fileName;
				static boost::date_time::microsec_clock<boost::posix_time::ptime> m_clock;

				std::string m_name;
				boost::posix_time::ptime m_startTime, m_endTime;
				boost::posix_time::time_duration m_duration;
				Timer* m_parent;
				std::vector<Timer*> m_subTimers;
		};
	}
}

#endif
