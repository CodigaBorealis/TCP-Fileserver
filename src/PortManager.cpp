#include "FileServer/Server/PortManager.hpp"
#include <boost/system/detail/error_code.hpp>
#include <boost/system/system_error.hpp>

namespace FileServer{


    void PortManager::start(){

        boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::tcp::v4(), port);

        acceptor_.open(endpoint.protocol());
        acceptor_.set_option(boost::asio::ip::tcp::acceptor::reuse_address(true));
        acceptor_.bind(endpoint);
        acceptor_.listen();
    }

    void PortManager::stop(){
        
        acceptor_.close();
    }
}