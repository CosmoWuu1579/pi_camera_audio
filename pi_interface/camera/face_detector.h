#pragma once

#include <opencv2/objdetect.hpp>

namespace Camera {
    class FaceDetector {
    public:
        FaceDetector();
        int count(cv::Mat& image);
    private:
        cv::Ptr<cv::FaceDetectorYN> detector; // we use ptr cuz FaceDetectorYN is abstract
    };
}
