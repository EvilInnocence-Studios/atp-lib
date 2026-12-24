#ifndef ATC_NETWORK_SERVER
#define ATC_NETWORK_SERVER

//#include "handler.hpp"

namespace ATC
{
	namespace Network
	{
		class Handler;

		class Server
		{
			public:
				Server(unsigned int port, Handler* h);

				void run();
				void _run();
				void stop();

			private:

				unsigned int m_port;
				Handler* m_handler;

				bool m_running;
		};
	}
}

#endif
