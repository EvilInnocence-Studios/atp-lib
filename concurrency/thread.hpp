#ifndef CONCURRENCY_THREAD_H
#define CONCURRENCY_THREAD_H

#include "boost/thread.hpp"
#include <omp.h>

namespace ATC
{
	namespace Concurrency
	{
		namespace Thread
		{
			void kill(boost::thread* t);
		}

		class ThreadId
		{
			public:
				ThreadId();

				boost::thread::id boostThreadId();
				void boostThreadId(boost::thread::id id);

				int ompThreadId();
				void ompThreadId(int id);

				bool operator<(const ThreadId& id) const;

			private:
				boost::thread::id m_boostId;
				int m_ompId;
		};
	}
}

#endif
