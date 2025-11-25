#include <stdarg.h>
#include <math.h>
#include "nori_str.h"
#include "raymath.h"
#include "tamago.h"

// THIS IS ALL WRONG!
float t_ease_advance(TEase ease, float dt)
{
  if (!ease.func) return 0;
  ease.t = fmin(ease.t_1, ease.t + dt);
  return ease.func(ease.t_0, ease.t_1, ease.t * ease.duration);
} 

void tdebug_init(void)
{
  uint32_t i;
  for (i = 0; i < DEBUG_LINES; i++) {
    t_global_debug.line_is_valid[i] = false;
  }
  return;
}

void tdebug_pin(uint32_t l, const NString *s)
{
  if (l + 1 > DEBUG_LINES) return;
  if (t_global_debug.line_is_valid[l]) {
    nstr_assign(t_global_debug.lines[l], s);
  } else {
    nstr_from_nstr(t_global_debug.lines[l]);
    t_global_debug.line_is_valid[l] = true;
  }
}

void tdebug_pin_cstr(uint32_t l, const char *s)
{
  if (l + 1 > DEBUG_LINES) return;
  if (t_global_debug.line_is_valid[l]) {
    nstr_assign_cstr(t_global_debug.lines[l], s);
  } else {
    t_global_debug.lines[l] = nstr_from_cstr(s);
    t_global_debug.line_is_valid[l] = true;
  }
}

void tdebug_assign_contents(NString *to)
{
  uint32_t i;
  nstr_assign_static(to, "");
  for (i = 0; i < DEBUG_LINES; i++) {
    if (t_global_debug.line_is_valid[i]) {
      nstr_concat(to, t_global_debug.lines[i]);
    }
  }
}

void tdebug_cleanup(void)
{
  uint32_t i;
  for (i = 0; i < DEBUG_LINES; i++) {
    if (t_global_debug.line_is_valid[i]) {
      nstr_destroy(t_global_debug.lines[i]);
      t_global_debug.line_is_valid[i] = false;
    }
  }
}
