#include <iostream>
#include <istream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "FileServer/Client/Client.hpp"

int main(){

    std::string downloadDirectory{};

    uint16_t port{};

    std::cout << "Input your download directory\n";

    std::getline(std::cin, downloadDirectory);

    std::cout << "Which port do you want to connect to\n";

    std::cout << "Server 1: 8080\nServer 2 :9090\n";

    std::cin >> port;   

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "\x1b[2J\x1b[H";

    std::cout << "COMMANDS:\nLIST: list files\nDOWNLOAD: download a file\nUPLOAD: upload a file\nDELETE: delete a file from the server\nCLEAR: clear the terminal\nQUIT quit\n";

    if(port != 8080 && port != 9090) throw std::runtime_error("Invalid server");

    FileServer::Client client{port, "127.0.0.1", std::filesystem::path{downloadDirectory}};

    client.connect();

    std::string line{};

    while(std::getline(std::cin, line)){

        std::istringstream stream(line);

        std::string command{};
        
        stream >> command;

        if(command == "LIST"){

            client.listFiles();

        }else if(command == "DELETE"){

            std::string filename{};

            stream >> filename;

            client.deleteFile(filename);

        }else if(command == "DOWNLOAD"){

            std::string filename{};

            stream >> filename;

            client.download(filename);

        }else if(command == "UPLOAD"){

            std::string path{};

            std::getline(stream, path);

            if(!path.empty() && path.front() == ' ') path.erase(0, 1);

            client.upload(std::filesystem::path{path});

        }else if(command == "QUIT"){

            client.quit();

            break;

        }else if(command == "CLEAR"){

            client.send("CLEAR\n");

        }else{

            std::cerr << "Unknown command\n";
        }
    }
}