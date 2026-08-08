# Part 2 – Reasoning-Based Answers

## Q1: Choosing the Right Approach

**Answer:**

I would use **object detection** for this task because it can identify each product on the assembly line and determine whether a label is present or missing. Detection works well when multiple products may appear in the same image and their locations are important. A simple image classification model would only predict whether an entire image contains a missing label, without indicating which product is affected. If object detection does not perform well due to very small or subtle labels, my fallback would be **instance segmentation**, which provides pixel-level information and can better distinguish labeled and unlabeled regions.

---

## Q2: Debugging a Poorly Performing Model

**Answer:**

I would first compare the training images with the new factory images to identify differences in lighting, camera angle, background, or image quality. Next, I would visualize model predictions on the new images to determine whether the model is missing objects or making incorrect classifications. I would also review the dataset for annotation errors, class imbalance, and insufficient variation in the training data. Finally, I would evaluate metrics such as the confusion matrix, precision, recall, and sample predictions to identify the primary source of the performance issue before collecting additional representative training data if necessary.

---

## Q3: Accuracy vs Real Risk

**Answer:**

Accuracy is not the most appropriate metric in this scenario because missing defective products has a much higher cost than correctly identifying non-defective ones. A model can achieve high accuracy while still failing to detect an unacceptable number of defects if the dataset is imbalanced. I would focus on **recall**, **precision**, and the **F1-score**, with particular emphasis on recall for the defective class, since it measures how many actual defects are successfully detected. I would also analyze the confusion matrix to understand the number of false negatives and false positives produced by the model.

---

## Q4: Annotation Edge Cases

**Answer:**

Yes, I would keep blurry or partially visible objects in the dataset as long as they represent real conditions that the model will encounter during deployment. Including these challenging examples helps improve the model's robustness and generalization to real-world scenarios. However, the annotations must remain accurate and consistent, and extremely ambiguous images that cannot be labeled reliably should be excluded. The trade-off is between improving robustness through diverse training data and avoiding noisy labels that could negatively affect model performance.
