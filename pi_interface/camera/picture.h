#pragma once

#include <opencv2/videoio.hpp>
#include <string>

// TODO: sudo apt install gstreamer1.0-libcamera gstreamer1.0-plugins-base 

namespace Camera {
    class OvCamera {
    public:
        OvCamera(); 
        std::string take_photo(); // returns the path of the image
    private:
        cv::VideoCapture cap; 
        std::string curr_dir; 
    };
}

