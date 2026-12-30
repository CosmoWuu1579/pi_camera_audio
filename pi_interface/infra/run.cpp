#include "run.h"
#include "audio/speaker.h"
#include "audio/microphone.h"
#include "status/display.h"

#include <thread>
#include <csignal>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <atomic>
#include <functional>
#include <opencv2/imgcodecs.hpp>

namespace Pipeline {
    static constexpr int SLEEP_TIME = 5;
    static constexpr int SPEAK_TIME = 5;
    static const std::string PROMPT_PATH = "/home/cosmo/pi_hub/prompt.wav";
    static std::atomic<bool> running = true;
    static void handle_sigint(int) { running = false; }

    void sensor_thread(RunState& state) {
        while (running) {
            bool edge = state.sensor.wait_edge(std::chrono::seconds(SLEEP_TIME)); 
            if (edge) {
                // spawn camera_thread and wait until it finishes so that we dont take too many pics
                printf("*** SENSOR: Motion detected!\n");
                state.led.turn(true);
                std::thread cam(camera_thread, std::ref(state));
                cam.join(); 
                state.sensor.wait_edge(std::chrono::milliseconds(0)); // clear queue
            }
            std::this_thread::sleep_for(std::chrono::seconds(1));
            state.led.turn(false);
        }

        printf("*** Exiting sensor loop gracefully\n"); 
    } // inf while loop

    void camera_thread(RunState& state) {
        std::string new_path; 
        {
            std::lock_guard<std::mutex> lock(state.camera_lock);
            new_path = state.ov.take_photo();
            if (!new_path.empty()) { printf("*** IMAGE: New image: %s\n", new_path.c_str()); } 
            else { return; }
        }
        
        cv::Mat new_image = cv::imread(new_path);
        int num_pics = state.detector.count(new_image);
        printf("Num faces detected: %d\n", num_pics);
        if (num_pics) {
            bool success = cv::imwrite(
                new_path.substr(0, new_path.size() - 4) + "_results.jpg", new_image
            );
            if (success) { printf("*** MODEL: Wrote results on a new jpg.\n"); }
            std::thread audio(audio_thread, std::ref(state)); 
            audio.join(); 
        }
    } // activated by sensor -> block for taking pic and then unlock for detection 

    void audio_thread(RunState& state) {
        std::string new_path = state.get_dir() + std::to_string(state.cnt++) 
                            + "output.wav";
        {
            std::lock_guard<std::mutex> lock(state.audio_lock); 
            bool status = Audio::play_wav(PROMPT_PATH);
            if (!status) { fprintf(stderr, "Playing wav failed\n"); return; }
            status = Audio::record_wav(new_path, SPEAK_TIME);
            if (!status) { fprintf(stderr, "Recording failed\n"); return; }
        }

        if (state.network_t.joinable()) { state.network_t.join(); }
        state.network_t = std::thread(network_thread, std::ref(state), new_path);
    } // activated by sensor if desired -> should block the entire duration

    void network_thread(RunState& state, std::string path) {
        std::vector<uint8_t> data; 
        {
            std::lock_guard<std::mutex> lock(state.audio_lock);
            std::ifstream audio_file(path.c_str(), std::ios::binary); 
            uint64_t file_size = std::filesystem::file_size(path.c_str());
            data.resize(file_size); 
            audio_file.read(reinterpret_cast<char*>(data.data()), file_size); 
            if (!audio_file) {
                fprintf(stderr, "Reading gone wrong\n"); return; 
            }
        }

        // send data now
        if (!state.lap.send_bytes(data)) {
            fprintf(stderr, "Sending data gone wrong\n"); return; 
        } 
        
        std::vector<uint8_t> new_data;
        if (!state.lap.recieve_bytes(new_data)) {
            fprintf(stderr, "Recieving data gone wrong\n"); return;
        }
        
        std::string str(new_data.begin(), new_data.end());
        if (!str.empty() && str[str.size() - 1] == '1') {
            std::lock_guard<std::mutex> lock(state.audio_lock);
            Audio::play_wav(path); 
        } else if (!str.empty() && str[str.size() - 1] == '2') {
            std::lock_guard<std::mutex> lock(state.audio_lock);
            Audio::play_wav(path); 
            Audio::play_wav(path, true); 
        }

        printf("*** Message from python: %s\n", str.c_str());
    } // activated by recorder thread by default 

    void display_thread() {
        using namespace Status; 
        Displayer displayer{};
        while (running) {
            displayer.display_status();
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        printf("*** DISPLAY: Exited displayer gracefully\n");
    } // for the displayer - inf while loop

    void run_pipeline(uint32_t pin_sensor, uint32_t pin_led, const std::string& ip, uint16_t port) {
        std::signal(SIGINT, handle_sigint);
        // initial runstate
        RunState status(pin_sensor, pin_led, ip, port); 
        std::thread display_t(display_thread);
        std::thread sensor_t(sensor_thread, std::ref(status)); 

        display_t.join();
        sensor_t.join();
        if (status.network_t.joinable()) { status.network_t.join(); }
    }
}