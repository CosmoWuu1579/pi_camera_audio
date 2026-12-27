#include "pi_interface/status/display.h"
#include "pi_interface/camera/picture.h"
#include "pi_interface/camera/face_detector.h"

#include <thread>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <string>
#include <iostream>
#include <atomic>
#include <opencv2/imgcodecs.hpp>

static  std::atomic<bool> running = true;
static void handle_sigint(int) { running = false; }

// Mainly tests the functionality for taking pictures
void display() {
    using namespace Status;
    Displayer displayer{}; 
    while (running) {
        displayer.display_status();
        std::this_thread::sleep_for(std::chrono::seconds(1)); 
    }
    printf("Stopped running cleanly\n");
}

int main() {
    using namespace Camera;
    std::signal(SIGINT, handle_sigint); 
    OvCamera ov{};
    FaceDetector f_det{}; 
    std::thread t1(display);

    printf("Enter = take photo, q = quit\n");
    std::string line;
    while (running && std::getline(std::cin, line) && line != "q") {
        std::string new_path = ov.take_photo();
        if (!new_path.empty()) { 
            printf("New image: %s\n", new_path.c_str()); 
            cv::Mat new_image = cv::imread(new_path);
            if (new_image.empty()) { printf("Couldn't load the image\n"); continue; }
            auto start = std::chrono::steady_clock::now();
            int num_faces = f_det.count(new_image); 
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - start).count();
            printf("Number of faces: %d (took %lld ms)\n", num_faces, (long long) ms);
            bool success = cv::imwrite(
                new_path.substr(0, new_path.size() - 4) + "_results.jpg", new_image
            );
            if (success) {
                printf("Wrote results on a new jpg.\n");
            }
        }
    }

    running = false;  // tell the display thread to stop
    t1.join();
    return 0;
}
