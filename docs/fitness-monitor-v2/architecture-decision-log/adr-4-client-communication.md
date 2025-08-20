# ADR-4: Client communication protocol

**Status**: Accepted

## Context
The Fitness Monitor must expose a simple, low-overhead client/server interface. It should be human-readable for debugging, easy to extend, and capable of returning current device state and performing UI-equivalent actions. 

## Decision
Adopt a line-oriented text command protocol where each client request:
- Is a single line prefixed with "fm!" and terminated by newline.
- Produces exactly one JSON object response.
- Always includes a "status" field: "ok" on success, or an error string starting with "error" on failure.


## Consequences
- Pros: Minimal overhead; human-readable; easy to debug; simple to implement and extend; compatible with UART-like links.
- Cons: Manual parsing; no auth/encryption; limited typing; bounded JSON buffer size requires care when adding fields.

