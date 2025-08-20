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
    LsnapReq["Task"] -.->|Snapshot request queue| Lstate["State Manager"]
    Lstate -.->|Snapshot response queue| LsnapReq
    LhalTask["Task"] --- LhalDev["HAL"]

    %% Legend/Key
  subgraph Legend
    L1["—> Command
    -.-> Snapshot
      — HAL"]
  end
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

## Header dependency tree (src)

```mermaid
%%{init: {'flowchart': {'curve': 'linear', 'nodeSpacing': 40, 'rankSpacing': 70}}}%%
flowchart LR

  %% Sources on a single row
  subgraph SRC_ROW["Sources (C)"]
    direction LR
    S_TASKS["Tasks: user_input.c, step_logic.c, display.c, client_communication.c"]
    S_STATE["device_state.c"]
    S_MAIN["fitness_monitor_main.c"]
    S_UTIL["Utils: IIRFilter.c, average.c"]
  end

  %% Row 1: App headers next to HAL headers (for straight horizontal links)
  subgraph HDR_ROW1["Headers: App + HAL"]
    direction LR
    subgraph H_APP["Fitness Monitor Interfaces"]
      direction TB
      H_ADC["ADC_handler.h"]
      H_SERIAL_IF["serial_interface.h"]
      H_ACCEL["accelerometer.h"]
      H_CLOCK["clock.h"]
      H_DISP["display.h"]
      H_UI["user_input.h"]
      H_STEP["step_logic.h"]
      H_CLIENT["client_communication.h"]
      H_STATE["device_state.h"]
    end

    subgraph H_HAL["HAL Interfaces"]
      direction TB
      H_SERIAL_HAL["serial_hal.h"]
      H_ACCEL_HAL["accelerometer_hal.h"]
      H_CLOCK_HAL["clock_hal.h"]
      H_DISP_HAL["display_hal.h"]
      H_ADC_HAL["adc_hal.h"]
      H_USER_INPUT_HAL["user_input_hal.h"]
    end
  end

  %% Row 2: Utils under App; IO under HAL (for vertical links without crossing)
  subgraph HDR_ROW2["Utils"]
      direction TB
      H_FILTER["IIRFilter.h"]
      H_AVG["average.h"]
    end

  subgraph TIVAROW["Tivaware/OrbiteOLED drivers"]
    direction RL
    T_SERIAL_HAL["serial_hal_tiva.c"]
    T_ACCEL_HAL["accelerometer_hal_tiva.c"]
    T_CLOCK_HAL["clock_hal_tiva.c"]
    T_DISP_HAL["display_hal_tiva.c"]
    T_ADC_HAL["adc_hal_tiva.c"]
    T_USER_INPUT_HAL["user_input_hal_tiva.c"]
  end

  %% Sources -> headers (vertical where possible)
  S_MAIN --> H_STATE
  S_STATE --> H_CLOCK
  S_STATE --> H_STATE
  
  S_TASKS --> H_ADC
  S_TASKS --> H_UI
  S_TASKS --> H_STEP
  S_TASKS --> H_DISP
  S_TASKS --> H_CLIENT
  S_TASKS --> H_ACCEL
  S_TASKS --> H_SERIAL_IF
  S_TASKS --> H_CLOCK

  S_UTIL --> H_FILTER
  S_UTIL --> H_AVG


  %% Header-to-header (kept strictly within or between the two row columns)
  H_SERIAL_IF --> H_SERIAL_HAL
  H_ACCEL --> H_ACCEL_HAL
  H_CLOCK --> H_CLOCK_HAL
  H_DISP --> H_DISP_HAL
  H_UI --> H_USER_INPUT_HAL
  H_ADC --> H_ADC_HAL


  H_SERIAL_HAL --- T_SERIAL_HAL
  H_ACCEL_HAL ---  T_ACCEL_HAL
  H_CLOCK_HAL --- T_CLOCK_HAL
  H_DISP_HAL --- T_DISP_HAL
  H_USER_INPUT_HAL --- T_USER_INPUT_HAL
  H_ADC_HAL --- T_ADC_HAL  
```



