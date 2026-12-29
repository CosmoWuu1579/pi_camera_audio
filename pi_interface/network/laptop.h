#pragma once

#include <string>
#include <vector>
#include <mutex>
#include <cstdint>

// interface for talking to the laptop. we use tcp socket
namespace Network {
    class LaptopConnection {
    public:
        LaptopConnection(const std::string& ip, uint16_t port);
        ~LaptopConnection();
        LaptopConnection(const LaptopConnection&) = delete;
        LaptopConnection& operator=(const LaptopConnection&) = delete; 

        // Format of data:
        // size (4 bytes)-> followed by data of size many bytes 
        bool send_bytes(const std::vector<uint8_t>& data);
        bool recieve_bytes(std::vector<uint8_t>& data); 
    private:
        const std::string ip;
        const uint16_t port;
        std::mutex laptop_m;   
        int fd = -1;
    };
}