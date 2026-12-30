#pragma once

#include <opencv2/videoio.hpp>
#include <string>


namespace Camera {
    class OvCamera {
    public:
        OvCamera(); 
        std::string take_photo(); // returns the path of the image
        std::string get_dir() {
            return curr_dir; 
        }
    private:
        cv::VideoCapture cap; 
        std::string curr_dir; 
    };
}

