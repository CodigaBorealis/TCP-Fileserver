#include "FileServer/Client/Client.hpp"
#include <boost/asio/completion_condition.hpp>
#include <boost/asio/post.hpp>
#include <boost/asio/read.hpp>
#include <boost/asio/read_until.hpp>
#include <boost/asio/write.hpp>
#include <boost/system/detail/error_code.hpp>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <memory>
#include <sstream>
#include <string>
#include <iostream>
#include <vector>
#include <algorithm>

namespace FileServer{

    Client::~Client(){

        context.stop();

        if(ioThread.joinable()){

            ioThread.join();
        }
    }

    void Client::connect(){

        socket.async_connect(endpoint, [this](boost::system::error_code ec){

            if(ec){

                std::cerr << "Connection failed: " << ec.message() << "\n";

                return;
            }

            read();
        });

        ioThread = std::thread(&Client::run, this);
    }

    void Client::send(std::string message){
        
        auto data = std::make_shared<std::vector<std::byte>>(reinterpret_cast<const std::byte*>(message.data()), 
        reinterpret_cast<const std::byte*>(message.data() + message.size()));

        boost::asio::post(context, [this, data]{

            writeQueue.push_back(data);

            if(writeQueue.size() == 1) write();
            
        });
    }
    
    void Client::send(std::vector<std::byte> data){
        

        auto buffer = std::make_shared<std::vector<std::byte>>(std::move(data));

        boost::asio::post(context, [this, buffer]{

            writeQueue.push_back(buffer);

            if(writeQueue.size() == 1) write();
        });
    }

    void Client::listFiles(){

        send("LIST\n");
    }

    void Client::deleteFile(const std::string& filename){

        send("DELETE " + filename + '\n');

    }

    void Client::download(const std::string& filename){

        send("DOWNLOAD " + filename + '\n');
    }

    void Client::upload(const std::filesystem::path& localFile){

        if(!std::filesystem::is_regular_file(localFile)){

            send("Upload failed because its not a regular file");

            return;
        }

        boost::asio::post(context, [this, localFile]{

            input.open(localFile, std::ios::binary);

            if(!input){

                std::cerr << "Could not open file\n";

                return;
            }

            remaining = std::filesystem::file_size(localFile);

            auto header = std::make_shared<std::string>("UPLOAD " + localFile.filename().string() + " " + std::to_string(remaining) + "\n");

            boost::asio::async_write(socket, boost::asio::buffer(*header), [this, header](boost::system::error_code ec, size_t){

                if(ec){

                    std::cerr << "Upload header failed: " << ec.message();

                    input.close();

                    return;
                }

                sendFile();
            });
        });
    }

    void Client::sendFile(){

        if(remaining == 0){

            input.close();

            return;
        }

        const size_t ammount = std::min<size_t>(remaining, buffer.size());

        input.read(reinterpret_cast<char*>(buffer.data()), ammount);

        const size_t bytesRead = static_cast<size_t>(input.gcount());

        if(bytesRead == 0){

            std::cerr << "Could not read file\n";

            input.close();

            return;
        }

        boost::asio::async_write(socket, boost::asio::buffer(buffer.data(), bytesRead),[this, bytesRead](boost::system::error_code ec, size_t){

            if(ec){

                std::cerr << "File upload failed: " << ec.message() << '\n';

                input.close();

                return;
            }

            remaining -= bytesRead;
            sendFile();
        });
    }

    void Client::quit(){

        send("QUIT\n");
    }   


    void Client::read(){
        
        boost::asio::async_read_until(socket, readBuffer, '\n', [this](boost::system::error_code ec, size_t){

            if(ec){

                std::cerr << "Disconected\n" << ec.message();

                return;
            }

            std::istream input(&readBuffer);

            std::string response{};

            std::getline(input, response);

            std::istringstream stream(response);

            std::string operation{};

            stream >> operation;

            if(operation == "FILE"){

                std::string filename{};
                size_t size{};
                
                stream >> filename >> size;

                readFile(filename, size);

                return;

            }else if(operation == "FILES"){

                size_t count{};

                stream >> count;

                readFileList(count);

                return;

            }else{

                std::cout << response << '\n';
            }

            read();
        });
    }

    void Client::write(){
        
        boost::asio::async_write(socket, boost::asio::buffer(*writeQueue.front()), [this](boost::system::error_code ec, size_t size){

            if(ec){

                std::cerr << "Write failed: " << ec.message() << '\n';

                return;
            }

            writeQueue.pop_front();

            if(!writeQueue.empty()) write();
        });

    }

    void Client::run(){

        context.run();
    }

    void Client::readFile(const std::string& filename, size_t size){
        
        output.open(downloadDirectory / filename, std::ios::binary);

        if(!output){

            std::cerr << "Could not open file\n";

            return;
        }

        remaining = size;
        
        readFileChunk();
    }

    void Client::readFileList(size_t count){

        if(count == 0){

            read();

            return;
        }

        boost::asio::async_read_until(socket, readBuffer, '\n', [this, count](boost::system::error_code ec, size_t){

            if(ec){

                std::cerr << "Failed reading file list\n";

                return;
            }

            std::istream input(&readBuffer);

            std::string filename{};
            std::getline(input, filename);

            std::cout << filename << '\n';

            readFileList(count - 1);
        });
    }

    void Client::readFileChunk(){

        if(remaining == 0){

            output.close();

            std::cout << "Downloaded" << '\n';

            read();

            return;
        }

        const size_t amount = std::min(remaining, buffer.size());

        boost::asio::async_read(socket, boost::asio::buffer(buffer.data(), amount),
        [this, amount](boost::system::error_code ec, size_t bytesRead){

            if(ec){

                std::cerr << "File download failed: " << ec.message() << '\n';

                output.close();

                return;
            }

            output.write(reinterpret_cast<const char*>(buffer.data()), bytesRead);

            if(!output){

                std::cerr << "Could not write file\n";

                output.close();

                return;
            }

            remaining -= bytesRead;

            readFileChunk();
        });
    }
}