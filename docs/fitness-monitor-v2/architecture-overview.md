# Fitness Monitor 2.0 Architecture Overview

This document summarizes the runtime software architecture of the Fitness Monitor as of v2.0.

## Runtime model

- RTOS: FreeRTOS on Tiva C LaunchPad + Orbit OLED BoosterPack.
- Concurrency: small set of periodic tasks, coordinated via message queues and snapshot requests.
- Single owner for mutable device state (Active Object): deviceStateManager task.
- I/O and peripherals are abstracted behind thin HALs.

## Tasks and responsibilities

- deviceStateManager_Task (priority 4)
  - Sole owner of mutable state (steps, goal, units, modes, ticks, flash messages).
  - Processes update messages (deviceStatePost... APIs) from other tasks.
  - Serves race-free snapshots via request/response queues.
  - Derives values (e.g., distance from steps) and timestamps.

- updateStepLogic_Task (priority 3, ~200 Hz)
  - Samples accelerometer via accelerometer HAL.
  - Filters/smooths and detects step edges.
  - Posts step increments and workout start events.
  - Triggers goal reached flash message/state when appropriate.

- userInputUpdateState_Task (priority 2, ~75 Hz)
  - Polls buttons, switch, and ADC via user_input HAL.
  - Handles UI navigation, unit toggle, goal editing/commit, reset (long-press).
  - In test/debug mode, applies manual step increments/decrements.
  - Posts updates to deviceStateManager.

- pollClientCommunication_Task (priority 2, ~100 Hz)
  - Parses newline-terminated “fm!” commands over UART via serial HAL.
  - Executes commands by posting to deviceStateManager and/or requesting a snapshot.
  - Builds single-object JSON responses with a status field.

- displayUpdate_Task (priority 1, ~5 Hz)
  - Requests snapshots and renders the current screen via display HAL.
  - Shows flash messages and progress toward goals.

## Task and queue connections
```mermaid
flowchart TB
    LcmdA["Task"] -->|Write Queue| LcmdB["State Manager"]
    LsnapReq["Task"] -.->|snapshot request queue| Lstate["State Manager"]
    Lstate -.->|snapshot response queue| LsnapReq
    LhalTask["Task"] --- LhalDev["HAL"]
```

```mermaid
flowchart LR
    COMMS["pollClientCommunication_Task (100 Hz)"]
    UI["userInputUpdateState_Task (75 Hz)"]
    STATE["deviceStateManager_Task"]
    STEP["updateStepLogic_Task (200 Hz)"]
    DISP["displayUpdate_Task (5 Hz)"]

  %% Producers -> State manager (commands)
  UI --> STATE
  STEP --> STATE
  COMMS --> STATE
  DISP --> STATE

  %% Snapshot request/response (all tasks)
  UI -.-> STATE
  STATE -.-> UI
  STEP -.-> STATE
  STATE -.-> STEP
  DISP -.-> STATE
  STATE -.-> DISP
  COMMS -.-> STATE
  STATE -.-> COMMS

  %% HALs
  UI --- UIHAL["User Input HAL"]
  STEP --- ACCHAL["Accelerometer HAL"]
  DISP --- DISP_H["Display HAL"]
  COMMS --- SERHAL["Serial HAL"]

  %% External: Client -> Bridge -> Serial HAL
  CLIENT["Mobile/PC Client"] <-->|Wireless/USB| BRIDGE["External Radio/USB Bridge"]
  BRIDGE <-->|UART JSON| SERHAL

```

## Example flow: client query “fm!get”

Note: This is a Mermaid sequence diagram (sequenceDiagram). The client exchanges UART bytes with the Serial HAL; the COMMS task polls the HAL.

```mermaid
sequenceDiagram
  participant Client
  participant SERHAL as Serial HAL
  participant COMMS as pollClientCommunication
  participant STATE as deviceStateManager

  Client->>SERHAL: "fm!get\n" (UART)
  COMMS->>SERHAL: poll read
  SERHAL-->>COMMS: line "fm!get"
  COMMS->>STATE: snapshot request
  STATE-->>COMMS: snapshot response
  COMMS->>SERHAL: write JSON
  SERHAL-->>Client: {"stepCount":"...","...","status":"ok"} (UART)
```

## Key design elements and patterns

- Active Object
  - deviceStateManager serializes all mutations via a message queue.
- Snapshot Read
  - Non-owning tasks request a consistent state copy via request/response queues.
- Command Pattern (lightweight)
  - pollClientCommunication parses “fm!” strings to operations and executes them.
- Layered HAL
  - Peripherals (serial, display, buttons/ADC, accelerometer) are abstracted to ease portability.
- Deterministic timing
  - All periodic tasks use vTaskDelayUntil with pdMS_TO_TICKS(...) to keep stable rates.
- Error handling
  - Client responses are single JSON objects with "status": "ok" or "error: <reason>".

## Timing and rates (nominal)

- Accelerometer processing: 200 Hz
- User input scanning and UI logic: 75 Hz
- Client I/O polling: 100 Hz
- Display refresh: 5 Hz
- Time base: FreeRTOS tick; millis derived from tick count.

## Extensibility

- New UI behaviors: add deviceStatePost* messages and display logic.
- New client commands: extend parser and reuse post/snapshot calls.
- New hardware: replace HALs and adjust build scripts; core protocol and tasks remain unchanged.
