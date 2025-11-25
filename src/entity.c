#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include "raylib.h"
#include "tamago.h"

typedef struct Entity Entity;
typedef union Property Property;
typedef union Collider collider;
typedef struct PropertyList PropertyList;

#define ENTITY_INTERNAL
#include "entity.h"

struct Entity {
  const char *name;
  uint32_t id;
  Vector2 pos;
  PropertyList *props;
};

struct PropertyList {
  uint32_t qty;
  uint32_t mlen;
  union Property **entry;
};

// Colliders for Physics property
typedef struct ColliderCommon ColliderCommon;
struct ColliderCommon {
  enum ColliderType type;
  Vector2 origin;
};

typedef struct ColliderRec ColliderRec;
struct ColliderRec {
  struct ColliderCommon c;
  float width;
  float height;
};

typedef struct ColliderCirc ColliderCirc;
struct ColliderCirc {
  struct ColliderCommon c;
  float radius;
};

union Collider {
  struct ColliderCommon common;
  struct ColliderRec rec;
  struct ColliderCirc circ;
};

// PROPERTIES
typedef struct PropCommon PropCommon;
struct PropCommon {
  enum PropertyType type;
};

typedef struct PropMotile PropMotile;
struct PropMotile {
  struct PropCommon common;
  float speed;
  float direction;
  float accel_amt;
  float accel_dir;
};

typedef struct PropMotor PropMotor;
struct PropMotor {
  struct PropCommon common;
  float max_speed;
  float accel;
  float decel;
};

typedef struct PropPhysics PropPhysics;
struct PropPhysics {
  struct PropCommon common;
  union Collider collider;
  _Bool is_solid;
  _Bool blocks_light;
};

typedef struct PropRenderCommon PropRenderCommon;
struct PropRenderCommon {
  struct PropCommon common;
  enum RenderType type;
  Vector2 origin;
  float scale;
  Color color;
};

typedef struct PropRenderTexture PropRenderTexture;
struct PropRenderTexture {
  struct PropRenderCommon common;
  Texture2D texture;
};

typedef struct PropRenderRect PropRenderRect;
struct PropRenderRect {
  struct PropRenderCommon common;
  Rectangle r;
};

typedef struct PropRenderCirc PropRenderCirc;
struct PropRenderCirc {
  struct PropRenderCommon common;
  float radius;
};

typedef struct PropFacing PropFacing;
struct PropFacing {
  struct PropCommon common;
  float facing;
};

typedef struct PropVision PropVision;
struct PropVision {
  struct PropCommon common;
  float fov; // 0 to 2pi;
};

union Property {
  struct PropCommon common;
  struct PropMotile motile;
  struct PropMotor motor;
  struct PropPhysics physics;
  struct PropRenderCommon render;
  struct PropRenderTexture render_tex;
  struct PropRenderRect render_rect;
  struct PropRenderCirc render_circ;
  struct PropFacing facing;
  struct PropVision vision;
};

enum EntityTypes {
  E_PLAYER,
  E_ENEMY,
  E_TYPES_COUNT
};

Entity *t_entity_create(const char *name)
{
  static uint32_t next_id = 1;
  Entity *e = malloc(sizeof(*e));
  e->pos = (Vector2){0, 0};
  e->props = NULL;
  e->name = name;
  e->id = next_id++;
  return e;
}

// TODO: proper copy constructor
Entity *t_entity_copy(const Entity *e) { return NULL; }

const char *t_entity_get_name(const Entity *e)
{
  return e->name;
}

enum TRetCode t_entity_set_coords(Entity *e, Vector2 coords)
{
  if (!e) return TAMAGO_NULL_ARG;
  e->pos = coords;
  return TAMAGO_OK;
}

Vector2 t_entity_get_coords(const Entity *e)
{
  return e ? e->pos : (Vector2) {0};
}

enum TRetCode t_entity_update(Entity *e, float dt)
{
  Property *p;
  if (!e) return TAMAGO_NULL_ARG;
  p = t_entity_get_property(e, PROPERTY_MOTILE);
  if (p) {
    float dx, dy;
    dx = p->motile.speed * cos(p->motile.direction);
    dy = p->motile.speed * sin(p->motile.direction);
    e->pos.x += dx * dt;
    e->pos.y += dy * dt; // Convert from cartesian coords to screen coords
  }
  return TAMAGO_OK;
}

uint32_t t_entity_get_id(const Entity *e)
{
  return e->id;
}

_Bool t_entity_has_render(const Entity *e)
{
  return (_Bool) t_entity_get_property(e, PROPERTY_RENDER);
}

enum TRetCode t_entity_grant_render_texture(Entity *e, Texture2D texture,
                                         Vector2 origin, float scale,
                                         Color tint)
{
  PropRenderTexture *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = (PropRenderTexture *) t_entity_get_property(e, PROPERTY_RENDER);
  if (!prop) {
    prop = malloc(sizeof(PropRenderTexture));
    ((PropCommon *) prop)->type = PROPERTY_RENDER;
    ((PropRenderCommon *) prop)->type = RENDER_TEXTURE;
  }
  prop->texture = texture;
  prop->common.origin = origin;
  prop->common.scale = scale;
  prop->common.color = tint;
  t_entity_set_property(e, (Property *) prop);
  return TAMAGO_OK;
}

enum TRetCode t_entity_grant_render_rect(Entity *e, Rectangle r, Color c);
enum TRetCode t_entity_grant_render_circ(Entity *e, float r, Color c);

enum TRetCode t_entity_set_texture(Entity *e, Texture2D texture)
{
  PropRenderTexture *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = (PropRenderTexture *) t_entity_get_property(e, PROPERTY_RENDER);
  if (!prop) return TAMAGO_NOT_FOUND;
  prop->texture = texture;
  return TAMAGO_OK;
}

enum TRetCode t_entity_set_texture_origin(Entity *e, Vector2 origin)
{
  PropRenderTexture *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = (PropRenderTexture *) t_entity_get_property(e, PROPERTY_RENDER);
  if (!prop) return TAMAGO_NOT_FOUND;
  ((PropRenderCommon *) prop)->origin = origin;
  return TAMAGO_OK;
}

Texture2D t_entity_get_texture(const Entity *e)
{
  PropRenderTexture *prop;
  if (!e) return TEXTURE_MISSING;
  prop = (PropRenderTexture *) t_entity_get_property(e, PROPERTY_RENDER);
  if (!prop) return TEXTURE_MISSING;
  return prop->texture;
}

Vector2 t_entity_get_texture_origin(const Entity *e)
{
  PropRenderTexture *prop;
  if (!e) return (Vector2){0};
  prop = (PropRenderTexture *) t_entity_get_property(e, PROPERTY_RENDER);
  if (!prop) return (Vector2){0};
  return ((PropRenderCommon *) prop)->origin;
}

enum TRetCode t_entity_draw(const Entity *e)
{
  Property p;
  if (!e) return TAMAGO_NULL_ARG;
  p = *t_entity_get_property(e, PROPERTY_RENDER);
  switch(p.render.type) {
  case RENDER_TEXTURE:
    // Raylib facing has 0 = up; our facing is mathy, so we have 0 = right
    // CAUTION: Raylib might count facing clockwise, but we do it CCW
    // Scale unimplemented for textures.
    DrawTexturePro(p.render_tex.texture,
                   (Rectangle){0, 0, p.render_tex.texture.width, p.render_tex.texture.height},
                   (Rectangle){e->pos.x, e->pos.y,
                               p.render_tex.texture.width, p.render_tex.texture.height},
                   p.render.origin,
                   t_entity_get_facing_degrees(e),
                   p.render.color);
    break;
  case RENDER_RECT:
    DrawRectanglePro(p.render_rect.r,
                    p.render.origin,
    t_entity_get_facing_degrees(e),
    p.render.color);
    break;
  case RENDER_CIRC:
    DrawCircleV(p.render.origin, p.render_circ.radius, p.render.color);
    break;
  default:
    return TAMAGO_NOT_FOUND;    
  }
  return TAMAGO_OK;
}

// Motile
enum TRetCode t_entity_grant_motile(Entity *e)
{
  Property *prop;
  if (!e) return TAMAGO_NULL_ARG;
  if (t_entity_is_motile(e)) return TAMAGO_OK;
  prop = malloc(sizeof(PropMotile));
  prop->common.type = PROPERTY_MOTILE;
  prop->motile.direction = 0;
  prop->motile.speed = 0;
  t_entity_set_property(e, prop);
  return TAMAGO_OK;
}

_Bool t_entity_is_motile(const Entity *e)
{
  if (!e) return false;
  if (t_entity_get_property(e, PROPERTY_MOTILE)) return true;
  else return false;
}

float t_entity_get_speed(const Entity *e)
{
  PropMotile *prop;
  if (!e) return 0.0f;
  prop = (PropMotile *) t_entity_get_property(e, PROPERTY_MOTILE);
  if (!prop) return 0.0f;
  return prop->speed;
}

float t_entity_get_move_direction(const Entity *e)
{
  PropMotile *prop;
  if (!e) return 0.0f;
  prop = (PropMotile *) t_entity_get_property(e, PROPERTY_MOTILE);
  if (!prop) return 0.0f;
  return prop->direction;
}

Vector2 t_entity_get_xy_velocity(const Entity *e)
{
  PropMotile *prop;
  if (!e) return (Vector2){0};
  prop = (PropMotile *) t_entity_get_property(e, PROPERTY_MOTILE);
  if (!prop) return (Vector2){0};
  return (Vector2) {prop->speed * cos(prop->direction), prop->speed * sin(prop->direction)};
}

enum TRetCode t_entity_set_speed(Entity *e, float speed)
{
  PropMotile *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = (PropMotile *) t_entity_get_property(e, PROPERTY_MOTILE);
  if (!prop) return TAMAGO_NOT_FOUND;
  prop->speed = speed;
  return TAMAGO_OK;
}

enum TRetCode t_entity_set_move_direction(Entity *e, float direction)
{
  PropMotile *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = (PropMotile *) t_entity_get_property(e, PROPERTY_MOTILE);
  if (!prop) return TAMAGO_NOT_FOUND;
  prop->direction = direction;
  return TAMAGO_OK;
}

// Motor
enum TRetCode t_entity_grant_motor(Entity *e)
{
  if (t_entity_has_motor(e)) return TAMAGO_OK;
  return t_entity_grant_motor_with(e, 0, 0, 0);
}

enum TRetCode t_entity_grant_motor_with(Entity *e, float max_speed,
                                        float accel, float decel)
{
  Property *prop;
  if (!e) return TAMAGO_NULL_ARG;
  if (t_entity_has_motor(e)) {
    prop = t_entity_get_property(e, PROPERTY_MOTOR);
    prop->motor.max_speed = max_speed;
    prop->motor.accel = accel;
    prop->motor.decel = decel;
    return TAMAGO_OK;
  }
  prop = t_entity_get_property(e, PROPERTY_MOTILE);
  if (!prop) t_entity_grant_motile(e);
  prop = malloc(sizeof(PropMotor));
  prop->common.type = PROPERTY_MOTOR;
  prop->motor.max_speed = max_speed;
  prop->motor.accel = accel;
  prop->motor.decel = decel;
  t_entity_set_property(e, prop);
  return TAMAGO_OK;
}

_Bool t_entity_has_motor(const Entity *e)
{
  return (_Bool) t_entity_get_property(e, PROPERTY_MOTOR);
}

enum TRetCode t_entity_motor_drive(Entity *e, float direction, float dt)
{
  PropMotile *prop_motile;
  PropMotor *prop_motor;
  float speed;
  Vector2 v1, v2;
  if (!e) return TAMAGO_NULL_ARG; 
  prop_motile = (PropMotile *) t_entity_get_property(e, PROPERTY_MOTILE);
  if (!prop_motile) return TAMAGO_NOT_FOUND;

  prop_motor = (PropMotor *) t_entity_get_property(e, PROPERTY_MOTOR);
  if (!prop_motor) return TAMAGO_NOT_FOUND;

  speed = prop_motor->accel * dt;

  v1 = t_entity_get_xy_velocity(e);
  v2 = (Vector2){speed * cos(direction), speed * sin(direction)};
  v2 = (Vector2){v1.x + v2.x, v1.y + v2.y};
  speed = sqrt(v2.x * v2.x + v2.y * v2.y);
  direction = atan2(v2.y, v2.x);

  if (speed > prop_motor->max_speed) {
    speed = prop_motor->max_speed;
  }

  prop_motile->speed = speed;
  prop_motile->direction = direction;
  
  return TAMAGO_OK;
}

enum TRetCode t_entity_motor_stop(Entity *e, float dt)
{
  PropMotile *prop_motile;
  PropMotor *prop_motor;
  float speed;
  if (!e) return TAMAGO_NULL_ARG; 
  prop_motile = (PropMotile *) t_entity_get_property(e, PROPERTY_MOTILE);
  if (!prop_motile) return TAMAGO_NOT_FOUND;

  prop_motor = (PropMotor *) t_entity_get_property(e, PROPERTY_MOTOR);
  if (!prop_motor) return TAMAGO_NOT_FOUND;

  speed = prop_motor->decel * dt;
  prop_motile->speed -= speed;

  if (prop_motile->speed < 0) {
    prop_motile->speed = 0;
  }

  return TAMAGO_OK;
}

enum TRetCode t_entity_motor_set_max_speed(Entity *e, float max_speed)
{
  PropMotor *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = (PropMotor *) t_entity_get_property(e, PROPERTY_MOTOR);
  if (!prop) return TAMAGO_NOT_FOUND;
  prop->max_speed = max_speed;
  return TAMAGO_OK;
}

enum TRetCode t_entity_motor_set_accel(Entity *e, float accel)
{
  PropMotor *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = (PropMotor *) t_entity_get_property(e, PROPERTY_MOTOR);
  if (!prop) return TAMAGO_NOT_FOUND;
  prop->accel = accel;
  return TAMAGO_OK;
}

enum TRetCode t_entity_motor_set_decel(Entity *e, float decel)
{
  PropMotor *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = (PropMotor *) t_entity_get_property(e, PROPERTY_MOTOR);
  if (!prop) return TAMAGO_NOT_FOUND;
  prop->decel = decel;
  return TAMAGO_OK;
}

// Physics
enum TRetCode t_entity_grant_physics_rec(Entity *e, Vector2 origin,
                                         float width, float height)
{
  Property *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = t_entity_get_property(e, PROPERTY_PHYSICS);
  if (prop && prop->common.type == PROPERTY_PHYSICS) {
    return TAMAGO_OK;
  }
  prop = malloc(sizeof(PropPhysics));
  prop->common.type = PROPERTY_PHYSICS;
  prop->physics.blocks_light = true;
  prop->physics.is_solid = true;
  prop->physics.collider.common.type = COLLIDER_REC;
  prop->physics.collider.rec.c.origin = origin;
  prop->physics.collider.rec.width = width;
  prop->physics.collider.rec.height = height;
  t_entity_set_property(e, prop);
  return TAMAGO_OK;
}

enum TRetCode t_entity_grant_physics_circ(Entity *e, Vector2 origin,
                                                 float radius)
{
  Property *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = t_entity_get_property(e, PROPERTY_PHYSICS);
  if (prop && prop->common.type == PROPERTY_PHYSICS) {
    return TAMAGO_OK;
  }
  prop = malloc(sizeof(PropPhysics));
  prop->common.type = PROPERTY_PHYSICS;
  prop->physics.blocks_light = true;
  prop->physics.is_solid = true;
  prop->physics.collider.common.type = COLLIDER_REC;
  prop->physics.collider.rec.c.origin = origin;
  prop->physics.collider.circ.radius = radius;
  t_entity_set_property(e, prop);
  return TAMAGO_OK;
}

enum TRetCode t_entity_physics_set_collider_rec(Entity *e, Vector2 origin,
                                                float width, float height);
enum TRetCode t_entity_physics_set_collider_circ(Entity *e, Vector2 origin,
                                                 float radius);

_Bool t_entity_check_collision(const Entity *e1, const Entity *e2)
{
  Property *p1, *p2;
  if (!e1 || !e2) return false;
  p1 = t_entity_get_property(e1, PROPERTY_PHYSICS);
  p2 = t_entity_get_property(e2, PROPERTY_PHYSICS);
  if (!p1 || !p2) return false;
  if (p1->physics.collider.common.type == COLLIDER_REC) {
    if (p2->physics.collider.common.type == COLLIDER_REC) {
      
    } else if (p2->physics.collider.common.type == COLLIDER_CIRC) {
      
    } else if (p2->physics.collider.common.type == COLLIDER_POINT) {
      
    }
  } else if (p1->physics.collider.common.type == COLLIDER_CIRC) {
    if (p2->physics.collider.common.type == COLLIDER_REC) {
      
    } else if (p2->physics.collider.common.type == COLLIDER_CIRC) {
      
    } else if (p2->physics.collider.common.type == COLLIDER_POINT) {
      
    }
  } else if (p1->physics.collider.common.type == COLLIDER_POINT) {
    if (p2->physics.collider.common.type == COLLIDER_REC) {
      
    } else if (p2->physics.collider.common.type == COLLIDER_CIRC) {
      
    } else if (p2->physics.collider.common.type == COLLIDER_POINT) {
      
    }
  } else {
    return TAMAGO_INVALID;
  }
}
_Bool t_entity_check_collision_rec(const Entity *e, Rectangle r);
_Bool t_entity_check_collision_circ(const Entity *e, Vector2 pos, float radius);

// Facing
enum TRetCode t_entity_grant_facing(Entity *e)
{
  Property *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = t_entity_get_property(e, PROPERTY_FACING);
  if (prop && prop->common.type == PROPERTY_FACING) {
    return TAMAGO_OK;
  }
  prop = malloc(sizeof(PropFacing));
  prop->common.type = PROPERTY_FACING;
  prop->facing.facing = 0.0f;
  t_entity_set_property(e, prop);
  return TAMAGO_OK;
}

_Bool t_entity_has_facing(const Entity *e)
{
  return (_Bool) t_entity_get_property(e, PROPERTY_FACING);
}

enum TRetCode t_entity_set_facing(Entity *e, float facing)
{
  PropFacing *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = (PropFacing *)t_entity_get_property(e, PROPERTY_FACING);
  if (!prop || prop->common.type != PROPERTY_FACING) return TAMAGO_NOT_FOUND;
  facing = fmod(facing, 2*PI);
  if (facing < 0) facing = 2*PI + facing;
  prop->facing = facing;
  return TAMAGO_OK;
}

float t_entity_get_facing_rads(const Entity *e)
{
  PropFacing *prop;
  if (!e) return 0.0f;
  prop = (PropFacing *)t_entity_get_property(e, PROPERTY_FACING);
  if (!prop || prop->common.type != PROPERTY_FACING) return 0.0f;
  return prop->facing;
}

float t_entity_get_facing_degrees(const Entity *e)
{
  return 90 - (t_entity_get_facing_rads(e) * 180 / PI);
}

// funny behaviour I noticed and left in: if rps is negative, entity will turn
// away from the target and wobble a bit
enum TRetCode t_entity_turn_towards(Entity *e, Vector2 target,
                                    float rps, float dt)
{
  float my_dir, target_dir, diff;
  char *debug_buf;
  if (!e) return TAMAGO_NULL_ARG;
  my_dir = t_entity_get_facing(e);

  // Parametrize target direction in terms of current direction
  target_dir = atan2(-(target.y - e->pos.y), (target.x - e->pos.x));
  if (target_dir < 0) target_dir += 2*PI;
  diff = target_dir - my_dir;

  // turn "rotations" per second into "rads" per second! tee-hee
  rps *= 2*PI;

  if (fabs(diff) < fabs(rps * dt)) {
    t_entity_set_facing(e, my_dir + diff);
  } else {
    if ((diff < 0 && -PI < diff)||(diff > 0 && PI < diff)) {
      rps = -rps;
    }
    t_entity_set_facing(e, my_dir + rps * dt);
  }

  if(IsKeyDown(KEY_P) || IsKeyPressed(KEY_O)) {
    debug_buf = malloc(64);
    snprintf(debug_buf, 64, "Entity:\t%.1f\t\tTarget:\t%.1f\n", my_dir, target_dir);
    tdebug_pin_cstr(0, debug_buf);
    snprintf(debug_buf, 64, "Diff: %.1f\t\tNew facing: %.1f\n", diff, my_dir + rps * dt);
    tdebug_pin_cstr(1, debug_buf);
    free(debug_buf);
  }

  return TAMAGO_OK;
}

// Vision
enum TRetCode t_entity_grant_vision(Entity *e)
{
  Property *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = t_entity_get_property(e, PROPERTY_VISION);
  if (prop && prop->common.type == PROPERTY_VISION) {
    return TAMAGO_OK;
  }
  prop = t_entity_get_property(e, PROPERTY_FACING);
  if (!prop || prop->common.type != PROPERTY_FACING) t_entity_grant_facing(e);
  prop = malloc(sizeof(PropVision));
  prop->vision.common.type = PROPERTY_VISION;
  prop->vision.fov = PI;
  t_entity_set_property(e, prop);
  return TAMAGO_OK;
}

// TODO: vision functions
enum TRetCode t_entity_set_fov(Entity *e, float fov);
float t_entity_get_fov(const Entity *e);
_Bool t_entity_can_see(const Entity *e, const Entity *target, Scene *scene);

enum TRetCode t_entity_set_fov(Entity *e, float fov)
{
  PropVision *prop;
  if (!e) return TAMAGO_NULL_ARG;
  prop = (PropVision *) t_entity_get_property(e, PROPERTY_VISION);
  if (!prop) return TAMAGO_NOT_FOUND;
  prop->fov = fov;
  return TAMAGO_OK;
}

float t_entity_get_fov(const Entity *e)
{
  PropVision *prop;
  if (!e) return 0.0f;
  prop = (PropVision *) t_entity_get_property(e, PROPERTY_VISION);
  if (!prop) return 0.0f;
  return prop->fov;
}

//TODO: t_entity_can_see
_Bool t_entity_can_see(const Entity *e, const Entity *target, Scene *scene);

// Internal
enum TRetCode t_entity_set_property(Entity *e, Property *p)
{
  if (!e || !p) return TAMAGO_NULL_ARG;
  if (!e->props) {
    e->props = t_property_list_create();
  } else if (t_property_list_contains(e->props, p->common.type)) {
    return t_property_list_replace(e->props, p);
  }
  return t_property_list_store(e->props, p);
}

Property *t_entity_get_property(const Entity *e, const enum PropertyType key)
{
  if (!e || !e->props) return NULL;
  return t_property_list_retrieve(e->props, key);
}

enum TRetCode t_entity_copy_property(Entity *dest, const Entity *src,
                                     const enum PropertyType key)
{
  void *copied_entry;
  if (!dest || !src || !src->props) return TAMAGO_NULL_ARG;
  copied_entry = t_property_list_retrieve(src->props, key);
  if (!copied_entry) return TAMAGO_NOT_FOUND;
  t_entity_set_property(dest, copied_entry);
  return TAMAGO_OK;
}

enum TRetCode t_entity_copy_all_properties(Entity *dest, const Entity *src)
{
  uint32_t i;
  enum TRetCode ret = TAMAGO_OK;
  if (!dest || !src || !src->props) return TAMAGO_NULL_ARG;
  for (i = 0; i < src->props->qty; i++) {
    ret |= t_entity_set_property(dest, src->props->entry[i]);
  }
  if (ret != TAMAGO_OK) return TAMAGO_ERR;
  else return ret;
}

enum TRetCode t_entity_destroy(Entity *e)
{
  if (e == NULL) return TAMAGO_ERR;
  if (e->props) t_property_list_destroy(e->props);
  free(e);
  return TAMAGO_OK;
}

PropertyList *t_property_list_create(void)
{
  static const uint32_t initial_size = 4;
  PropertyList *pl = malloc(sizeof(*pl));
  pl->entry = malloc(sizeof(*pl->entry) * initial_size);
  pl->mlen = initial_size;
  pl->qty = 0;
  return pl;
}

enum TRetCode t_property_list_store(PropertyList *pl, Property *p)
{
  if (!pl || !p) return TAMAGO_NULL_ARG;
  if (pl->mlen < pl->qty) return TAMAGO_INVALID;
  if (t_property_list_contains(pl, p->common.type)) return TAMAGO_OVERWRITE;
  if (pl->qty + 1 > pl->mlen) {
    enum TRetCode ret = t_property_list_expand(pl, 4);
    if (ret != TAMAGO_OK) return ret;
  }
  pl->entry[pl->qty] = p;
  pl->qty++;
  return TAMAGO_OK;
}

enum TRetCode t_property_list_replace(PropertyList *pl, Property *src)
{
  uint32_t i;
  if (!pl || !src) return TAMAGO_NULL_ARG;
  if (pl->mlen < pl->qty) return TAMAGO_INVALID;
  for (i = 0; i < pl->qty; i++) {
    if (pl->entry[i]->common.type == src->common.type) {
      free(pl->entry[i]);
      pl->entry[i] = src;
      return TAMAGO_OK;
    }
  }
  return TAMAGO_NOT_FOUND;
}

_Bool t_property_list_contains(const PropertyList *pl, const enum PropertyType key)
{
  uint32_t i;
  if (!pl) return TAMAGO_NULL_ARG;
  if (pl->mlen < pl->qty) return TAMAGO_INVALID;
  for (i = 0; i < pl->qty; i++) {
    if (pl->entry[i]->common.type == key) {
      return true;
    }
  }
  return false;
}

void *t_property_list_retrieve(const PropertyList *pl, const enum PropertyType key)
{
  uint32_t i;
  if (!pl) return NULL;
  if (pl->mlen < pl->qty) return NULL;
  for (i = 0; i < pl->qty; i++) {
    if (pl->entry[i]->common.type == key) return pl->entry[i];
  }
  return NULL;
}

enum TRetCode t_property_list_alloc(PropertyList *pl, uint32_t min)
{
  if (!pl) return TAMAGO_NULL_ARG;
  if (pl->mlen >= min) return TAMAGO_OK;
  return t_property_list_expand(pl, min - pl->mlen);
}

enum TRetCode t_property_list_expand(PropertyList *pl, uint32_t amount)
{
  Property **new_entry = realloc(pl->entry, sizeof(*pl->entry) * (pl->mlen + amount));
  if (new_entry) {
    pl->entry = new_entry;
    pl->mlen += amount;
    return TAMAGO_OK;
  } else {
    return TAMAGO_ALLOC_FAIL;
  }
}

enum TRetCode t_property_list_destroy(PropertyList *pl)
{
  uint32_t i;
  if (!pl) return TAMAGO_NULL_ARG;
  if (pl->entry) {
    for (i = 0; i < pl->qty; i++) {
      free(pl->entry[i]);
    }
    free(pl->entry);
  }
  free(pl);
  return TAMAGO_OK;
}

