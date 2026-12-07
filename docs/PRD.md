# Product requirements
Users: COAL students and instructors. Problem: high-level ML libraries hide processor operations; small pattern classification provides a concrete demonstration. Goals: train from zero, inspect weights/errors, predict user input, compare separable gates with XOR, recognize 0–9 binary patterns, visualize learning. Non-goals: production OCR, handwriting accuracy claims, deep learning, external services. MVP: gate training, prediction, metrics, persistence, keyboard text UI. Release: 2D synthetic classification, digit lab, VGA interface, inspector. Optional: mouse and fixed-point MLP only after release. Success: reproducible build, actual runtime evidence, all mandatory acceptance tests, documented limitations. No promised real-world accuracy.

## Graphical upgrade

Normal launch opens a graphical ML dashboard. Gate training, prediction, persistence, 2D classification, digit training, evaluation and drawing must be usable entirely within VGA. D selects terminal diagnostics at launch.
