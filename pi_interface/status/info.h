#pragma once
#include <cstdint>
#include <mutex>
#include <string>
// Interface for actually getting the:
// Temperature of the Pi
// time 
// image if any
namespace Status {
    constexpr uint16_t MAX_SIZE = 128;
    extern char recent_img_path[MAX_SIZE];
    extern uint32_t path_size; 
    extern std::mutex image_m; 
    void set_path(const std::string new_path); 
    std::string get_path(); 
    std::string get_cpu_temp(); 
    std::string get_up_time(); 
}