#include "pi_interface/audio/microphone.h"
#include "pi_interface/network/laptop.h"

#include <fstream>
#include <filesystem>
#include <iostream>
int main() {
    using namespace Network;
    std::ifstream env_file(".env");
    std::string ip; 
    std::getline(env_file, ip);
    LaptopConnection lap(ip, 8000);
    printf("Start talking\n");
    bool res = Audio::record_wav("testing.wav", 5);
    if (!res) {
        fprintf(stderr, "Failed to record\n"); return 1; 
    }

    std::ifstream audio_file("testing.wav", std::ios::binary);
    uint64_t file_size = std::filesystem::file_size("testing.wav");
    std::vector<uint8_t> data(file_size);
    audio_file.read(reinterpret_cast<char*>(data.data()), file_size);
    if (!audio_file) {
        fprintf(stderr, "Reading gone wrong\n"); return 1;
    }

    if (!lap.send_bytes(data)) {
        fprintf(stderr, "Bad sending of data\n"); return 1;    
    }

    std::vector<uint8_t> new_data;
    if (!lap.recieve_bytes(new_data)) {
        fprintf(stderr, "Bad recieve\n"); return 1;
    }

    std::string str(new_data.begin(), new_data.end());
    printf("Message from python: %s\n", str.c_str());
    return 0; 
}