#include "raylib.h"
#include "tamago.h"
#define SCENE_INTERNAL

#include <stdlib.h>

typedef struct Scene Scene;

#include "scene.h"
#include "entity.h"

#ifdef NODE_GRAPH
typedef struct NodeGraph NodeGraph;
typedef struct Node Node;

struct Scene {
  Texture2D bg;
  Rectangle *wall;
  NodeGraph *node_graph;
  Entity **entities;
};

struct NodeGraph {
  uint32_t qty;
  Node *entry;
};

struct Node {
  Vector2 coords;
  Node **connections;
};
#endif

#define FLOORS_INITIAL_QTY 32
#define ENTITIES_INITIAL_QTY 32

struct Scene {
  Texture2D bg;
  uint16_t floors_mlen;
  uint16_t floors_qty;
  uint16_t floors_iter;
  Rectangle *floors;
  uint16_t entities_mlen;
  uint16_t entities_qty;
  uint16_t entities_iter;
  Entity **entities;
};

static enum TRetCode t_scene_expand_floors_list(Scene *s);
static enum TRetCode t_scene_expand_entities_list(Scene *s);

Scene *t_scene_create(void)
{
  Scene *s = malloc(sizeof(*s)); 
  s->bg = (Texture2D){0};
  s->floors_mlen = FLOORS_INITIAL_QTY;
  s->floors_qty = 0;
  s->floors_iter = 0;
  s->floors = malloc(sizeof(*(s->floors)) * s->floors_mlen);
  s->entities_mlen = ENTITIES_INITIAL_QTY;
  s->entities_qty = 0;
  s->entities_iter = 0;
  s->entities = malloc(sizeof(*(s->entities)) * s->entities_mlen);
  return s;
}

enum TRetCode t_scene_destroy(Scene *s)
{
  if (!s) return TAMAGO_NULL_ARG;
  if (s->floors) free(s->floors);
  if (s->entities) free(s->entities);
  free(s);
  return TAMAGO_OK;
}

enum TRetCode t_scene_set_bg_texture(Scene *s, Texture2D bg)
{
  if (!s) return TAMAGO_NULL_ARG;
  s->bg = bg;
  return TAMAGO_OK;
}

const Texture2D t_scene_get_bg_texture(const Scene *s)
{
  if (!s) return (Texture2D){0};
  return s->bg;
}

void t_scene_draw_bg(const Scene *s)
{
  DrawTexturePro(s->bg, (Rectangle){0, 0, 1e6, 1e6},
                 (Rectangle){-1e6, -1e6, 1e6, 1e6}, (Vector2){0}, 0.0f, WHITE);
}

// Entities
enum TRetCode t_scene_add_entity(Scene *s, Entity *e)
{
  if (!s || !e) return TAMAGO_NULL_ARG;
  if (s->entities_qty + 1 >= s->entities_mlen) t_scene_expand_entities_list(s);
  s->entities[s->entities_qty] = e;
  s->entities_qty++;
  return TAMAGO_OK;
}

enum TRetCode t_scene_remove_entity(Scene *s, const Entity *e)
{
  uint16_t i;
  if (!s || !e) return TAMAGO_NULL_ARG;
  for(i = 0; i < s->entities_qty; i++) {
    if (t_entity_get_id(s->entities[i]) == t_entity_get_id(e)) {
      
    }
  }
  return TAMAGO_NOT_FOUND;
}

Entity *t_scene_next_entity(Scene *s)
{
  if (!s) return NULL;  
  if (s->entities_iter >= s->entities_qty) return NULL;
  return s->entities[s->entities_iter++];
}

Entity *t_scene_next_entity_filter(Scene *s, _Bool (*func_filter)(const Entity* e))
{
  if (!s || !func_filter) return NULL;
  if (s->entities_iter >= s->entities_qty) return NULL;
  while (s->entities_iter < s->entities_qty) {
    if (func_filter(s->entities[s->entities_iter++])) {
      return s->entities[s->entities_iter - 1];
    }
  }
  return NULL;
}

enum TRetCode t_scene_reset_entity_iter(Scene *s)
{
  if (!s) return TAMAGO_NULL_ARG;
  s->entities_iter = 0;
  return TAMAGO_OK;
}

// Floors
enum TRetCode t_scene_add_rect(Scene *s, Rectangle r)
{
  if (!s) return TAMAGO_NULL_ARG;
  if (s->floors_qty + 1 > s->floors_mlen) t_scene_expand_floors_list(s);
  s->floors[s->floors_qty++] = r;
  return TAMAGO_OK;
}

const Rectangle *t_scene_get_rects(Scene *s)
{
  if (!s) return NULL;
  return s->floors;
}

const uint16_t t_scene_get_rects_qty(Scene *s)
{
  if (!s) return 0;
  return s->floors_qty;
}

static enum TRetCode t_scene_expand_floors_list(Scene *s)
{
  Rectangle *new_floors;
  if (!s) return TAMAGO_NULL_ARG;
  new_floors = realloc(s->floors, sizeof(*s->floors) * s->floors_mlen * 2);
  if (!new_floors) return TAMAGO_ALLOC_FAIL;
  s->floors = new_floors;
  s->floors_mlen *= 2;
  return TAMAGO_OK;
}

static enum TRetCode t_scene_expand_entities_list(Scene *s)
{
  Entity **new_entities;
  if (!s) return TAMAGO_NULL_ARG;
  new_entities = realloc(s->entities, sizeof(*s->entities) * s->entities_mlen * 2);
  if (!new_entities) return TAMAGO_ALLOC_FAIL;
  s->entities = new_entities;
  s->entities_mlen *= 2;
  return TAMAGO_OK;
}
