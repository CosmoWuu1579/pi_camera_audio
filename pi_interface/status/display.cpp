#include "display.h"

namespace Status {
    void Displayer::display_status() {
        std::string path = get_path();
        std::string temp = get_cpu_temp();
        std::string uptime = get_up_time();
        oled.clear();
        oled.draw_text(0, 0, "Status of Pi:");
        if (path.empty()) {
            oled.draw_text(0, 16, "No images yet");
        } else {
            std::string name = path.substr(path.find_last_of('/') + 1);
            if (name.size() > 16) { name = name.substr(name.size() - 16); }
            oled.draw_text(0, 16, "Last image:");
            oled.draw_text(0, 24, name);
        }

        oled.draw_text(0, 40, "CPU: " + temp);
        oled.draw_text(0, 56, "Up: " + uptime); 
        oled.show(); 
    }
}