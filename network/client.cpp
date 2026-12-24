#include "client.hpp"

#include "atc/string.hpp"
#include "atc/logging.hpp"

#include <boost/asio.hpp>

namespace ATC
{
	namespace Network
	{
		Client::Client(std::string host, unsigned int port)
		{
			m_host = host;
			m_port = ATC::String::toString<>(port);
		}

		std::string Client::sendRequest(std::string msg)
		{
			//Setup the socket
			LOG_DEBUG("Setting up the socket");
			boost::asio::io_service service;
			boost::asio::ip::tcp::resolver resolver(service);
			boost::asio::ip::tcp::resolver::query query(boost::asio::ip::tcp::v4(), m_host.c_str(), m_port.c_str());
			boost::asio::ip::tcp::resolver::iterator iter = resolver.resolve(query);
			
			//Connect to the server
			LOG_DEBUG("Connecting to the server");
			boost::asio::ip::tcp::socket socket(service);
			socket.connect(*iter);

			//Send the request
			LOG_DEBUG("Sending the request");
			boost::asio::write(socket, boost::asio::buffer(msg.c_str(), msg.size()));

			//Read the response
			LOG_DEBUG("Initializing the response");
			std::string response;
			char buf[4096];
			size_t count;
			boost::system::error_code error;
			LOG_DEBUG("Reading the response");
			do
			{
				count = boost::asio::read(socket, boost::asio::buffer(buf), boost::asio::transfer_all(), error);
				LOG_DEBUG(std::string(" - Read ") + ATC::String::toString<>(count) + std::string(" bytes"));
				
				LOG_DEBUG(" - Appending new bytes to response");
				response.insert(response.end(), buf, buf + count);
			}while(error.value() == 0);

			LOG_DEBUG("Done reading response");

			return response;
		}
	}
}