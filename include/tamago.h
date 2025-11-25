#ifndef TAMAGO_H
#define TAMAGO_H

#include <stdbool.h>
#include "nori_str.h"

enum TRetCode {
  TAMAGO_ERR = -1,
  TAMAGO_OK = 0,
  TAMAGO_NOT_FOUND,
  TAMAGO_NULL_ARG,
  TAMAGO_INVALID,
  TAMAGO_ALLOC_FAIL,
  TAMAGO_OVERWRITE,
};

typedef struct TEase TEase;
struct TEase {
  float t_0;
  float t_1;
  float t;
  float duration;
  float (*func)(float, float, float);
};

float t_ease_advance(TEase ease, float dt);

#define TEXTURE_MISSING (Texture2D){0}

#define DEBUG_LINES 16
typedef struct TDebugOverlay TDebugOverlay;
struct TDebugOverlay {
  _Bool line_is_valid[DEBUG_LINES];
  NString *lines[DEBUG_LINES];
};

static TDebugOverlay t_global_debug;

void tdebug_init(void);
void tdebug_pin(uint32_t line, const NString *s);
void tdebug_pin_cstr(uint32_t l, const char *s);
void tdebug_pin_format(uint32_t l, const char *f, ...);
void tdebug_assign_contents(NString *to);
void tdebug_cleanup(void);

// void tdebug_log(NString *s);

#endif
