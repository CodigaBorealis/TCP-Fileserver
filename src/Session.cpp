#include "FileServer/Server/Session.hpp"
#include "FileServer/Server/FileManager.hpp"
#include <algorithm>
#include <boost/asio/read_until.hpp>
#include <boost/asio/registered_buffer.hpp>
#include <boost/system/detail/error_code.hpp>
#include <boost/asio/write.hpp>
#include <boost/asio/read.hpp>
#include <cstddef>
#include <filesystem>
#include <memory>
#include <sstream>
#include <string>
#include <iostream>
#include <vector>
namespace FileServer{
    
    void Session::start(){

        read();
    }

    void Session::read(){

        auto self = shared_from_this();

        boost::asio::async_read_until(socket, buffer, '\n', [self](boost::system::error_code ec, size_t){
            
            if (ec){

                self->disconnect();

                return;
            }
            
            std::istream input(&self->buffer);

            std::string command{};

            std::getline(input, command);

            std::istringstream stream(command);

            std::string operation{};

            stream >> operation;
            
            if(operation == "LIST"){

                auto files = self->fileManager.listFiles();

                std::string response = "FILES " + std::to_string(files.size()) + '\n';

                for(const auto& file : files){

                    response += file + '\n';
                }

                self->send(response);

            }else if(operation == "DELETE"){
                
                std::string response{};

                std::string filename{};

                stream >> filename;
                
                if(self->fileManager.remove(filename)){

                    response = "Deleted " + filename + "\n";

                }else{

                    response = "Could not delete" + filename + "\n";
                }

                self->send(response);

            }else if(operation == "DOWNLOAD"){

                std::string filename{};

                stream >> filename;

                self->download(filename);

            }else if(operation == "UPLOAD"){

                std::string filename{};
                size_t size{};

                stream >> filename >> size;

                self->readUpload(filename, size);

                return;
                
            }else if(operation == "QUIT"){

                self->disconnect();

                return;

            }else if(operation == "CLEAR"){

                self->send("\x1b[2J\x1b[H\nCOMMANDS:\nLIST: list files\nDOWNLOAD: download a file\nUPLOAD: upload a file\nDELETE: delete a file from the server\nCLEAR: clear the terminal\nQUIT quit\n");
            }

            self->read();
        });
    }

    void Session::send(std::vector<std::byte> data){

        auto buffer = std::make_shared<std::vector<std::byte>>(std::move(data));

        writeQueue.push_back(buffer);

        if(writeQueue.size() == 1) write();
    }

    void Session::send(std::string message){

        auto data = std::make_shared<std::vector<std::byte>>(reinterpret_cast<const std::byte*>(message.data()), 
        reinterpret_cast<const std::byte*>(message.data() + message.size()));

        writeQueue.push_back(std::move(data));

        if(writeQueue.size() == 1) write();
    }

    void Session::write(){
        
        auto self = shared_from_this();

        boost::asio::async_write(socket, boost::asio::buffer(*writeQueue.front()), [self](boost::system::error_code ec, size_t){

            if(ec){

                self->disconnect();

                return;
            }

            self->writeQueue.pop_front();

            if(!self->writeQueue.empty()){

                self->write();

            }else if(self->input.is_open()){

                self->sendFile();
            }
        });
    
    }

    void Session::disconnect(){

        boost::system::error_code ec{};

        auto a = socket.shutdown(boost::asio::ip::tcp::socket::shutdown_both, ec);

        auto b = socket.close(ec);
    }

    void Session::readUpload(const std::string& filename, size_t remaining){
        
        auto self = shared_from_this();

        if(!output.is_open()){

            this->filename = filename;

            auto path = fileManager.preparePath(filename);

            if(!path){

                std::cerr << "Upload rejected: unsafe filename '" << filename << "'\n";

                disconnect();

                return;
            }

            output.open(*path, std::ios::binary);

            if(!output){
                
                std::cerr << "Upload failed: could not open '" << path->string() << "' for writing\n";
                disconnect();

                return;
            }
        }

        if(remaining == 0){

            output.close();

            read();

            return;
        }

        const auto ammount = std::min<size_t>(remaining, fileBuffer.size());

        boost::asio::async_read(socket, boost::asio::buffer(fileBuffer.data(), ammount),
        [self, remaining, ammount](boost::system::error_code ec, size_t){

            if(ec){

                self->disconnect();
                return;
            }
            
            self->output.write(reinterpret_cast<const char*>(self->fileBuffer.data()), ammount);

            if(!self->output){

                self->disconnect();
                return;
            }

            self->readUpload(self->filename, remaining - ammount);
        });
    }

    void Session::sendFile(){
        
        auto self = shared_from_this();

        if(remaining == 0){

            input.close();
            
            read();

            return;
        }

        const auto amount = std::min<size_t>(remaining, fileBuffer.size());

        input.read(reinterpret_cast<char*>(fileBuffer.data()), amount);

        const auto bytesRead = static_cast<size_t>(input.gcount());

        if(bytesRead == 0){

            input.close();

            disconnect();

            return;
        }

            self->remaining -= bytesRead;
            self->send(std::vector<std::byte>(fileBuffer.begin(), fileBuffer.begin() + bytesRead));

    }

    void Session::download(const std::string& filename){

        auto path = fileManager.getFile(filename);

        if(!path){

            send("ERROR file not found\n");

            read();

            return;
        }

        input.open(*path, std::ios::binary);

        if(!input){

            send("ERROR could not open file\n");

            read();

            return;
        }

        remaining = std::filesystem::file_size(*path);

        auto header = "FILE " + filename + " " + std::to_string(remaining) + "\n";

        send(header);
    }

}
