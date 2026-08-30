#pragma once
#include <boost/asio/io_context.hpp>
#include <boost/asio/ip/address.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/streambuf.hpp>
#include <boost/system/detail/error_code.hpp>
#include <cstddef>
#include <deque>
#include <memory>
#include <thread>
#include <vector>
#include <filesystem>
#include <fstream>

namespace FileServer{

    class Client{

    public:

        ~Client();

        Client() = delete;
        
        Client(uint16_t port, std::string address, std::filesystem::path downloadDirectory)
            :
            port(port),
            socket(context),
            endpoint(boost::asio::ip::make_address(std::move(address)), port),
            downloadDirectory(std::move(downloadDirectory))
            {}

        Client(const Client&) = delete;
        Client& operator=(const Client&) = delete;
        Client(Client&&) = delete;
        Client& operator=(Client&&) = delete;

        void connect();

        void send(std::string message);
        void send(std::vector<std::byte> data);

        void listFiles();
        void deleteFile(const std::string& filename);
        void download(const std::string& filename);
        void upload(const std::filesystem::path& localFile);
        void quit();
        
    private:
    
    void run();
    void readFile(const std::string& filename, size_t size);
    void readFileList(size_t count);
    void readFileChunk();
    
    void read();
    void write();

    void sendFile();

    uint16_t port;

    boost::asio::io_context context;
    boost::asio::ip::tcp::socket socket;
    boost::asio::ip::tcp::endpoint endpoint;
    boost::asio::streambuf readBuffer;

    std::array<std::byte, 64 * 1024> buffer;
    std::deque<std::shared_ptr<std::vector<std::byte>>> writeQueue;

    std::ofstream output;
    std::ifstream input;
    size_t remaining;

    std::thread ioThread;
    std::filesystem::path downloadDirectory{};

    };
}