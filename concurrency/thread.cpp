#include "thread.hpp"

namespace ATC
{
	namespace Concurrency
	{
		namespace Thread
		{
			void kill(boost::thread* t)
			{
				t->interrupt();	//Kill the thread
				t->join();		//Wait for it to die
			}
		}

		// ----------------------------------- //

		ThreadId::ThreadId()
		{
			m_boostId = boost::this_thread::get_id();
			m_ompId = omp_get_thread_num();
		}

		boost::thread::id ThreadId::boostThreadId()
		{
			return m_boostId;
		}

		void ThreadId::boostThreadId(boost::thread::id id)
		{
			m_boostId = id;
		}

		int ThreadId::ompThreadId()
		{
			return m_ompId;
		}

		void ThreadId::ompThreadId(int id)
		{
			m_ompId = id;
		}

		bool ThreadId::operator<(const ThreadId& id) const
		{
			return m_boostId < id.m_boostId || (m_boostId == id.m_boostId && m_ompId < id.m_ompId);
		}
	}
}
