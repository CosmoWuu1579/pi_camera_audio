#include "laptop.h"

#include <sys/socket.h>
#include <arpa/inet.h>
#include <cstdio>
#include <cerrno>
#include <unistd.h>

namespace Network {
    static bool send_all(int fd, const uint8_t* p, size_t n) {
        size_t bytes_sent = 0;
        while (bytes_sent < n) {
            ssize_t curr_sent = send(fd, p + bytes_sent, n - bytes_sent, MSG_NOSIGNAL);
            if (curr_sent <= 0) {
                fprintf(stderr, "Bad send with errno %d. Returning\n", errno);
                return false;
            }   
            
            bytes_sent += curr_sent; 
        }
        
        return true; 
    }

    static bool recv_all(int fd, uint8_t* p, size_t n) {
        size_t bytes_recieved = 0;
        while (bytes_recieved < n) {
            ssize_t curr_recieved = recv(fd, p + bytes_recieved, n - bytes_recieved, 0);
            if (curr_recieved <= 0) {
                fprintf(stderr, "Bad recieve with errno %d, Returning\n", errno);
                return false; 
            }
            
            bytes_recieved += curr_recieved; 
        }

        return true; 
    }

    LaptopConnection::LaptopConnection(const std::string& ip, uint16_t port) :
        ip(ip), port(port) {    
            uint32_t ip_address; // will be in network order
            if (inet_pton(AF_INET, ip.c_str(), &ip_address) != 1) {
                fprintf(stderr, "Bad ip\n"); return;
            }
            fd = socket(AF_INET, SOCK_STREAM, 0); 
            if (fd < 0) {
                fprintf(stderr, "Failed to make socket\n"); return;
            }

            sockaddr_in server_address;
            server_address.sin_family = AF_INET;
            server_address.sin_port = htons(port);
            server_address.sin_addr.s_addr = ip_address;

            if (connect(fd, reinterpret_cast<const sockaddr*>(&server_address), sizeof(sockaddr_in)) != 0) {
                fprintf(stderr, "Failed to connect. Error: %d\n", errno); close(fd);
                fd = -1; return;
            } 
        }
    
    LaptopConnection::~LaptopConnection() { 
        if (fd >= 0) {
            close(fd); 
        }
    }
    
    bool LaptopConnection::send_bytes(const std::vector<uint8_t>& data) {
        if (fd < 0) { return false; }
        uint32_t size = data.size();
        std::lock_guard<std::mutex> lock(laptop_m);
        return send_all(fd, reinterpret_cast<uint8_t*>(&size), sizeof(uint32_t))
            && send_all(fd, data.data(), size); 
    }

    bool LaptopConnection::recieve_bytes(std::vector<uint8_t>& data) {
        if (fd < 0) { return false; }
        uint32_t size;
        std::lock_guard<std::mutex> lock(laptop_m);
        if (!recv_all(fd, reinterpret_cast<uint8_t*>(&size), 4)) {
            fprintf(stderr, "Receiving size failed\n");
            return false;
        }

        if (size > 50'000'000) { return false; } // just a quick sanity check
        data.resize(size);
        return recv_all(fd, data.data(), size);
    }
}