#include "status.hpp"

#include <map>

#include "boost/thread.hpp"

namespace ATC
{
	namespace Concurrency
	{
		std::map<boost::thread::id, std::shared_ptr<Status>> threadStatuses;

		Status::Status(Status* parent) : m_subStatus(NULL)
		{
			m_mutex.lock();
			m_status = "";
			m_percentDone = 0.0f;
			m_iterations = 1;
			m_parent = parent;
			m_mutex.unlock();
		}
		
		Status::~Status()
		{
		}

		void Status::setStatus(std::string s)
		{
			m_mutex.lock();
			m_status = s;
			m_mutex.unlock();
		}
		
		void Status::setIterations(unsigned int i)
		{
			m_mutex.lock();
			m_iterations = i;
			m_mutex.unlock();
		}
		
		void Status::setCurrentIteration(unsigned int i)
		{
			m_mutex.lock();
			m_percentDone = (float)i/(float)(m_iterations);
			m_mutex.unlock();
		}
		
		void Status::setPercentDone(float d)
		{
			m_mutex.lock();
			m_percentDone = d;
			m_mutex.unlock();
		}

		void Status::pushStatus()
		{
			m_mutex.lock();
			m_subStatus.reset(new Status(this));
			m_mutex.unlock();
		}

		void Status::popStatus()
		{
			m_mutex.lock();
			if(m_parent) m_parent->m_subStatus.reset((Status*)NULL);
			m_mutex.unlock();
		}

		std::string Status::getStatus()
		{
			m_mutex.lock_shared();
			std::string s = m_status;
			m_mutex.unlock_shared();

			return s;
		}
		
		float Status::getPercentDone()
		{
			return m_percentDone;
		}

		std::shared_ptr<Status> Status::curStatus()
		{
			return curStatus(boost::this_thread::get_id());
		}

		std::shared_ptr<Status> Status::curStatus(boost::thread::id id)
		{
			static boost::mutex mutex;

			mutex.lock();
			if(threadStatuses.find(id) == threadStatuses.end()) threadStatuses[id].reset(new Status(NULL));

			std::shared_ptr<Status> s = threadStatuses[id];
			while(s->m_subStatus.get()) s = s->m_subStatus;
			mutex.unlock();

			return s;
		}
	}
}
