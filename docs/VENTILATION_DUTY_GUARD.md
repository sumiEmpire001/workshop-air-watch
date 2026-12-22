# Ventilation duty guard

A host-testable C++11 policy guard that bounds continuous ventilation requests.
Invalid sensor status, invalid timeout configuration, and elapsed-time
ambiguity fail closed. A trip remains latched until the caller supplies an
independent safe-confirmation signal to reset it.

This is an advisory software guard, not a motor driver or air-quality safety
device. It does not enforce electrical isolation, fan feedback, thermal
protection, fire protection, occupational exposure limits, or independent
emergency ventilation. Do not use it for life safety or hazardous-air alarms.

Host test: `g++ -std=c++11 -Wall -Wextra -Werror -pedantic cpp/ventilation_duty_guard_test.cpp -o test && ./test`.
