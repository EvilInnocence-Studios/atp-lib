#ifndef STATUS_MONITOR_H
#define STATUS_MONITOR_H

#include <string>
#include <memory>
#include <vector>

#include "boost/shared_ptr.hpp"
#include "boost/thread.hpp"
#include "boost/thread/shared_mutex.hpp"

#define SET_STATUS(status) ATC::Concurrency::Status::curStatus()->setStatus(status)
#define SET_ITERATIONS(iters) ATC::Concurrency::Status::curStatus()->setIterations(iters)
#define SET_CURRENT_ITERATION(i) ATC::Concurrency::Status::curStatus()->setCurrentIteration(i)
#define SET_PERCENT_DONE(percent) ATC::Concurrency::Status::curStatus()->setPercentDone(percent)
#define PUSH_STATUS() ATC::Concurrency::Status::curStatus()->pushStatus()
#define POP_STATUS() ATC::Concurrency::Status::curStatus()->popStatus()
#define GET_STATUS(id) ATC::Concurrency::Status::curStatus(id)->getStatus()
#define GET_PERCENT_DONE(id) ATC::Concurrency::Status::curStatus(id)->getPercentDone()

namespace ATC
{
	namespace Concurrency
	{
		class Status
		{
			public:
				Status(Status* parent = NULL);
				~Status();

				void setStatus(std::string s);
				void setIterations(unsigned int i);
				void setCurrentIteration(unsigned int i);
				void setPercentDone(float d);
				void pushStatus();
				void popStatus();
				
				std::string getStatus();
				float getPercentDone();

				static std::shared_ptr<Status> curStatus();
				static std::shared_ptr<Status> curStatus(boost::thread::id id);
				
			private:
				std::string m_status;
				float m_percentDone;
				int m_iterations;
				Status* m_parent;
				std::shared_ptr<Status> m_subStatus;

				boost::shared_mutex m_mutex;
		};
	}
}

#endif
