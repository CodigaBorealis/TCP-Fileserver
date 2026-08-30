#pragma once
#include "PortManager.hpp"
namespace FileServer{

    class FileManager;

    class Listener{

        public:

        Listener() = delete;

        Listener(PortManager& portManager, FileManager& filemanager)
            :
            portManager(portManager),
            filemanager(filemanager)
            {}

        void start();
        void stop();

        private:

        void readUsername(boost::asio::ip::tcp::socket socket);
        void accept();

        PortManager& portManager;
        FileManager& filemanager;

    };

}