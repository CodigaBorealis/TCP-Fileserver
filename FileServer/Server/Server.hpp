#pragma once
#include "Listener.hpp"
#include "PortManager.hpp"
#include "FileManager.hpp"
namespace FileServer{

    class Server{

        public:

        Server() = delete;

        Server(boost::asio::io_context& io, uint16_t port, std::filesystem::path root)
            :
            portManager(io, port),
            listener(portManager, fileManager),
            fileManager(std::move(root))
            {}

        Server(const Server&) = delete;
        Server& operator=(const Server&) = delete;
        Server(Server&&) = delete;
        Server& operator=(Server&&) = delete;
        
        void start();


        private:
        
        FileManager fileManager;
        PortManager portManager;
        Listener listener;
        
    };  

}