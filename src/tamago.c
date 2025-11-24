#include <math.h>
#include "raymath.h"
#include "tamago.h"

// THIS IS ALL WRONG!
float t_ease_advance(TEase ease, float dt)
{
  if (!ease.func) return 0;
  ease.t = fmin(ease.t_1, ease.t + dt);
  return ease.func(ease.t_0, ease.t_1, ease.t * ease.duration);
} 

