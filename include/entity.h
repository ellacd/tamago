#ifndef ENTITY_H
#define ENTITY_H

#include <stdint.h>
#include "raylib.h"
#include "tamago.h"

#ifndef ENTITY_INTERNAL
typedef void Property;
typedef void PropertyList;
typedef void Entity;
#endif

#include "scene.h"

enum PropertyType {
  PROPERTY_INVALID,
  PROPERTY_MOTILE,
  PROPERTY_MOTOR,
  PROPERTY_RENDER,
  PROPERTY_VISION,
  PROPERTY_FACING,
  PROPERTY_PHYSICS,
  PROPERTY_COUNT
};

enum ColliderType {
  COLLIDER_REC,
  COLLIDER_CIRC,
  COLLIDER_LINE,
  COLLIDER_POINT,
  COLLIDER_COUNT
};

enum RenderType {
  RENDER_TEXTURE,
  RENDER_RECT,
  RENDER_CIRC,
  RENDER_COUNT
};

// All entities
Entity *t_entity_create(const char *name);
Entity *t_entity_copy(const Entity *e);
enum TRetCode t_entity_destroy(Entity *e);
enum TRetCode t_entity_set_coords(Entity *e, Vector2 coords);
#define t_entity_get_pos(e) t_entity_get_coords((e))
Vector2 t_entity_get_coords(const Entity *e);
uint32_t t_entity_get_id(const Entity *e);
const char *t_entity_get_name(const Entity *e);
enum TRetCode t_entity_update(Entity *e, float dt);

// Motility (does not imply physics/collision)
enum TRetCode t_entity_grant_motile(Entity *e);
_Bool t_entity_is_motile(const Entity *e);
float t_entity_get_speed(const Entity *e);
float t_entity_get_move_direction(const Entity *e);
Vector2 t_entity_get_xy_velocity(const Entity *e);
enum TRetCode t_entity_set_speed(Entity *e, float speed);
enum TRetCode t_entity_set_move_direction(Entity *e, float direction);

// Motor (implies mobility, allows control)
_Bool t_entity_has_motor(const Entity *e);
enum TRetCode t_entity_grant_motor(Entity *e);
enum TRetCode t_entity_grant_motor_with(Entity *e, float max_speed,
                                        float accel, float decel);
enum TRetCode t_entity_motor_drive(Entity *e, float direction, float dt);
enum TRetCode t_entity_motor_stop(Entity *e, float dt);
enum TRetCode t_entity_motor_set_max_speed(Entity *e, float max_speed);
enum TRetCode t_entity_motor_set_accel(Entity *e, float accel);
enum TRetCode t_entity_motor_set_decel(Entity *e, float decel);

// Physics
enum TRetCode t_entity_grant_physics_rec(Entity *e, Vector2 origin, float width, float height);
enum TRetCode t_entity_grant_physics_circ(Entity *e, Vector2 origin, float radius);
enum TRetCode t_entity_physics_set_collider_rec(Entity *e, Vector2 origin,
                                                float width, float height);
enum TRetCode t_entity_physics_set_collider_circ(Entity *e, Vector2 origin,
                                                 float radius);
_Bool t_entity_check_collision(const Entity *e1, const Entity *e2);
_Bool t_entity_check_collision_rec(const Entity *e, Rectangle r);
_Bool t_entity_check_collision_circ(const Entity *e, Vector2 pos, float radius);

// Render(ability)
_Bool t_entity_has_render(const Entity *e);
enum TRetCode t_entity_grant_render_texture(Entity *e, Texture2D texture,
                                         Vector2 origin, float scale,
                                         Color tint);
enum TRetCode t_entity_grant_render_rect(Entity *e, Rectangle r, Color c);
enum TRetCode t_entity_grant_render_circ(Entity *e, float r, Color c);
enum TRetCode t_entity_set_texture(Entity *e, Texture2D texture);
enum TRetCode t_entity_set_texture_origin(Entity *e, Vector2 origin);
Texture2D t_entity_get_texture(const Entity *e);
Vector2 t_entity_get_texture_origin(const Entity *e);
enum TRetCode t_entity_draw(const Entity *e);

// Facing
_Bool t_entity_has_facing(const Entity *e);
enum TRetCode t_entity_grant_facing(Entity *e);
enum TRetCode t_entity_set_facing(Entity *e, float facing);
#define t_entity_get_facing(e) t_entity_get_facing_rads((e))
float t_entity_get_facing_rads(const Entity *e);
float t_entity_get_facing_degrees(const Entity *e);
enum TRetCode t_entity_turn_towards(Entity *e, Vector2 target,
                                    float rps, float dt);

// Vision (implies facing)
enum TRetCode t_entity_grant_vision(Entity *e);
enum TRetCode t_entity_set_fov(Entity *e, float fov);
float t_entity_get_fov(const Entity *e);
_Bool t_entity_can_see(const Entity *e, const Entity *target, Scene *scene);

// Player
#ifdef ENTITY_INTERNAL
enum TRetCode t_entity_set_property(Entity *e, Property *p);
Property *t_entity_get_property(const Entity *e, const enum PropertyType key);
enum TRetCode t_entity_copy_property(Entity *dest, const Entity *src,
                                     const enum PropertyType key);
enum TRetCode t_entity_copy_all_properties(Entity *dest, const Entity *src);

PropertyList *t_property_list_create(void);
enum TRetCode t_property_list_alloc(PropertyList *pl, uint32_t min);
enum TRetCode t_property_list_expand(PropertyList *pl, uint32_t amount);
enum TRetCode t_property_list_store(PropertyList *pl, Property *prop);
enum TRetCode t_property_list_replace(PropertyList *pl, Property *src);
_Bool t_property_list_contains(const PropertyList *pl, const enum PropertyType key);
void *t_property_list_retrieve(const PropertyList *pl, const enum PropertyType key);
enum TRetCode t_property_list_destroy(PropertyList *pl);
#endif

#endif
