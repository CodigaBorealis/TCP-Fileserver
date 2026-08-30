#include "FileServer/Server/Server.hpp"

namespace FileServer{

    void Server::start(){

        portManager.start();
        listener.start();   
    }
}