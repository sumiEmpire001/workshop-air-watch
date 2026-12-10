# workshop-air-watch

An in-memory workshop air-quality state machine that validates simulated PPM readings, enforces monotonic timestamps, and applies hysteresis to warning/critical alarms. Outputs a ventilation recommendation, not hardware commands. This is not a calibrated air-quality, fire, occupational safety, or life-safety device.

## Run tests

Requires Python 3.10+ with no external dependencies.

```bash
python -m unittest discover -s tests -v
```

## C++ Arduino / ESP32 implementation

The existing Python alarm engine is preserved. The C++11 equivalent and LED-only potentiometer demo remain under `arduino/WorkshopAirWatch`.

A new `SampleWatchdog.h` provides a fixed-memory freshness gate. It fails closed before the first sample, latches invalid/stale samples, accepts recovery only after a valid sample, validates a nonzero timeout below half the uint32 timer range, and uses unsigned subtraction for millis rollover. The host test covers startup, timeout boundary, stale fault, invalid input, recovery and rollover.

Build host tests with CMake/CTest. Uno demo pins: A0/D8; classic ESP32: GPIO34/18. This is only an advisory monitor; never rely on it for hazardous-air or life-safety protection. The watchdog is not a certified gas detector, and physical sensors, calibration, interlocks and alarms remain unverified.
