#include "detector.h"

#include <fstream>
#include <iostream>

Detector::Detector(const std::string& modelPath,
                   const std::string& classesPath,
                   float confThreshold,
                   float nmsThreshold)
{
    this->confThreshold = confThreshold;
    this->nmsThreshold = nmsThreshold;

    // Load class names
    loadClasses(classesPath);

    // Load ONNX model
    net = cv::dnn::readNet(modelPath);

    if (net.empty())
    {
        throw std::runtime_error("Failed to load ONNX model.");
    }

    std::cout << "Model loaded successfully.\n";
}

void Detector::loadClasses(const std::string& classesPath)
{
    std::ifstream file(classesPath);

    if (!file.is_open())
    {
        throw std::runtime_error("Unable to open classes.txt");
    }

    std::string line;

    while (getline(file, line))
    {
        if (!line.empty())
            classNames.push_back(line);
    }

    file.close();
}

std::vector<Detection> Detector::detect(const cv::Mat& image)
{
    std::vector<Detection> detections;

    //-------------------------------------------------
    // NOTE
    //
    // This is a placeholder implementation that verifies
    // model loading and the overall application pipeline.
    //
    // The next version will include complete YOLO11 ONNX
    // preprocessing, inference decoding, confidence
    // filtering, and Non-Maximum Suppression (NMS).
    //-------------------------------------------------

    return detections;
}