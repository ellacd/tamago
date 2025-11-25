#ifndef SCENE_H
#define SCENE_H

#include "tamago.h"
#include "raylib.h"

#ifndef SCENE_INTERNAL
typedef void Scene;
#endif

#include "entity.h"

Scene *t_scene_create(void);
enum TRetCode t_scene_destroy(Scene *s);
enum TRetCode t_scene_set_bg_texture(Scene *s, Texture2D bg);
const Texture2D t_scene_get_bg_texture(const Scene *s);
void t_scene_draw_bg(const Scene *s);

// Entities inside
enum TRetCode t_scene_add_entity(Scene *s, Entity *e);
enum TRetCode t_scene_remove_entity(Scene *s, const Entity *e);
Entity *t_scene_next_entity(Scene *s);
Entity *t_scene_next_entity_filter(Scene *s, _Bool (*func_filter)(const Entity* e));
enum TRetCode t_scene_reset_entity_iter(Scene *s);

// Level geometry
//   In the future, it would be nice if this searched over a BSP or something,
//   instead of iterating over all geometry.
enum TRetCode t_scene_add_rect(Scene *s, Rectangle r);
const Rectangle *t_scene_get_rects(Scene *s);
const uint16_t t_scene_get_rects_qty(Scene *s);

#endif
