#pragma once

#include "camera/face_detector.h"
#include "camera/picture.h"
#include "sensor/motion_sensor.h"
#include "network/laptop.h"
#include "lib/debug.h"

#include <cstdint>
#include <mutex>
#include <string>
#include <thread>
namespace Pipeline {
    // should be 1 thread for sensor -> if activated, spawns a thread for taking a picture
    // which then detects a face, and activates another thread 
    // that spawns a voice while asking the user to say smth back
    // afterward, spawns another thread that sends it to the laptop and awaits for laptop's response
    // 1 thread for the display by itself
    class RunState { // stores sensor, camera, model, and connection
    public:
        std::mutex audio_lock; // syn the audio
        std::mutex camera_lock; // for taking pictures 
        Sensor::MotionSensor sensor;
        Sensor::LED led; 
        Camera::OvCamera ov;
        Camera::FaceDetector detector; 
        Network::LaptopConnection lap; 
        std::thread network_t;
        uint16_t cnt = 0;
        RunState(uint32_t pin_sensor, uint32_t pin_led, const std::string& ip, uint16_t port) : 
                    sensor(pin_sensor),
                    led(pin_led), 
                    ov(), 
                    detector(), 
                    lap(ip, port) {}
        ~RunState() {}
        std::string get_dir() { return ov.get_dir(); }
    }; 

    void sensor_thread(RunState& state); // inf while loop
    void camera_thread(RunState& state); // activated by sensor -> block for taking pic and then unlock for detection 
    void audio_thread(RunState& state); // activated by sensor if desired -> should block the entire duration
    void network_thread(RunState& state, std::string path); // activated by recorder thread by default 
    void display_thread(); // for the displayer - inf while loop
    void run_pipeline(uint32_t pin_sensor, uint32_t pin_led, const std::string& ip, uint16_t port); 
}
    // future step -> use wtv the laptop says to decide what to do next 
    // attach a speech model to the python script of the laptop (do some preprocessing urself tho)
    