# Gloved vs Bare Hand Detection using YOLO11

## Project Overview

This project implements a computer vision-based safety compliance system to detect whether workers are wearing gloves. The model detects two classes:

* **gloved_hand**
* **bare_hand**

The system takes a folder of input images, performs object detection using a trained YOLO11 model, saves annotated images, and generates a JSON log containing detection details for each image.

---

# Dataset

**Dataset Name:** Gloves and bare hands detection

**Source:** Roboflow Universe

** Dataset Link:** https://app.roboflow.com/utkarsh-srivastava-o1ucd/gloves-and-bare-hands-detection-csfqt/

The dataset contains annotated images of workers' hands with the following classes:

* gloved_hand
* bare_hand

The dataset was exported in YOLO format for training with the Ultralytics YOLO framework.

---

# Model Used

* **Model:** YOLO11n (Ultralytics)
* **Framework:** PyTorch
* **Training Library:** Ultralytics YOLO
* **Inference Library:** OpenCV + Ultralytics

The lightweight YOLO11n model was selected because it provides a good balance between inference speed and detection accuracy, making it suitable for real-time industrial applications.

---

# Training

The model was fine-tuned on the custom glove detection dataset using the Ultralytics training pipeline.

Typical training workflow:

1. Prepare dataset in YOLO format.
2. Configure `data.yaml`.
3. Train YOLO11n on the custom dataset.
4. Save the best-performing model (`best.pt`).
5. Export the trained model to:

   * ONNX
   * OpenVINO

---

# Project Structure

```text
Part_1_Glove_Detection/
│
├── detection_script.py
├── README.md
├── requirements.txt
│
├── models/
│   ├── best.pt
│   ├── best.onnx
│   └── best_openvino_model/
│
├── input/
│   ├── test_1.jpg
│   ├── test_2.jpg
│   ├── test_3.jpg
│   └── test_4.jpg
│
├── output/
│   ├── test_1.jpg
│   ├── test_2.jpg
│   ├── test_3.jpg
│   └── test_4.jpg
│
├── logs/
│   ├── test_1.json
│   ├── test_2.json
│   ├── test_3.json
│   └── test_4.json
│
├── notebooks/
│   └── model_training.ipynb
│
└── dataset/
```

---

# Installation

Create a virtual environment (recommended):

```bash
python -m venv venv
```

Activate the virtual environment:

### Windows

```bash
venv\Scripts\activate
```

### Linux / macOS

```bash
source venv/bin/activate
```

Install the required packages:

```bash
pip install -r requirements.txt
```

---

# Running the Detection Script

Execute the following command:

```bash
python detection_script.py --model models/best.pt --input input --output output --confidence 0.4
```

### Command Line Arguments

| Argument       | Description                         |
| -------------- | ----------------------------------- |
| `--model`      | Path to the trained YOLO model      |
| `--input`      | Folder containing input images      |
| `--output`     | Folder to save annotated images     |
| `--confidence` | Confidence threshold for detections |

---

# Output

For every input image, the script generates:

* An annotated image with bounding boxes.
* A JSON file containing:

  * detected class
  * confidence score
  * bounding box coordinates

Example JSON:

```json
{
    "filename": "test_1.jpg",
    "detections": [
        {
            "label": "gloved_hand",
            "confidence": 0.94,
            "bbox": [45, 63, 182, 310]
        }
    ]
}
```

---

# Model Export

The trained PyTorch model was exported to the following deployment formats:

* PyTorch (`best.pt`)
* ONNX (`best.onnx`)
* OpenVINO (`best_openvino_model`)

These formats allow deployment on different inference backends and hardware accelerators.

---

# What Worked Well

* Successful fine-tuning of the YOLO11n model on the custom glove detection dataset.
* Accurate detection of both gloved and bare hands on the provided test images.
* Automated generation of annotated images and structured JSON detection logs.
* Successful export of the trained model to ONNX and OpenVINO formats for deployment.

---

# Challenges

* Model performance depends on dataset diversity and annotation quality.
* Detection accuracy may decrease for heavily occluded hands or extreme viewing angles.
* Small objects and motion blur can affect detection confidence.
* Additional training data would improve generalization across different environments.

---

# Future Improvements

* Train on a larger and more diverse PPE dataset.
* Apply data augmentation techniques for improved robustness.
* Optimize inference using TensorRT or OpenVINO for real-time deployment.
* Deploy the model as a REST API or integrate it with live CCTV streams.
* Add tracking to monitor workers across video frames.

---

# Requirements

* Python 3.10+
* PyTorch
* Ultralytics YOLO
* OpenCV
* NumPy

---
