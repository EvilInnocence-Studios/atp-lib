#ifndef ATC_NETWORK_CLIENT
#define ATC_NETWORK_CLIENT

#include <string>

namespace ATC
{
	namespace Network
	{
		class Client
		{
			public:
				Client(std::string host, unsigned int port);

				std::string sendRequest(std::string msg);

			private:
				std::string m_host;
				std::string m_port;
		};
	}
}

#endif
