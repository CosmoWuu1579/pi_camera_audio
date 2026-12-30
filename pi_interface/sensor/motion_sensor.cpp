#include "motion_sensor.h"

namespace Sensor {
    // Linux's device for the GPIO controller
    static constexpr const char* CHIP_PATH = "/dev/gpiochip0";

    MotionSensor::MotionSensor(uint32_t pin)
        : pin(pin),
        request(gpiod::chip(CHIP_PATH) // initialize the GPIO controller
                    .prepare_request() // prepare the request builder
                    .set_consumer("motion-sensor") // add a name
                    .add_line_settings( // configuration
                        pin, // "offset" of the controller
                        gpiod::line_settings()
                            .set_direction(gpiod::line::direction::INPUT)
                            .set_edge_detection(gpiod::line::edge::BOTH))
                    .do_request() // return the actual line request object
                ) {}
    
    bool MotionSensor::wait(std::chrono::milliseconds timeout) {
        if (request.wait_edge_events(timeout)) {
            request.read_edge_events(events); // clear the kernel queue
        }
        
        return request.get_value(pin) == gpiod::line::value::ACTIVE;
    }

    bool MotionSensor::wait_edge(std::chrono::milliseconds timeout) {
        if (!request.wait_edge_events(timeout)) { return false; }
        
        request.read_edge_events(events);
        for (const auto& event : events) {
            if (event.type() == gpiod::edge_event::event_type::RISING_EDGE) { return true; }
        }

        return false;
    }

    bool MotionSensor::is_active() {
        return request.get_value(pin) == gpiod::line::value::ACTIVE;
    }


    LED::LED(uint32_t pin) : pin(pin), 
                             request(gpiod::chip(CHIP_PATH)
                             .prepare_request()
                             .set_consumer("led")
                             .add_line_settings(
                                pin,
                                gpiod::line_settings()
                                    .set_direction(gpiod::line::direction::OUTPUT)
                                    .set_output_value(gpiod::line::value::INACTIVE))
                             .do_request()
                            ) {} 
    
    void LED::turn(bool high) {
        request.set_value(pin, high ? 
            gpiod::line::value::ACTIVE : gpiod::line::value::INACTIVE); 
    }
}

// Some Notes from my side:
// line_request - Basically just an object to like itnerface with the controller and stuff
// it's a wrapper around an FD!
// wait_edge_events() - Basically waits until the kernel queue for the request fd has smth
// and then returns, or times out
// read_edge_events() - Also blocks, but actually takes smth from the kernel queue and puts it
// into the events buffer. 
// The events buffer always gets overriden when you write to it. 

// Some sources:
// https://github.com/brgl/libgpiod/blob/master/bindings/cxx/examples/get_line_value.cpp 
// https://libgpiod.readthedocs.io/en/v2.3/cpp_line_request.html#classgpiod_1_1line__request 
// https://libgpiod.readthedocs.io/en/v2.3/cpp_chip.html 
// https://libgpiod.readthedocs.io/en/v2.3/cpp_edge_event_buffer.html 