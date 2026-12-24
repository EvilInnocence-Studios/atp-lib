#ifndef QT_SIMPLE_THREAD_H
#define QT_SIMPLE_THREAD_H

#include <QThread>

#include <string>
#include <map>

namespace ATC
{
	namespace Qt
	{
		class SimpleThread : public QThread
		{
			public:
				SimpleThread(void (*f)());
				~SimpleThread();

				static void create(std::string name,void (*f)());
				static SimpleThread* get(std::string name);

				void run();

			private:
				static std::map<std::string, SimpleThread*> m_threads;

				void (*func)();
		};
	}
}

#endif
