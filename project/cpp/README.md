# C++ Inference Module (Part 2)

## Overview

This directory is intended to contain the C++ implementation of the glove detection inference pipeline using the exported ONNX model.

The planned implementation includes:

* Loading the ONNX model
* Performing inference using OpenCV DNN
* Processing input images from a directory
* Detecting **gloved_hand** and **bare_hand**
* Drawing bounding boxes on output images
* Generating JSON detection logs
* Building the application using CMake

---

## Current Status

At the time of submission, this module is **partially implemented**.

The following project structure and initial source files have been prepared:

```text
cpp/
│
├── CMakeLists.txt
├── detector.h
├── detector.cpp
├── main.cpp
├── utils.h
├── utils.cpp
│
├── config/
│   └── config.yaml
│
├── models/
│   ├── best.onnx
│   └── classes.txt
│
├── input/
├── output/
├── logs/
└── README.md
```

---

## Reason for Incomplete Implementation

The complete C++ inference pipeline could not be finalized before the submission deadline because the required Windows C++ development environment was not available on the development machine.

Specifically, the following components were not installed or configured:

* C++ compiler
* CMake
* OpenCV C++ SDK

Without these dependencies, it was not possible to compile, execute, and validate the implementation.

---

## Work Completed

The following preparation work has been completed:

* Exported trained YOLO11 model to ONNX format.
* Verified ONNX model input/output tensor shapes.
* Prepared project structure.
* Created initial CMake configuration.
* Implemented initial C++ project skeleton.
* Prepared class definitions and model assets.

---

## Planned Implementation

The completed version of this module would include:

1. Load the ONNX model using OpenCV DNN.
2. Read images from the input directory.
3. Perform inference.
4. Decode YOLO predictions.
5. Apply confidence thresholding and Non-Maximum Suppression (NMS).
6. Draw bounding boxes and class labels.
7. Save annotated images.
8. Export detection results as JSON files.
9. Build and run using CMake.

---

## Model

* Model Format: ONNX
* Input Size: **512 × 512**
* Output Shape: **1 × 6 × 5376**

Classes:

* gloved_hand
* bare_hand

---

## Note

The Python implementation (Part 1) contains the fully functional training and inference pipeline, including model training, inference, ONNX export, OpenVINO export, annotated image generation, and JSON logging. This C++ module was intended to provide an equivalent inference implementation but remains incomplete due to the unavailable C++ build environment prior to the submission deadline.
