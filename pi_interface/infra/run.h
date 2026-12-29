#pragma once

namespace Pipeline {
    // should be 1 thread for sensor -> if activated, spawns a thread for taking a picture
    // which then detects a face, and activates another thread 
    // that spawns a voice while asking the user to say smth back
    // afterward, spawns another thread that sends it to the laptop and awaits for laptop's response
    // 1 thread for the display by itself
}
    // future step -> use wtv the laptop says to decide what to do next 
    // attach a speech model to the python script of the laptop (do some preprocessing urself tho)
    