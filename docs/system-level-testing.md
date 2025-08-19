## System-Level Acceptance Tests (Manual)

The following manual tests validate Fitness Monitor v1.0 against the stated requirements.

- Legend:
  - Req X: References Behaviour requirements and sub-requirements (e.g., 3.1).
  - Con X: Design constraints.
  - Use X: Usability.

Test FM-AC-001 — Power-on and default display (Req 3)
- Preconditions: Device powered off, mounted on TIVA Launchpad with Orbit Boosterpack.
- Steps:
  1) Power on the device.
- Expected:
  - Device boots without errors and shows a default metric (steps or distance).
  - Display is legible and updates when the device is moved.

Test FM-AC-002 — Toggle displayed metric (Req 3.1)
- Preconditions: Device on; some steps recorded or test mode available.
- Steps:
  1) Use device controls to switch to “Steps” view.
  2) Switch to “Distance” view.
  3) Switch to Goal view
- Expected:
  - Steps view shows a numeric step count.
  - Distance view shows a numeric distance with unit label.
  - Switching is immediate and repeatable without errors.

Test FM-AC-003 — Change display units (Req 3.2)
- Preconditions: Distance view active.
- Steps:
  1) Change distance units (e.g., km ↔ mi).
  2) Observe value and unit label.
- Expected:
  - Unit label changes to the selected unit.
  - Distance value converts appropriately for the new unit.
  - No loss of accumulated distance.

Test FM-AC-004 — Step estimation during walking (Req 1)
- Preconditions: Step count visible; device reset or known baseline.
- Steps:
  1) Walk 10 counted steps at normal pace on level ground.
- Expected:
  - Reported step count within ±10% of 10 (i.e., 9–11).
  - Step count increases monotonically during walking.

Test FM-AC-005 — No false steps at rest (Req 1)
- Preconditions: Device stationary on a stable surface for 10 seconds.
- Steps:
  1) Observe step count for 10 seconds without moving the device.
- Expected:
  - Step count does not increase.

Test FM-AC-006 — Set a step goal (Req 4)
- Preconditions: Device on.
- Steps:
  1) Open goal settings.
  2) Set goal to 100 steps (or nearest supported value).
- Expected:
  - Goal is stored and displayed (value visible in UI).
  - Goal persists across view changes.

Test FM-AC-007 — Progress toward goal (Req 4.1)
- Preconditions: Goal set (e.g., 1000 steps); progress indicator visible.
- Steps:
  1) Accumulate 100–200 steps (walking or via test mode).
- Expected:
  - Progress indicator increases proportionally (e.g., 10–20%).
  - Displayed progress matches current step count relative to goal.

Test FM-AC-008 — Goal completion notification (Req 4.2)
- Preconditions: Goal set to nearest 100 steps;
- Steps:
  1) Accumulate remaining steps to reach/exceed the goal.
- Expected:
  - A clear notification is shown upon reaching the goal (visual and/or audible).
  - Notification occurs once per goal completion and can be dismissed.
  - Goal completion state persists until reset or a new goal is set.

Test FM-AC-09 — Reset device state (Req 5)
- Preconditions: Non-zero steps and distance; a goal configured.
- Steps:
  1) Activate the reset function.
- Expected:
  - Step count and distance return to zero.
  - Goal and progress are cleared.
  - Units and display preference may remain as user preferences (if designed), but stored activity data is cleared.

Test FM-AC-011 — Enter/exit test mode (Req 6)
- Preconditions: Device on.
- Steps:
  1) Enter test mode via the provided UI action.
  2) Verify the UI indicates test mode is active.
  3) Exit test mode.
- Expected:
  - Clear indication when test mode is active.
  - Exiting returns to normal operation without data corruption.

Test FM-AC-012 — Modify step count in test mode (Req 6.1)
- Preconditions: Test mode active.
- Steps:
  1) Set step count to 1234 via test controls.
- Expected:
  - Step display immediately shows 1234.
  - Goal progress updates accordingly.
  - Value persists after leaving test mode.

Test FM-AC-013 — Modify distance in test mode (Req 6.1)
- Preconditions: Test mode active; distance view selected.
- Steps:
  1) Set distance to 1.23 in current units.
- Expected:
  - Distance display immediately shows 1.23 with correct unit label.
  - Does not unexpectedly alter the step count.

Test FM-AC-014 — Robustness under rapid interactions (Use 1)
- Preconditions: Device on; steps can be accumulated (walking or test mode).
- Steps:
  1) While steps are increasing, rapidly switch between Steps/Distance views for 30 seconds.
  2) Rapidly change units 5–10 times.
- Expected:
  - No freezes, crashes, or loss of counts.
  - Displays remain responsive; values remain consistent.

Test FM-AC-015 — Hardware deployment check (Con 1)
- Preconditions: Physical TIVA Launchpad with Orbit Boosterpack connected.
- Steps:
  1) Power and run the software on the target hardware.
  2) Operate all required inputs (buttons/knob) and verify display.
- Expected:
  - Software runs on the specified hardware.
  - All inputs and display function as required.

## Additional System-Level Acceptance Tests for v2.0

Test FM-AC-016 — Establish wireless client/server session (Req 7)
- Preconditions: FM device running with wireless module connected; client tool ready (mobile app or terminal capable of sending text commands to the device over the configured transport).
- Steps:
  1) Connect the client to the device per configuration (e.g., join SSID or open BLE/Wi-Fi TCP link).
  2) Verify the link is established (module/app indicates connected).
- Expected:
  - Client can open a session to the device.
  - Subsequent commands can be sent and responses received.

Test FM-AC-017 — Command prefix enforcement (Req 7.5, 7.3)
- Preconditions: Connected client session.
- Steps:
  1) Send: get
  2) Send: fm!get
- Expected:
  - For “get”: Response has status "error" (or no response if unsupported), and no state change.
  - For “fm!get”: Single response received with status "ok".

Test FM-AC-018 — Response is JSON object string (Req 7.2)
- Preconditions: Connected client session.
- Steps:
  1) Send: fm!get
  2) Copy response text and parse as JSON in the client/tool.
- Expected:
  - Response is a string that parses into a JSON object (no syntax errors).

Test FM-AC-019 — Status field semantics (Req 7.3)
- Preconditions: Connected client session.
- Steps:
  1) Send a valid command (e.g., fm!get).
  2) Send an invalid command (e.g., fm!unknown).
- Expected:
  - Valid: JSON contains "status": "ok".
  - Invalid: JSON contains "status": "error" and no state change.

Test FM-AC-020 — fm!get payload content and types (Req 7.6)
- Preconditions: Device has non-zero uptime; any view; any units.
- Steps:
  1) Send: fm!get
- Expected (fields present with reasonable values/types):
  - step_count: integer, ≥ 0
  - distance_km: number, ≥ 0, consistent with steps (non-decreasing if steps non-decreasing)
  - step_goal: integer, ≥ 0
  - step_unit: string (e.g., "steps")
  - distance_unit: string (e.g., "km" or "mi")
  - screen: string (current screen name)
  - mode: string (e.g., "normal" or "test")
  - uptime_ms: integer, ≥ 0

Test FM-AC-021 — One response per command; no unsolicited messages (Req 7.1)
- Preconditions: Connected client session.
- Steps:
  1) Send 5 commands in sequence (e.g., fm!get repeated).
  2) Observe responses for 10 seconds after last command.
- Expected:
  - Exactly one response per command (5 total).
  - No extra/unsolicited responses after commands complete.

Test FM-AC-022 — Protocol parity with UI actions (Req 7.4)
- Preconditions: Device idle; fm!get working.
- Steps:
  1) Change units via protocol (e.g., fm!set distance_unit=mi). Verify UI shows miles.
  2) Toggle displayed metric via protocol. Verify UI switches screens.
  3) Set goal via protocol (e.g., fm!set goal=1234). Verify UI shows 1234 and fm!get reflects it.
  4) Enter test mode via protocol. Verify UI indicates test mode.
  5) In test mode, set step_count via protocol (e.g., fm!set step_count=200). Verify UI and fm!get match.
  6) In test mode, set distance via protocol (e.g., fm!set distance=0.50 in current units). Verify UI and fm!get match.
- Expected:
  - Each action succeeds with "status": "ok".
  - UI and fm!get remain consistent after each change.

Test FM-AC-023 — Cross-source data coherence (Req 7.4, 7.6)
- Preconditions: Device in normal mode.
- Steps:
  1) Change units using UI; then send fm!get.
  2) Set a goal using UI; then send fm!get.
- Expected:
  - fm!get reflects the latest UI changes (units, goal).

Test FM-AC-024 — Invalid payload handling (Req 7.3)
- Preconditions: Connected client session; known baseline for goal and counts.
- Steps:
  1) Send: fm!set goal=-10
  2) Send: fm!set step_count=not_a_number
- Expected:
  - Responses have "status": "error".
  - No change to existing goal or step count (verify via fm!get and UI).

Test FM-AC-025 — Reset via protocol (Req 7.4)
- Preconditions: Non-zero step_count/distance; goal set.
- Steps:
  1) Send: fm!reset
  2) Immediately send: fm!get
- Expected:
  - step_count and distance_km reset to baseline (0 or device-defined baseline).
  - step_goal cleared per product design.
  - uptime_ms near zero and increasing thereafter.

Test FM-AC-026 — Uptime progression in milliseconds (Req 7.6)
- Preconditions: Device running ≥ 1 second.
- Steps:
  1) Send: fm!get and record uptime_ms (t1).
  2) Wait ~1000 ms.
  3) Send: fm!get and record uptime_ms (t2).
- Expected:
  - t2 - t1 ≈ 1000 ms (within reasonable tolerance, e.g., ±150 ms).