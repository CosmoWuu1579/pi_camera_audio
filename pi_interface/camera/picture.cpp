#include "picture.h"
#include "lib/debug.h"
#include "status/info.h"

#include <opencv2/imgcodecs.hpp>
#include <ctime>
#include <filesystem>

namespace Camera {
    static const std::string PHOTO_DIR = "/home/cosmo/pi_hub/logs"; 
    constexpr int SETTLING = 20; // idk ai said i should do this
    OvCamera::OvCamera() : cap(
        "libcamerasrc brightness=0.2 camera-name=/base/axi/pcie@1000120000/rp1/i2c@88000/ov5647@36 ! "
        "video/x-raw,width=1296,height=972,format=NV12 ! "
        "videoconvert ! video/x-raw,format=BGR ! "
        "appsink drop=true max-buffers=1", // TODO use leaky-type=downstream if 1.28
        //
        cv::CAP_GSTREAMER
    ) {
        if (!cap.isOpened()) { PANIC("Camera failed to open"); }
        
        cv::Mat frame; 
        for (int i = 0; i < SETTLING; i++) { 
            if (!cap.read(frame)) { PANIC("Camera opened but frames not read"); } 
        }

        std::time_t now = std::time(nullptr);
        std::tm local{};
        // localtime() is not thread safe, so we use localtime_r
        // time_t is just the counter while tm has the actual information like calendar bs
        localtime_r(&now, &local);
        
        char date[16];
        char time[16];
        // buffer writing into a char array
        std::strftime(date, sizeof(date), "%Y_%m_%d", &local);
        std::strftime(time, sizeof(time), "%H_%M_%S", &local);  
        curr_dir = PHOTO_DIR + "/" + date + "_" + time + "/";
        std::error_code ec; 
        std::filesystem::create_directories(curr_dir, ec);   // does nothing if it already exists
        if (ec) {
            fprintf(stderr, "Creating directory failed: %s\n", ec.message().c_str()); 
        }

    }

    std::string OvCamera::take_photo() {
        cv::Mat frame; 
        if (!cap.read(frame)) {
            fprintf(stderr, "Reading a frame from camera failed\n");
            return "";
        }

        std::time_t now = std::time(nullptr);
        std::tm local{};
        // localtime() is not thread safe, so we use localtime_r
        // time_t is just the counter while tm has the actual information like calendar bs
        localtime_r(&now, &local);

        char time[16];
        std::strftime(time, sizeof(time), "%H_%M_%S", &local);  

        std::string new_path = curr_dir + time + ".jpg";
        bool success = cv::imwrite(new_path, frame);
        if (!success) {
            fprintf(stderr, "Writing file failed\n");
            return "";
        } 
        
        Status::set_path(new_path); 
        return new_path; 
    }
}

// Some Notes:
// videoconvert basically converts between two formats. It can do it on its own
// (some sort of default i guess for the sink) or you can specify
// https://gstreamer.freedesktop.org/documentation/videoconvertscale/videoconvert.html?gi-language=c
// appsink means it goes into the application (which in our case into the cap obj)
// and we specify the max-buffers and leaky-type:
// https://gstreamer.freedesktop.org/documentation/app/appsink.html?gi-language=c 
// video/x-raw just means it's not compressed. 

// Basically each element is "what do you do to the image" while the
// formats is basically rules that are like "you must be this format"
// and videoconvert can do it for you. 
// Anyways yeah that's basically how things go