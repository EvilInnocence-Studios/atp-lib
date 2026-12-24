#include "handler.hpp"

namespace ATC
{
	namespace Network
	{
		Handler::Handler()
		{
		}

		void Handler::process(boost::shared_ptr<boost::asio::ip::tcp::iostream> stream)
		{
			_process(stream);
		}
	}
}