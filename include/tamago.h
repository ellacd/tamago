#ifndef TAMAGO_H
#define TAMAGO_H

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
#endif
