# ADR-2: Hardware Abstraction Layers for all hardware interactions

**Status**: Accepted

## Context
To support portability, testability, and maintainability as we migrate to FreeRTOS (see ADR-1), we need to decouple application logic from device specifics (TIVA now, others later). We have implemented HALs for every hardware interaction to enable board changes, unit testing with mocks, and parallel development. Alternatives considered:
- Vendor SDKs used directly (e.g., TivaWare)


## Decision
Standardize on project-specific HALs for all hardware interactions.
- Define minimal, stable C interfaces per domain (GPIO, ADC, I2C, UART, clock, display).
- Provide per-board implementations (e.g., TIVA) and test doubles/mocks for unit tests.
- Application/RTOS tasks depend only on HAL interfaces; no direct register access outside HAL.
- Select implementations at build-time via configuration; keep ISR-safe APIs and non-blocking variants with timeouts; return explicit error codes; document thread-safety.

## Consequences
- Benefits: portability across MCUs, improved testability (mockable I/O), clearer separation of concerns.
- Trade-offs: upfront effort to design/maintain interfaces, slight indirection/overhead, risk of leaky abstractions if interfaces are too generic.
- Mitigations: interface review gates, conformance tests per HAL

