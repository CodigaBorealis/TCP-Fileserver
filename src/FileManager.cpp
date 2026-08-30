#include "FileServer/Server/FileManager.hpp"
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <optional>
#include <vector>

namespace FileServer{

    std::vector<std::string> FileManager::listFiles(){

        std::vector<std::string> files{};

        for(const auto& entry : std::filesystem::directory_iterator(root)){

            files.push_back(entry.path().filename().string());
        }

        return files;
    }

    bool FileManager::upload(const std::string& name, const std::vector<std::byte>& data){

        if(!safeName(name)) return false;

        std::ofstream output(root / name, std::ios::binary);

        if(!output) return false;

        output.write(reinterpret_cast<const char*>(data.data()), data.size());

        return static_cast<bool>(output);
    }

    bool FileManager::remove(const std::string& filename){
        
        if(!safeName(filename)) return {};

        std::filesystem::path target = root / filename;

        if(!std::filesystem::exists(target)) return false;

        if(std::filesystem::is_regular_file(target)){

            return std::filesystem::remove(target);

        }

        if(std::filesystem::is_directory(target)){

            return std::filesystem::remove_all(target) > 0;
        }

        return false;
        
    }

    bool FileManager::safeName(const std::string& string) const{

        return string.find("..") == std::string::npos && string.find('/') == std::string::npos && string.find('\\') == std::string::npos;
    }

    std::optional<std::filesystem::path> FileManager::getFile(const std::string& filename){

        if(!safeName(filename)) return std::nullopt;

        auto path = root / filename;

        if(!std::filesystem::exists(root)) return std::nullopt;

        return path;
    }

    std::optional<std::filesystem::path> FileManager::preparePath(const std::string& filename) const{

        if(!safeName(filename)) return std::nullopt;

        return root / filename;
    }
}