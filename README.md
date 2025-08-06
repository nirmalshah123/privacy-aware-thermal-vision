# privacy-aware-thermal-vision

This project was developed during my Embedded Systems internship at the Ambient Intelligence (AMI) Lab, Université de Sherbrooke, Canada, under the guidance of Prof. Bessam Abdulrazak and Prof. Hassan.


## Overview
The goal of this project is to build a privacy-preserving human detection system using thermal cameras for deployment in old-age homes and healthcare environments. The system assists healthcare workers by identifying human presence while protecting the identity and privacy of the individuals being monitored.

Unlike conventional camera-based surveillance, this system leverages low-resolution infrared thermal imaging to detect humans from a top-down ceiling-mounted view, ensuring that no personally identifiable information is captured.

## Objectives
- Design an embedded system using ESP32 and Raspberry Pi that captures, preprocesses, and detects humans using thermal image data.
- Implement privacy-aware object detection using classical vision techniques like thresholding and Gaussian correlation.
- Stitch frames from multiple thermal cameras with overlapping fields of view, handling orientation and blind spots.
- Maintain real-time constraints despite hardware limitations (e.g., no GPU, limited RAM).
- Store and transmit data efficiently with secure communication (HMAC-authenticated and encrypted transfers).

## Applications
- Elderly care and fall detection
- Privacy-focused people counting
- Energy efficiency and smart home automation
- Non-invasive occupancy monitoring

## Files
- [Report](MITACS_Report_final.pdf) - Has the final report on what methods were used.
- [Video](images/frames_6_6_edy_detect_compare.avi) - This shows the difference in object detection based on different techniques.







