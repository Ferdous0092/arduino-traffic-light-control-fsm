# Arduino Traffic Light Control | Finite-State Machine

![Arduino](https://img.shields.io/badge/Platform-Arduino-00878F?logo=arduino&logoColor=white) ![C++](https://img.shields.io/badge/Language-Embedded_C%2B%2B-00599C?logo=cplusplus&logoColor=white) ![FSM](https://img.shields.io/badge/Logic-Finite_State_Machine-4654A3) ![Status](https://img.shields.io/badge/Status-Educational_Prototype-grey)

A curated **embedded-systems coursework portfolio** demonstrating traffic-light sequencing, a five-state vehicle/pedestrian controller, Arduino GPIO, and `millis()`-based timing.

> **Scope and verification:** The single-controller pedestrian-crossing FSM is the main example. The two-Arduino master/slave extension is an **unfinished experiment**. The uploaded coursework archive did not include repeatable build logs or end-to-end hardware test results. See [validation notes](docs/VALIDATION.md).

## Highlights

| Area | Implementation |
| --- | --- |
| Platform | Arduino-compatible microcontrollers |
| Language | Arduino C++ |
| Architecture | `TrafficLight` class + five-state FSM |
| Inputs | Pedestrian push-button on D13, internal pull-up |
| Outputs | Three vehicle LEDs and two pedestrian LEDs |
| State timing | `millis()`-based 2,000 ms and 5,000 ms intervals |
| Extensions | Sequential three-light example; separate two-controller prototype |
| Documentation | Pin map, source-code review, validation checklist, contributor notes |

## Controller architecture

```mermaid
flowchart LR
    B[Pedestrian button / D13] --> FSM[TrafficLight FSM]
    CLOCK[millis timer] --> FSM
    FSM --> VEH[Vehicle LEDs / D8 D7 D4]
    FSM --> PED[Pedestrian LEDs / D11 D12]
```

### Five-state pedestrian crossing

```mermaid
stateDiagram-v2
    [*] --> CAR_GREEN
    CAR_GREEN --> CAR_YELLOW: button request + timer threshold
    CAR_YELLOW --> CAR_RED_PED_GREEN: 2 s
    CAR_RED_PED_GREEN --> CAR_RED_PED_RED: 5 s
    CAR_RED_PED_RED --> CAR_RED_TO_YELLOW: 2 s
    CAR_RED_TO_YELLOW --> CAR_GREEN: 2 s
```

| State | Vehicle lights | Pedestrian lights | Transition |
| --- | --- | --- | --- |
| `CAR_GREEN` | Green | Red | Request received and 5 s threshold met |
| `CAR_YELLOW` | Yellow | Red | 2 s |
| `CAR_RED_PED_GREEN` | Red | Green | 5 s |
| `CAR_RED_PED_RED` | Red | Red | 2 s |
| `CAR_RED_TO_YELLOW` | Yellow | Red | 2 s |

**Timing caveat:** In the supplied source, `previousMillis` is *not* reset on the initial button press. After the controller has been running for more than five seconds, a request may change the light immediately. This remains a known issue, not a validated five-second waiting period.

## Pin assignment (main sketch)

| Signal | Digital pin | I/O |
| --- | --- | --- |
| Vehicle green | D8 | Output |
| Vehicle yellow | D7 | Output |
| Vehicle red | D4 | Output |
| Pedestrian green | D11 | Output |
| Pedestrian red | D12 | Output |
| Pedestrian request button | D13 | Input with `INPUT_PULLUP` |

Use current-limiting resistors for all external LEDs, connect the push-button between D13 and GND, and check wiring before powering the board. The archived drawings and code came from different coursework stages and may not share identical pin assignments.

## Repository layout

```text
.
├── arduino/
│   ├── pedestrian_crossing_fsm/
│   │   └── pedestrian_crossing_fsm.ino
│   ├── sequential_traffic_lights/
│   │   └── sequential_traffic_lights.ino
│   └── dual_controller_prototype/
│       ├── master/master.ino
│       └── slave/slave.ino
├── docs/
│   ├── PROVENANCE.md
│   └── VALIDATION.md
├── .gitignore
└── README.md
```

## Getting started

1. Install the Arduino IDE and select an Arduino-compatible board.
2. Open [`pedestrian_crossing_fsm.ino`](arduino/pedestrian_crossing_fsm/pedestrian_crossing_fsm.ino).
3. Connect the LEDs and button according to the pin map (with proper resistors).
4. Select the board and USB port, then **Verify** and **Upload**.
5. Check the initial vehicle-green/pedestrian-red state; press the button and observe the sequence.
6. Measure timing and record results before stating that hardware testing passed.

> Compilation and hardware execution have **not** been performed as part of this portfolio upload.

## Coursework progression

1. **Sequential traffic lights:** a `TrafficLight` class operates three sets of red/yellow/green LEDs with `delay()` timing.
2. **Pedestrian crossing:** a five-state FSM and `millis()` timer control the vehicle/pedestrian LED sequence.
3. **Two-controller extension:** two sketches explore serial/GPIO coordination. The slave sends `'P'` and `'R'`, while the provided master does **not** parse those messages; thus synchronization is **not demonstrated**.

## Verification status and known limitations

- [x] Source reviewed and duplicate coursework sketches identified
- [x] Source files reorganized as Arduino IDE `.ino` sketches
- [ ] Compile and upload to a real Arduino board
- [ ] Log state transition timing after a late button press
- [ ] Test safe LED switching and repeated cycles
- [ ] Integrate serial receive logic and confirm dual-controller coordination

See [docs/VALIDATION.md](docs/VALIDATION.md) for a reproducible testing checklist.

## Credits and use

This repository is a **curated presentation of supplied coursework**, not a claim of exclusive authorship. One diagram in the supplied archive attributes work to **Md Razin**; that diagram was not included here. Ownership of individual coursework artifacts and permission for wider distribution should be confirmed before treating them as exclusively authored. See [docs/PROVENANCE.md](docs/PROVENANCE.md).

**License:** No license was included in the original archive. No open-source license has been assigned automatically.

**Keywords:** Arduino · Embedded C++ · finite-state machines · GPIO · pedestrian crossing · traffic signals · control logic
