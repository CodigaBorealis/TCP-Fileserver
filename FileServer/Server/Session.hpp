#pragma once
#include "boost/asio/ip/tcp.hpp"
#include <boost/asio/streambuf.hpp>
#include <cstddef>
#include <memory>
#include <deque>
#include <vector>
#include <fstream>
namespace FileServer{

    class FileManager;

    class Session : public std::enable_shared_from_this<Session>{

        public:

        Session(boost::asio::ip::tcp::socket socket, FileManager& filemanager)
            :
            socket(std::move(socket)),
            fileManager(filemanager)
            {}

        void start();

        void send(std::vector<std::byte> data);
        void send(std::string message);

        private:

        boost::asio::ip::tcp::socket socket;
        boost::asio::streambuf buffer;
        
        std::array<std::byte, 64 * 1024> fileBuffer;
        std::deque<std::shared_ptr<std::vector<std::byte>>> writeQueue;
        std::ofstream output;
        std::ifstream input;
        size_t remaining = 0;
        std::string filename;
        FileManager& fileManager;

        void read();
        void write();
        void disconnect();
        void readUpload(const std::string& filename, size_t size);
        void sendFile();
        void download(const std::string& filename);
    };

}