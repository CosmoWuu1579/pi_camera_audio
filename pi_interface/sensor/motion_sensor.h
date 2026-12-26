#pragma once
#include <cstdint>
#include <chrono>
#include <gpiod.hpp>
// handler for sensor on what to do (updating xyz)

namespace Sensor {
    class MotionSensor {
    public:
        explicit MotionSensor(uint32_t pin);
        bool wait(std::chrono::milliseconds timeout);
        bool wait_edge(std::chrono::milliseconds timeout);
        bool is_active();

    private:
        uint32_t pin; 
        gpiod::line_request request; 
        gpiod::edge_event_buffer events;  
    };
}