#include "pi_interface/status/display.h"
#include "pi_interface/camera/picture.h"

#include <thread>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <string>
#include <iostream>
#include <atomic>
static  std::atomic<bool> running = true;
static void handle_sigint(int) { running = false; }

// Mainly tests the functionality for taking pictures
void display() {
    using namespace Status;
    Displayer displayer{}; 
    while (running) {
        printf("Displaying status on board\n"); 
        displayer.display_status();
        std::this_thread::sleep_for(std::chrono::seconds(1)); 
    }
    printf("Stopped running cleanly\n");
}

int main() {
    using namespace Camera;
    std::signal(SIGINT, handle_sigint); 
    Camera::OvCamera ov{};
    std::thread t1(display);

    printf("Enter = take photo, q = quit\n");
    std::string line;
    while (running && std::getline(std::cin, line) && line != "q") {
        std::string new_path = ov.take_photo();
        if (!new_path.empty()) { printf("New image: %s\n", new_path.c_str()); }
    }

    running = false;  // tell the display thread to stop
    t1.join();
    return 0;
}