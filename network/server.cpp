#include "server.hpp"
#include "handler.hpp"

#include <string>

#include <boost/asio.hpp>
#include <boost/thread.hpp>
#include <boost/shared_ptr.hpp>

#include "atc/logging.hpp"
#include "atc/string.hpp"

namespace ATC
{
	namespace Network
	{
		Server::Server(unsigned int port, Handler* h)
		{
			m_port = port;
			m_handler = h;

			m_running = true;
		}

		void Server::run()
		{
			LOG_INFO("Starting server thread on port " + ATC::String::toString<>(m_port));
			boost::thread(&Server::_run, this);
		}

		void Server::_run()
		{
			boost::asio::io_service service;
			boost::asio::ip::tcp::endpoint endPoint(boost::asio::ip::tcp::v4(), m_port);
			boost::asio::ip::tcp::acceptor acceptor(service, endPoint);

			boost::shared_ptr<boost::asio::ip::tcp::iostream> stream;
			
			LOG_INFO("Server thread started.");
			while(m_running)
			{
				LOG_INFO("Waiting for connections...");
				stream.reset(new boost::asio::ip::tcp::iostream());
				acceptor.accept(*(stream->rdbuf()));

				LOG_INFO("Connection accepted.  Starting handler thread");
				boost::thread(&Handler::process, m_handler, stream);
				LOG_INFO("Handler thread started");
			}

			LOG_INFO("Server stopped");
		}

		void Server::stop()
		{
			LOG_INFO("Stopping server...");
			m_running = false;
		}
	}
}