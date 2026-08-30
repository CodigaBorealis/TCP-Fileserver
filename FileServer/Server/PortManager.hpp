#pragma once
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/tcp.hpp>

#include <cstdint>
namespace FileServer{

    class PortManager{

        public:

        PortManager() = delete;

        PortManager(const PortManager&) = delete;
        PortManager& operator=(const PortManager&) = delete;
        PortManager(PortManager&&) = delete;
        PortManager& operator=(PortManager&&) = delete;

        PortManager(boost::asio::io_context& io, uint16_t port)
            :
            io(io),
            acceptor_(io),
            port(port)
            {};

        void start();
        void stop();

        boost::asio::ip::tcp::acceptor& acceptor(){return acceptor_;}

        private:

        boost::asio::io_context& io;
        boost::asio::ip::tcp::acceptor acceptor_;
        uint16_t port;
    };
}