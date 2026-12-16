# workshop-air-watch

An in-memory workshop air-quality state machine that validates simulated PPM readings, enforces monotonic timestamps, and applies hysteresis to warning/critical alarms. Outputs a ventilation recommendation, not hardware commands. This is not a calibrated air-quality, fire, occupational safety, or life-safety device.

## Run tests

Requires Python 3.10+ with no external dependencies.

```bash
python -m unittest discover -s tests -v
```

The Python prototype is preserved. Its existing strict timestamp behavior intentionally differs from the C++ device-oriented stale-sample guard.

## C++ Arduino / ESP32 implementation

The C++11 core is in `arduino/WorkshopAirWatch/src/WorkshopAirWatch.h`. Settings now include a maximum accepted sample gap (default 10 seconds). A longer gap returns `Unknown`, recommends investigation/ventilation, and resynchronises the clock; one subsequent fresh valid sample is needed to recover. Invalid values and timestamps also return fail-safe `Unknown`. Hysteresis remains applied only to valid consecutive samples.

The `IndicatorDemo` potentiometer produces synthetic PPM and lights an advisory LED; it is not a pollution monitor, gas detector or safety alarm. Uno uses A0/D8; classic ESP32 uses GPIO34/18. Never rely on this project for human safety.

```sh
cmake -S . -B build && cmake --build build
ctest --test-dir build --output-on-failure
```

Host C++ tests cover hysteresis, invalid values and missed-sample fail-safe recovery. Sensor calibration, independent safety alarms, wiring, and physical board operation are not verified.
