#pragma once
#include <filesystem>
#include <optional>
#include <vector>

namespace FileServer{

    class FileManager{

        public:

        FileManager() = delete;

        FileManager(std::filesystem::path root)
            :
            root(std::move(root))
            {}

        std::vector<std::string> listFiles();

        bool upload(const std::string& name, const std::vector<std::byte>& data);

        bool remove(const std::string& filename);
        
        std::optional<std::filesystem::path> getFile(const std::string& filename);
        
        std::optional<std::filesystem::path> preparePath(const std::string& filename) const;

        private:

        bool safeName(const std::string& string) const;
        
        std::filesystem::path root = std::filesystem::current_path().root_directory();
    };
}