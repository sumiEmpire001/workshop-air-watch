#pragma once
#include <stdint.h>
namespace airwatch {
class VentilationDutyGuard {
 public:
  explicit VentilationDutyGuard(uint32_t max_on_ms)
    : max_on_(max_on_ms), started_(0), active_(false), fault_(false) {}
  bool permit(uint32_t now_ms, bool sensor_valid, bool request_on) {
    if (!sensor_valid || max_on_ == 0 || max_on_ >= 0x80000000UL) {
      fault_=true; active_=false; return false;
    }
    if (fault_) return false;
    if (!request_on) { active_=false; return false; }
    if (!active_) { active_=true; started_=now_ms; return true; }
    const uint32_t elapsed=now_ms-started_;
    // The configured maximum is a hard upper bound: deny at the boundary.
    if (elapsed >= 0x80000000UL || elapsed >= max_on_) {
      fault_=true; active_=false; return false;
    }
    return true;
  }
  bool faulted() const { return fault_; }
  bool reset(bool independent_safe_confirmation) {
    if (!independent_safe_confirmation) return false;
    fault_=false; active_=false; started_=0; return true;
  }
 private:
  uint32_t max_on_,started_; bool active_,fault_;
};
}
