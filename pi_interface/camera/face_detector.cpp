#include "face_detector.h"

#include <opencv2/imgproc.hpp>

namespace Camera {
    static constexpr const char* MODEL_PATH = "/home/cosmo/pi_hub/face_detection_yunet_2023mar.onnx";
    static constexpr float SCALE = 0.5f; 
    FaceDetector::FaceDetector() : 
        detector(cv::FaceDetectorYN::create(
            MODEL_PATH, 
            "",
            cv::Size(1296, 972),
            0.8f,
            0.3f
        )) {}
    int FaceDetector::count(cv::Mat& image) {
        if (image.empty()) {
            return 0;
        }
        cv::Mat shrunk; 
        cv::resize(image, shrunk, cv::Size(), SCALE, SCALE, cv::INTER_AREA);

        detector->setInputSize(shrunk.size());
        cv::Mat faces; 
        detector->detect(shrunk, faces); 
        for (int i = 0; i < faces.rows; i++) {
                cv::Rect box(faces.at<float>(i, 0) / SCALE, faces.at<float>(i, 1) / SCALE,
                            faces.at<float>(i, 2) / SCALE, faces.at<float>(i, 3) / SCALE);
                cv::rectangle(image, box, cv::Scalar(0, 255, 0), 3);
        }

        return faces.rows; 
    }
}