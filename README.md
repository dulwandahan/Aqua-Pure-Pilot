<div align="center">

<img src="architecture/banner.svg" alt="AquaPure Pilot — Marine robotics engineering archive" width="100%">

**ESP32 · ESP32-CAM · YOLO · IoT · Electromechanical systems**

![Original project](https://img.shields.io/badge/Original%20prototype-Nov%202024-087e9e) ![Reconstruction](https://img.shields.io/badge/Software-Dec%202026-334155) ![Validation](https://img.shields.io/badge/Hardware%20validation-Pending-9a6700)

[Demonstrations](#demonstrations) · [Architecture](#system-architecture) · [Hardware](#hardware-and-mechanics) · [Getting started](#getting-started) · [Team](#project-history-and-team)

<img src="media/prototype.webp" alt="Original fabricated AquaPure Pilot prototype" width="850">

*Original 2024 prototype — SLIIT, IE1004 Computational Thinking.*

</div>

## Engineering overview

AquaPure Pilot is a floating waste collection robot developed by a four-member undergraduate team in November 2024. It combines paddle-wheel propulsion, a motorized inclined conveyor, ultrasonic obstacle sensing, load-based bin monitoring and laptop-based YOLO vision. Manual and automatic operation were part of the original design, with a web interface hosted on the ESP32.

This independently maintained engineering archive preserves the original prototype evidence and provides replacement software developed in December 2026. Both original Arduino sketches and the original YOLO weights are unavailable. The replacement software is not a recovered copy and has not been validated on the physical robot.

## Demonstrations

| Original project evidence | Description |
|---|---|
| [Presentation video](media/presentation.mp4) | Original project presentation, compressed for repository hosting |
| [Outdoor water test](media/water-test.mp4) | Short historical prototype footage |
| [Exhibition poster](documentation/poster.webp) | Original project overview and diagrams |
| [Technical report](documentation/original-report.docx) | Original 23-page academic report |

## System architecture

![Reconstructed system architecture](architecture/system.svg)

The camera supplies an MJPEG stream; the laptop runs YOLO and sends target position to the main ESP32. The controller hosts the browser dashboard and independently evaluates sensor and command freshness before enabling motors. This describes the replacement architecture, not a recovered historical network protocol.

## Hardware and mechanics

| Subsystem | Implementation |
|---|---|
| Main controller | ESP32 Dev Module |
| Vision | AI Thinker ESP32-CAM; laptop YOLO inference |
| Propulsion | Two DC motors with paddle wheels |
| Collection | Motorized inclined conveyor and waste bin |
| Motor drivers | Two L298N modules |
| Obstacle sensing | Ultrasonic sensor |
| Capacity sensing | Load cell with HX711 |
| Structure | Aluminum frame and rigid foam flotation |
| Payload | Recalled original limit below 1 kg; not a certified rating |
| Wildlife protection | Proposed vibration deterrent; unvalidated and disabled in replacement firmware |

<details><summary>Original circuit diagram</summary>

![Historical wiring diagram](hardware/circuit.webp)

</details>

The original report describes flotation imbalance and conveyor jamming, addressed through flotation/alignment changes and a more flexible belt. See [mechanical notes](mechanical/README.md), [hardware notes](hardware/README.md) and the [revised pin map](hardware/pin-configuration.md). The historical circuit is not a verified safe wiring guide.

## Reconstructed software

| Module | Purpose |
|---|---|
| [Main controller](firmware/main-controller/README.md) | Motor control, sensor interlocks, HTTP commands and dashboard |
| [Camera module](firmware/camera-module/README.md) | Wireless MJPEG stream |
| [Vision bridge](computer-vision/README.md) | YOLO inference and normalized target offset |
| [Dashboard](web-interface/README.md) | Manual controls, telemetry and offline simulation |

![Dashboard schematic](architecture/dashboard-preview.svg)

*Illustrative dashboard layout; sample values are synthetic, not measured telemetry.*

## Getting started

**No hardware required:** download the repository and open `web-interface/dashboard.html` in a browser. Keep simulation enabled. This is a UI demonstration, not a physics simulator.

For vision-only preview and eventual bench integration, follow the [integration guide](documentation/integration.md). Before energizing motors, complete the [validation checklist](validation/README.md). The default calibration intentionally prevents arming. The 500 g threshold, 25 cm obstacle threshold and 750 ms lease are provisional reconstruction settings.

## Validation and limitations

| Item | Status |
|---|---|
| Historical prototype and documentation | Archived; original team reports water testing |
| Replacement target-selection tests | Passed locally (5 tests) |
| Dashboard JavaScript syntax | Checked locally |
| Arduino compilation, browser interaction, live inference | Pending |
| Physical integration and aquatic safety | Pending |

No quantitative collection rate, detection accuracy, endurance or safe payload has been independently established. Automatic mode is target following, not complete autonomous path planning. A software stop is not a physical emergency cutoff. Generic YOLO weights are not a validated floating-trash detector.

## Repository map

```text
architecture/       System diagram and presentation assets
hardware/           Historical circuit and revised wiring notes
mechanical/         Fabrication and design notes
firmware/           Replacement Arduino sketches
computer-vision/    YOLO bridge and unit tests
web-interface/      Dashboard and simulation
media/              Historical photos and videos
documentation/      Original report, poster and integration guide
validation/         Test plan and evidence status
.github/workflows/  Automated source checks
```

## Project history and team

Original development: November 2024, Sri Lanka Institute of Information Technology (SLIIT), IE1004 — Computational Thinking.

**Original team:** Dulwan Dahan · Shamim Basha · Sabeerul Rashaad · Chamath Dilshan.

**Archive maintainer:** Dulwan Dahan. Software reconstruction: December 2026. Individual contribution details have not yet been recorded. Separate repositories were maintained during the original project; this archive does not claim sole authorship.

[Related historical team repository](https://github.com/Shamim-Basha/Aqua-Pure-Pilot-IOT-Floating-Trash-Collector). Its detection code has not been reconciled with the original YOLO workflow and is not copied here.

## Rights and publication

No open-source license is assigned by this archive. Original materials remain subject to their respective authors' rights. Confirm team permission and rights to footage, music and identifiable people before public distribution. Third-party dependencies retain their own licenses.
