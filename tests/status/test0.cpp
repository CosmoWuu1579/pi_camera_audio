#include "pi_interface/status/display.h"

#include <thread>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <string>

static volatile std::sig_atomic_t running = 1;
static void handle_sigint(int) { running = 0; }
int main() {
    using namespace Status;
    // Testing info.h
    {
        std::string path = get_path();
        printf("Current path of image: %s\n", path.c_str());
        set_path("poop.png");
        path = get_path();
        printf("New path of image: %s\n", path.c_str());

        std::string temp = get_cpu_temp();
        printf("Current temp of cpu: %s\n", temp.c_str());

        std::string uptime = get_up_time();
        printf("Current uptime of pi: %s\n", uptime.c_str()); 
    }

    // Testing oled.h
    {
        Oled oled{};
        oled.draw_text(0, 0, "I'm a sigma");
        std::this_thread::sleep_for(std::chrono::seconds(2));
        printf("Showing the actual art now\n");
        oled.show();
        std::this_thread::sleep_for(std::chrono::seconds(2)); 
    }

    printf("The current screen should be black\n");
    std::this_thread::sleep_for(std::chrono::seconds(2));
    // Testing displayer.h
    {
        std::signal(SIGINT, handle_sigint); 
        Displayer displayer{}; 
        while (running) {
            printf("Displaying status on board\n"); 
            displayer.display_status();
            std::this_thread::sleep_for(std::chrono::seconds(1)); 
        }
        printf("Stopped running cleanly\n");
    }
    return 0; 
}