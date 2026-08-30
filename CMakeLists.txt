cmake_minimum_required(VERSION 4.2.3)

project(FileServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

    #add_compile_options(-fsanitize=address)

    #add_link_options(-fsanitize=address)

find_package(Boost REQUIRED)


add_executable(Server
    
    src/FileManager.cpp
    src/Listener.cpp
    src/PortManager.cpp
    src/Server.cpp
    src/Session.cpp
    src/ServerApp.cpp
    
)

add_executable(Client

    src/ClientApp.cpp
    src/Client.cpp
)
target_link_libraries(Client
    PRIVATE
        Boost::boost
)

target_link_libraries(Server
    PRIVATE
        Boost::boost
)
target_include_directories(Client
    PRIVATE
        ${CMAKE_SOURCE_DIR}
)

target_include_directories(Server
    PRIVATE
        ${CMAKE_SOURCE_DIR}
)