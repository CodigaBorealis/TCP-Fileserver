#include "FileServer/Server/Server.hpp"
#include <boost/asio/io_context.hpp>
#include <iostream>

int main(){

    uint16_t port{};

    std::cout << "Port to start the server on: \n";

    std::cin >> port;

    std::filesystem::path root{};

    std::cout << "Root directory:\n";

    std::cin >> root;

    boost::asio::io_context context{};

    FileServer::Server server{context, port, root};
    
    server.start();

    context.run();
    
    return 0;
}