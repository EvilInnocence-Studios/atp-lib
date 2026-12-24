#ifndef ATC_NETWORK_HANDLER
#define ATC_NETWORK_HANDLER

#define _WIN32_WINNT _WIN32_WINNT_VISTA

#include <boost/asio.hpp>
#include <boost/shared_ptr.hpp>

namespace ATC
{
	namespace Network
	{
		class Handler
		{
			public:
				Handler();
				void process(boost::shared_ptr<boost::asio::ip::tcp::iostream> stream);

			protected:
				virtual void _process(boost::shared_ptr<boost::asio::ip::tcp::iostream> stream) = 0;
		};
	}
}

#endif
