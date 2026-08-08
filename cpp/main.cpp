#include "detector.h"

#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

int main()
{
    try
    {
        Detector detector(
            "models/glove_detector.onnx",
            "models/classes.txt",
            0.4f);

        std::cout << "=====================================\n";
        std::cout << " Glove Detection System Started\n";
        std::cout << "=====================================\n";

        std::string inputFolder = "input";

        if (!fs::exists(inputFolder))
        {
            std::cout << "Input folder not found.\n";
            return 0;
        }

        int imageCount = 0;

        for (const auto& file : fs::directory_iterator(inputFolder))
        {
            if (!file.is_regular_file())
                continue;

            cv::Mat image = cv::imread(file.path().string());

            if (image.empty())
                continue;

            std::cout << "Processing: "
                      << file.path().filename().string()
                      << std::endl;

            auto detections = detector.detect(image);

            std::cout << "Detections: "
                      << detections.size()
                      << std::endl;

            imageCount++;
        }

        std::cout << "\nFinished.\n";
        std::cout << "Images Processed : "
                  << imageCount
                  << std::endl;
    }
    catch (const std::exception& ex)
    {
        std::cerr << ex.what() << std::endl;
    }

    return 0;
}