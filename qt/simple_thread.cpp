#include "simple_thread.hpp"

namespace ATC
{
	namespace Qt
	{
		SimpleThread::SimpleThread(void (*f)())
		{
			func = f;
		}

		SimpleThread::~SimpleThread()
		{

		}

		void SimpleThread::run()
		{
			(*func)();
		}

		void SimpleThread::create(std::string name, void (*f)())
		{
			SimpleThread::m_threads[name] = new SimpleThread(f);
			SimpleThread::m_threads[name]->start();
		}

		SimpleThread* SimpleThread::get(std::string name)
		{
			if(SimpleThread::m_threads.find(name) == m_threads.end()) return NULL;
			return SimpleThread::m_threads[name];
		}
	}
}