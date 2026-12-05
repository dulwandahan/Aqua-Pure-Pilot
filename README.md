# AquaPure Pilot

### Intelligent Water Surface Cleaning Robot

![Original 2024 prototype](media/prototype.webp)

![Project](https://img.shields.io/badge/Project-2024-123456) ![Platform](https://img.shields.io/badge/Platform-ESP32-007E9E) ![Status](https://img.shields.io/badge/Status-Historical%20Archive-64748B)

## Overview

AquaPure Pilot is a floating waste collection robot developed in November 2024 for IE1004 – Computational Thinking at the Sri Lanka Institute of Information Technology (SLIIT). The prototype combines a motorized conveyor, paddle-wheel propulsion, embedded control, wireless monitoring and laptop-based YOLO object detection.

This independently maintained archive preserves original engineering evidence and includes Stage 3 replacement firmware and vision software. Both original Arduino sketches have been lost; reconstructed code is not original or hardware-validated.

## Project demonstrations

- [Original presentation video (compressed MP4)](media/presentation.mp4)
- [Outdoor water-test clip](media/water-test.mp4)
- [Original exhibition poster](documentation/poster.webp)
- [Original technical report (DOCX)](documentation/original-report.docx)

## System architecture

![Reconstructed conceptual architecture](architecture/system.svg)

The architecture is a retrospective interpretation of the original poster, circuit and team member's account. Exact network protocols and control logic are not yet recovered.

## Engineering features

| Subsystem | Original design / reported functionality |
|---|---|
| Control | ESP32, manual and automatic navigation |
| Vision | ESP32-CAM with YOLO processing on a laptop |
| Interface | ESP32-hosted web interface |
| Propulsion | Two DC motors and paddle wheels |
| Collection | Inclined motorized conveyor and storage bin |
| Obstacle sensing | Ultrasonic sensor |
| Capacity sensing | Load cell and HX711; intended full-bin detection |
| Payload | Less than 1 kg, recalled prototype limit; not a certified rating |
| Flotation | Aluminum structure with rigid foam |
| Wildlife protection | Proposed vibration deterrent; effectiveness not validated |

## Hardware

![Original wiring diagram](hardware/circuit.webp)

See [hardware notes](hardware/README.md) and [mechanical design](mechanical/README.md). The historical wiring diagram is preserved as evidence, not a verified safe assembly guide.

## Repository status

| Area | Status |
|---|---|
| Original photographs, poster and report | Archived |
| Original demonstration footage | Archived |
| ESP32 and ESP32-CAM source | Reconstructed; validation pending |
| YOLO model and integration | Replacement bridge prepared; original weights not recovered |
| Web interface | Reconstructed dashboard with simulation mode |
| Hardware validation of replacement code | Not performed |

## Project history and attribution

Original development: November 2024, SLIIT undergraduate group project.

Original team:
- Dulwan Dahan
- Shamim Basha
- Sabeerul Rashaad
- Chamath Dilshan

Archive maintainer: Dulwan Dahan. Archive preparation: December 2026.

Team members created separate repositories during the original development. This archive does not claim sole authorship of the original project. Individual contribution details have not yet been recorded here.

[Related historical team repository](https://github.com/Shamim-Basha/Aqua-Pure-Pilot-IOT-Floating-Trash-Collector). Its detection implementation has not been reconciled with the original YOLO workflow; no third-party code has been copied into this archive.

## Stage 3: vision and control

See [vision setup](computer-vision/README.md) and [dashboard instructions](web-interface/README.md). Replacement software is not hardware validated.

## Limitations and next steps

The original report describes successful prototype testing, but quantitative performance data and exact firmware behavior have not been independently verified. Replacement firmware is labeled separately and requires compilation and bench testing before operation. See [main controller](firmware/main-controller/README.md), [camera](firmware/camera-module/README.md), and [revised wiring](hardware/pin-configuration.md).

## Rights

Original materials remain subject to their respective authors' rights. No open-source license is granted by this archive. Confirm permission to publish shared materials and footage before making the repository public.
