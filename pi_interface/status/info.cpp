#include "info.h"
#include <algorithm>
#include <fstream>
#include <cstdio>
namespace Status {
    char recent_img_path[MAX_SIZE];
    uint32_t path_size; 
    std::mutex image_m;
    void set_path(const std::string new_path) {
        std::lock_guard<std::mutex> lock(image_m); 
        path_size = std::min(new_path.size(), (size_t) MAX_SIZE);
        for (uint32_t i = 0; i < path_size; i++) { recent_img_path[i] = new_path[i]; }
    }
    
    std::string get_path() {
        std::lock_guard<std::mutex> lock(image_m); 
        std::string path(recent_img_path, path_size);
        return path; 
    }

    std::string get_cpu_temp() {
        static const std::string temp_path = "/sys/class/thermal/thermal_zone0/temp";
        std::ifstream file(temp_path); // input file stream
        // https://www.w3schools.com/cpp/ref_fstream_ifstream.asp 
        int milli; 
        if (!(file >> milli)) {
            fprintf(stderr, "Failed to get CPU temp\n"); return "";
        }

        char res[16];
        std::snprintf(res, sizeof(res), "%.1f", milli / 1000.0);
        return res; 
    }

    std::string get_up_time() { // returns up time
        static const std::string uptime_path = "/proc/uptime"; 
        std::ifstream file(uptime_path);
        double seconds = 0;
        if (!(file >> seconds)) {
            fprintf(stderr, "Failed to get uptime\n"); return "";
        }

        int minutes = seconds / 60;
        std::string res = std::to_string(minutes / 60) + "h " 
                            + std::to_string(minutes % 60) + "m ";
        return res;
    }

}