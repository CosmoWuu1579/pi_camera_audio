#include "pi_interface/sensor/motion_sensor.h"

#include <chrono>
#include <thread>
#include <cstdio>
int main() {
    using namespace Sensor;
    MotionSensor ms{17};

    // *** Don't wave at the motion sensor for this
    {
        if(ms.is_active()) {
            printf("Test 0 failed. ms should be inactive\n");
        }
        std::this_thread::sleep_for(std::chrono::seconds(2)); 
        
        if (ms.wait(std::chrono::seconds(2))) {
            printf("Test 1 failed. ms should be inactive\n");
        }

        if (ms.wait_edge(std::chrono::seconds(2))) {
            printf("Test 1 failed. ms should be inactive\n");
        }
    }

    printf("Next batch of tests\n");
    // Follow the ordering
    {
    printf("WAVE NOW\n");
    if (!ms.wait_edge(std::chrono::seconds(10))) { printf("FAILED: no motion seen\n"); }
    if (!ms.is_active()) { printf("FAILED: pin should be high\n"); }

    printf("STOP MOVING\n");
    if (ms.wait_edge(std::chrono::seconds(10))) { printf("FAILED: falling edge counted as motion\n"); }
    if (ms.is_active()) { printf("FAILED: pin should be low again\n"); }
    }
    printf("Done\n");

    return 0; 
}