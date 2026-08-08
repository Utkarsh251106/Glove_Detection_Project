import os
import cv2
import json
import argparse
from ultralytics import YOLO


def parse_args():
    parser = argparse.ArgumentParser(description="Glove Detection Script")

    parser.add_argument(
        "--model",
        type=str,
        default="models/best.pt",
        help="Path to trained YOLO model"
    )

    parser.add_argument(
        "--input",
        type=str,
        required=True,
        help="Input folder containing images"
    )

    parser.add_argument(
        "--output",
        type=str,
        required=True,
        help="Output folder for annotated images"
    )

    parser.add_argument(
        "--confidence",
        type=float,
        default=0.4,
        help="Confidence threshold"
    )

    return parser.parse_args()


def main():

    args = parse_args()

    log_dir = "logs"

    os.makedirs(args.output, exist_ok=True)
    os.makedirs(log_dir, exist_ok=True)

    print("=" * 60)
    print("Loading Model...")
    print("=" * 60)

    model = YOLO(args.model)

    image_extensions = (".jpg", ".jpeg", ".png")

    image_files = [
        file
        for file in os.listdir(args.input)
        if file.lower().endswith(image_extensions)
    ]

    print(f"Found {len(image_files)} image(s)\n")

    for image_name in image_files:

        image_path = os.path.join(args.input, image_name)

        results = model.predict(
            source=image_path,
            conf=args.confidence,
            save=False,
            verbose=False
        )

        result = results[0]

        annotated_image = result.plot()

        output_path = os.path.join(args.output, image_name)

        cv2.imwrite(output_path, annotated_image)

        json_output = {
            "filename": image_name,
            "detections": []
        }

        for box in result.boxes:

            cls_id = int(box.cls[0])

            label = model.names[cls_id]

            confidence = round(float(box.conf[0]), 4)

            x1, y1, x2, y2 = box.xyxy[0].tolist()

            detection = {
                "label": label,
                "confidence": confidence,
                "bbox": [
                    int(x1),
                    int(y1),
                    int(x2),
                    int(y2)
                ]
            }

            json_output["detections"].append(detection)

        json_filename = os.path.splitext(image_name)[0] + ".json"

        json_path = os.path.join(log_dir, json_filename)

        with open(json_path, "w") as f:
            json.dump(json_output, f, indent=4)

        print(f"Processed: {image_name}")

    print("\nDone!")
    print(f"Annotated Images : {args.output}")
    print(f"JSON Logs        : {log_dir}")


if __name__ == "__main__":
    main()