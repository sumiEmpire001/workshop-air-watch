#include "ventilation_duty_guard.hpp"
#include <cassert>
int main() {
  airwatch::VentilationDutyGuard g(100);
  assert(g.permit(10,true,true));
  assert(g.permit(109,true,true));
  assert(!g.permit(110,true,true)); // exact maximum is denied
  assert(g.faulted());
  assert(!g.reset(false)); assert(g.faulted());
  assert(g.reset(true)); assert(!g.permit(200,false,true));
  airwatch::VentilationDutyGuard wrap(30);
  assert(wrap.permit(0xfffffff0UL,true,true));
  assert(wrap.permit(0x0000000dUL,true,true));
  assert(!wrap.permit(0x0000000eUL,true,true));
  airwatch::VentilationDutyGuard invalid(0);
  assert(!invalid.permit(1,true,true)); assert(invalid.faulted());
}
