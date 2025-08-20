# Fitness Monitor v2 Behaviour Additions (relative to v1)

This document lists only the additions to behaviour introduced in v2.

- All commands are case-sensitive.
- All responses are single JSON objects.
- Unless stated otherwise, values are returned as strings.

## Remote Client/Server Interface

- The device acts as a simple command/response server over the wireless/serial link.
- Each client message must be prefixed with "fm!" (or "fm!test" for test helpers).
- The device returns exactly one JSON response per command.

Response status:
- On success: "status": "ok"
- On failure: "status": "error: <reason>" (human-readable message beginning with "error")

## Remote Commands (mirror UI actions)

- fm!step_screen
  - Switch to the Steps screen.
- fm!distance_screen
  - Switch to the Distance screen.
- fm!goal_screen
  - Switch to the Set Goal screen.
- fm!switch_units_SI
  - Set step unit: "steps"; distance unit: "km".
- fm!switch_units_Alt
  - Set step unit: "percentage"; distance unit: "miles".
- fm!set_goal=<N>
  - Set the step goal to the unsigned integer N.
  - Validation:
    - Non-empty decimal digits only; otherwise "error: invalid number".
    - 0 ≤ N ≤ 65535; otherwise "error: number too large".
- fm!reset
  - Reset stored workout state (steps, distance).
  - Display a temporary flash message "Reset!" and switch to the Flash Message screen.

## Remote Queries

- fm!get
  - Returns a snapshot of device state with the following fields:
    - "stepCount"
    - "distanceTravelledKm"
    - "stepGoal"
    - "stepUnitSetting"  // "steps" or "percentage"
    - "distanceUnitSetting"  // "km" or "miles"
    - "currentScreenName"  // "steps", "distance", "goal Setting", or "flash Message"
    - "currentModeName"  // "debug" or "operation"
    - "millisSinceLastReset"  // non-negative milliseconds since last reset
  - Example shape:
    { "stepCount": "...", ..., "millisSinceLastReset": "...", "status": "ok" }

- fm!get_goal_progress
  - Returns:
    - "goalProgress": "<steps>/<goal>"
  - Example shape:
    { "goalProgress": "1234/5000", "status": "ok" }

Notes:
- All returned values are strings (including numbers and time).
- Field names and value spellings are as shown above.

## Remote Test Helpers

- fm!test_steps=<N>
  - Directly set the stored step count to the unsigned integer N.
  - Validation:
    - Non-empty decimal digits only; otherwise "error: invalid number".

## Error Handling

- Unknown or malformed command after "fm!": "error: invalid fm command"
- Unrecognized operation name: "error: not a valid operation"
- Numeric validation failures:
  - Non-digit or empty: "error: invalid number"
  - Out of range (goal): "error: number too large"
- If a query cannot be fulfilled (e.g., buffer limits), the response includes "status" with an error message.

## Prompt to Move

- The device provides a prompt to encourage the user to start moving
- if they have not taken a step for 15 seconds. This prompt is in the
- form of an on-screen message that lasts for 3 seconds.

## Calorie Counting

- The device estimates the amount of calories burned by the user through
- a simple calculation based on the weight of an average new zealander,
- the number of steps taken, and the MET value of walking.

- This estimate is displayed on the same screen as the estimated number 
- of steps and the duration of the workout.

## Improved Step Counting Accuracy

- The accuracy of the step counting algorithm has been greatly improved 
- by incorporating many of the ideas from "500 Lines or Less A Pedometer 
- in the real world" by Dessy Daskalov. Namely, three IIR filters
- and hysteresis.   

