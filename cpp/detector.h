#ifndef DETECTOR_H
#define DETECTOR_H

#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <string>
#include <vector>

struct Detection
{
    int class_id;
    std::string class_name;
    float confidence;
    cv::Rect box;
};

class Detector
{
public:
    Detector(const std::string& modelPath,
             const std::string& classesPath,
             float confThreshold = 0.4f,
             float nmsThreshold = 0.45f);

    std::vector<Detection> detect(const cv::Mat& image);

private:
    cv::dnn::Net net;

    std::vector<std::string> classNames;

    float confThreshold;
    float nmsThreshold;

    void loadClasses(const std::string& classesPath);
};

#endif