#include <stdint.h>
#include <stdlib.h>
#include "math.h"
#include "raylib.h"
#include <stdio.h>

#include "entity.h"
#include "scene.h"

#define EXE_NAME "tamago"
#define WINDOW_WIDTH 1000
#define WINDOW_HEIGHT 800
#define TARGET_FPS 60
#define ASSET_TEXTURE ASSETS_FOLDER "textures/"
#define ASSET_SOUND ASSETS_FOLDER "sounds/"
#define ASSETS_FOLDER "assets/"

// Macros
#define ARRAY_LENGTH(x) (sizeof((x))/sizeof((x)[0]))

static const Color color_cursor = {192, 255, 255, 192};
static const Color color_facing_indicator = color_cursor;

int main(void)
{
  uint32_t i;
  float dt;
  Entity *player;
  Texture2D texture_player;
  Texture2D texture_shoggoth;
  Texture2D texture_enemy;
  Texture2D texture_light;
  Texture2D texture_floor;
  Texture2D texture_door;
  char *debug_overlay;
  _Bool player_control_permitted = true;
  Scene *scene;

  static const float camera_zoom_levels[] = {1.0f, 0.8f, 0.5f, 1.2f};
  static uint32_t current_zoom_level = 0;

  Rectangle test_level_rects[] = {
    {-600, -600, 800, 400},
    {200, -600, 400, 800},
    {-600, -200, 400, 800},
    {-200, 200, 800, 400}
  };

  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, EXE_NAME);
  SetTargetFPS(TARGET_FPS);
  HideCursor();

  // Initialize the test scene
  scene = t_scene_create();
  for (i = 0; i < ARRAY_LENGTH(test_level_rects); i++) {
    t_scene_add_rect(scene, test_level_rects[i]);
  }
  
  // Make the funny temporary programmer sprites
  player = t_entity_create("Player");
  t_entity_set_coords(player, (Vector2){-400, -400});
  t_entity_grant_motile(player);
  t_entity_grant_vision(player);
  t_entity_grant_motor_with(player, 300.0f, 2400.0f, 2400.0f);
  texture_player = LoadTexture(ASSET_TEXTURE "guy.png");
  t_entity_grant_render_with(player, texture_player,
                             (Vector2){texture_player.width/2.0,
                                       texture_player.height/2.0},
                             1.0f, WHITE);


  t_scene_add_entity(scene, player);

  {
    Entity *enemy = t_entity_create("Cultist");
    t_entity_set_coords(enemy, (Vector2){400, -400});
    t_entity_grant_motor_with(enemy, 280.0f, 2000.0f, 2000.0f);
    t_entity_grant_vision(enemy);
    t_entity_set_fov(enemy, PI/2);
    texture_enemy = LoadTexture(ASSET_TEXTURE "guy.png");
    t_entity_grant_render_with(enemy, texture_enemy,
                               (Vector2){texture_enemy.width/2.0,
                                         texture_enemy.height/2.0},
                               1.0, PURPLE);
    t_scene_add_entity(scene, enemy);
  }

  texture_shoggoth = LoadTexture(ASSET_TEXTURE "shoggoth_1.png");
  texture_light = LoadTexture(ASSET_TEXTURE "light.png");

  texture_floor = LoadTexture(ASSET_TEXTURE "stones.png");
  SetTextureWrap(texture_floor, TEXTURE_WRAP_REPEAT);
  t_scene_set_bg_texture(scene, texture_floor);

  texture_door = LoadTexture(ASSET_TEXTURE "door.png");
  
  // Load permanent game assets
  Font font = LoadFont("assets/fonts/JimNightshade.otf");
  debug_overlay = malloc(512);
  
  Camera2D camera = {0};
  camera.target = (Vector2){ 0, 0 };
  camera.offset = (Vector2){ WINDOW_WIDTH/2.0f, WINDOW_HEIGHT/2.0f };
  camera.rotation = 0.0f;
  camera.zoom = camera_zoom_levels[current_zoom_level];

  while (!WindowShouldClose()) {
    Vector2 player_dxy = {0};
    Vector2 mouse_pos;

    dt = GetFrameTime();

    // Input handling
    if (player_control_permitted) {
     if (IsKeyDown(KEY_W)) {
        player_dxy.y += 1.0f;
      }

      if (IsKeyDown(KEY_S)) {
        player_dxy.y += -1.0f;
      }

      if (IsKeyDown(KEY_A)) {
        player_dxy.x += -1.0f;
      }

      if (IsKeyDown(KEY_D)) {
        player_dxy.x += 1.0f;
      } 
    }

    if (player_dxy.x != 0 || player_dxy.y != 0) {
      t_entity_motor_drive(player, atan2(-player_dxy.y, player_dxy.x), dt);
    } else {
      t_entity_motor_stop(player, dt);
    }

    mouse_pos = GetMousePosition();
    mouse_pos = GetScreenToWorld2D(mouse_pos, camera);

    // Face player character towards mouse cursor
    if (player_control_permitted) {
      Vector2 pos = t_entity_get_coords(player);
      float facing = atan2(-(mouse_pos.y - pos.y), mouse_pos.x - pos.x);
      t_entity_set_facing(player, facing);
    }

    if (IsKeyPressed(KEY_Z)) {
      if (++current_zoom_level >= ARRAY_LENGTH(camera_zoom_levels)) {
        current_zoom_level = 0;
      }
      camera.zoom = camera_zoom_levels[current_zoom_level];
    }
    
    // Logic
    {
      Entity *e;
      while ((e = t_scene_next_entity(scene))) {
        t_entity_draw(e);
      }
      t_scene_reset_entity_iter(scene);
    }
    t_entity_update(player, dt);

    // camera.target = t_entity_get_coords(player);
    if (player_control_permitted) {
      Vector2 pos = t_entity_get_coords(player);    
      camera.target = (Vector2){(3*pos.x + mouse_pos.x)/4, (3*pos.y + mouse_pos.y)/4};
    } else {
      camera.target = t_entity_get_coords(player);
    }
    camera.offset = (Vector2){WINDOW_WIDTH/2.0f, WINDOW_HEIGHT/2.0f};

    // Debug
    Vector2 pos = t_entity_get_coords(player);
    snprintf(debug_overlay, 256,
             "Player pos: %.1f, %.1f\n"
             "Mouse pos: %.1f, %.1f\n"
             "arctan: %.2f\n"
             "Player facing (radians): %.2f\n"
             "Player facing (degrees): %.2f\n",
             pos.x,
             pos.y,
             mouse_pos.x,
             mouse_pos.y,
             atan2(pos.y - mouse_pos.y, mouse_pos.x - pos.x),
             t_entity_get_facing(player),
             t_entity_facing_to_clockwise_degrees(t_entity_get_facing(player))
    );
                                 
    
    // Draw
    BeginDrawing();

      ClearBackground(BLACK);

      BeginMode2D(camera);

        DrawRectangle(0, 0, 100, 100, RED);
        DrawRectangle(-100, -100, 100, 100, BLUE);
        DrawRectangle(-100, 0, 100, 100, YELLOW);
        DrawRectangle(0, -100, 100, 100, MAGENTA);

        {
          uint32_t qty;
          const Rectangle *rects;
          Texture2D bg;

          rects = t_scene_get_rects(scene);
          qty = t_scene_get_rects_qty(scene);
          bg = t_scene_get_bg_texture(scene);

          for (i = 0; i < qty; i++) {
            DrawTexturePro(bg,
                           rects[i],
                           rects[i],
                           (Vector2){0,0},
                           0,
                           WHITE);
          }
        }

        {
          Entity *e;
          while ((e = t_scene_next_entity(scene))) {
            t_entity_draw(e);
          }
          t_scene_reset_entity_iter(scene);
        }

        // "Mouse Cursor"
        DrawCircle(mouse_pos.x, mouse_pos.y, 4, color_cursor);

        // Facing indicator
        {
          Vector2 indicator_start, indicator_end;
        indicator_start = (Vector2){pos.x + 200 * cos(t_entity_get_facing(player)),
                                    pos.y + 200 * -sin(t_entity_get_facing(player))};
          indicator_end = (Vector2){pos.x + 150 * cos(t_entity_get_facing(player)),
                                    pos.y + 150 * -sin(t_entity_get_facing(player))};

          DrawLineV(indicator_start, indicator_end, color_facing_indicator);
        }

      EndMode2D();

      DrawText(debug_overlay, 0, 0, 20.0f, WHITE);
    
    EndDrawing();
  }

  // Cleanup & close.
  free(debug_overlay);

  {
    Entity *e;
    while ((e = t_scene_next_entity(scene))) t_entity_destroy(e);
    t_scene_reset_entity_iter(scene);
  }
  t_scene_destroy(scene);

  UnloadFont(font);

  UnloadTexture(texture_player);
  UnloadTexture(texture_shoggoth);
  UnloadTexture(texture_enemy);
  UnloadTexture(texture_light);
  UnloadTexture(texture_floor);
  UnloadTexture(texture_door);
  
  CloseWindow();
}
