#include "FileServer/Server/Listener.hpp"
#include "FileServer/Server/Session.hpp"
#include <boost/asio/read_until.hpp>

namespace FileServer{

    void Listener::start(){

        accept();
    }

    void Listener::stop(){

        portManager.stop();
    }

    void Listener::accept(){

        portManager.acceptor().async_accept([this](boost::system::error_code ec, boost::asio::ip::tcp::socket socket){

            if(!ec){
                
                auto session = std::make_shared<Session>(std::move(socket), filemanager);
                
                session->start();
            }

            accept();
        });
    }
}