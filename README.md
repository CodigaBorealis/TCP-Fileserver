# TCP-FileServer

Simple Client-Server CLI made with Boost.Asio, allows transfering and managing files via TCP.

## Features

- Support for Multiple simultaneous clients 
- File upload
- File Download
- File listing
- File deletion
- Asynchronous communication via TCP
- Transfer of binary files

## Stack

- C++
- Boost.Asio
- TCP/IP
- CMake

## Build

Requirements:
- C++23 or above
- Boost
- CMake

```bash
git clone git@github.com:CodigaBorealis/TCP-Fileserver.git
cd TCP-FileServer
mkdir build
cmake -B build
