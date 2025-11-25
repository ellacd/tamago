#include <stdint.h>
#include <math.h>

#include "raylib.h"
#include "raymath.h"
#include "rlgl.h"

#include "nori_str.h"

#include "entity.h"
#include "scene.h"
#include "tamago.h"

#define EXE_NAME "tamago"
#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 1000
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
  _Bool player_control_permitted = true;
  Scene *scene;
  NString *debug_str;
  _Bool debug_mode;
  RenderTexture fov_mask;
  RenderTexture light_mask;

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

  tdebug_init();
  debug_str = nstr_from_static("");
#ifndef NDEBUG
  debug_mode = true;
#else
  debug_mode = false;
#endif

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
  t_entity_set_fov(player, 160);
  t_entity_grant_motor_with(player, 300.0f, 2400.0f, 2400.0f);
  texture_player = LoadTexture(ASSET_TEXTURE "guy.png");
  t_entity_grant_render_texture(player, texture_player,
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
    t_entity_grant_render_texture(enemy, texture_enemy,
                               (Vector2){texture_enemy.width/2.0,
                                         texture_enemy.height/2.0},
                               1.0, PURPLE);
    t_scene_add_entity(scene, enemy);
  }

  // {
  //   Entity *wall = t_entity_create("Wall");
  //   t_entity_set_coords(wall, (Vector2){-200, -200});
  //   t_entity_grant_physics(wall);
  //   t_entity_grant_render_rect(wall, (Rectangle){0, 0, 200, 100}, BLACK);
  //   t_scene_add_entity(scene, wall);
  // }

  texture_shoggoth = LoadTexture(ASSET_TEXTURE "shoggoth_1.png");
  texture_light = LoadTexture(ASSET_TEXTURE "light.png");

  texture_floor = LoadTexture(ASSET_TEXTURE "stones.png");
  SetTextureWrap(texture_floor, TEXTURE_WRAP_REPEAT);
  t_scene_set_bg_texture(scene, texture_floor);

  texture_door = LoadTexture(ASSET_TEXTURE "door.png");

  fov_mask = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());
  // May need to derive from scene total width/height?
  light_mask = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());
  
  // Load permanent game assets
  Font font = LoadFont("assets/fonts/JimNightshade.otf");
  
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

    mouse_pos = GetMousePosition();
    mouse_pos = GetScreenToWorld2D(mouse_pos, camera);
    if (player_control_permitted) {
      t_entity_turn_towards(player, mouse_pos, 1.0f, dt);
    }

    if (player_dxy.x != 0 || player_dxy.y != 0) {
      t_entity_motor_drive(player, atan2(-player_dxy.y, player_dxy.x), dt);
    } else {
      t_entity_motor_stop(player, dt);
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
        t_entity_update(e, dt);
      }
      t_scene_reset_entity_iter(scene);
    }

    // camera.target = t_entity_get_coords(player);
    if (player_control_permitted) {
      Vector2 pos = t_entity_get_coords(player);    
      camera.target = (Vector2){(3*pos.x + mouse_pos.x)/4, (3*pos.y + mouse_pos.y)/4};
    } else {
      camera.target = t_entity_get_coords(player);
    }
    camera.offset = (Vector2){WINDOW_WIDTH/2.0f, WINDOW_HEIGHT/2.0f};

    
    // Prepare masks
    {
    Vector2 player_screen_pos = GetWorldToScreen2D(t_entity_get_pos(player), camera);

    BeginTextureMode(fov_mask);

      ClearBackground(BLACK);

      rlSetBlendFactors(RL_SRC_ALPHA, RL_SRC_ALPHA, RL_MIN);
      // rlSetBlendFactorsSeparate(RL_ZERO, RL_ZERO, RL_ONE, RL_ONE, RL_MIN, RL_MIN);
      rlSetBlendMode(RL_BLEND_CUSTOM);

      DrawCircleV(player_screen_pos, 128*camera_zoom_levels[current_zoom_level], BLANK);
      DrawRectanglePro((Rectangle){
                       player_screen_pos.x, player_screen_pos.y,
                       fov_mask.texture.width*4, fov_mask.texture.width*4},
                       (Vector2){0, 0},
                       t_entity_get_facing_degrees(player) + 
                         270 - (180 - t_entity_get_fov(player))/2,
                       BLANK);
      DrawRectanglePro((Rectangle){
                       player_screen_pos.x, player_screen_pos.y,
                       fov_mask.texture.width*4, fov_mask.texture.width*4},
                       (Vector2){0, 0},
                       t_entity_get_facing_degrees(player) + 
                         180 + (180 - t_entity_get_fov(player))/2,
                       BLANK);

      rlDrawRenderBatchActive();

      rlSetBlendMode(BLEND_ALPHA);

    EndTextureMode();
    }

    // Draw
    BeginDrawing();

      ClearBackground(BLACK);

      BeginMode2D(camera);

        t_scene_draw_bg(scene);

        {
          Entity *e;
          while ((e = t_scene_next_entity(scene))) {
            t_entity_draw(e);
          }
          t_scene_reset_entity_iter(scene);
        }

      EndMode2D();

      // Draw masks
      DrawTexturePro(fov_mask.texture,
                  (Rectangle) {fov_mask.texture.width, 0, -fov_mask.texture.width, fov_mask.texture.height},
                  (Rectangle) {GetScreenWidth()/2.0,
                    GetScreenHeight()/2.0,
                    GetScreenWidth(),
                    GetScreenHeight()},
                  (Vector2){fov_mask.texture.width/2.0, fov_mask.texture.height/2.0},
                  180.0,
                  WHITE);

      BeginMode2D(camera);
        // "Mouse Cursor"
        DrawCircle(mouse_pos.x, mouse_pos.y, 4, color_cursor);

        // Facing indicator
        {
          Vector2 indicator_start, indicator_end;
          Vector2 pos = t_entity_get_coords(player);
          indicator_start = (Vector2){pos.x + 300 * cos(t_entity_get_facing(player)),
                                      pos.y + 300 * -sin(t_entity_get_facing(player))};
          indicator_end = (Vector2){pos.x + 150 * cos(t_entity_get_facing(player)),
                                    pos.y + 150 * -sin(t_entity_get_facing(player))};

          DrawLineV(indicator_start, indicator_end, color_facing_indicator);
        }

      EndMode2D();

      if (debug_mode) {
        tdebug_assign_contents(debug_str);
        DrawText(nstr_data(debug_str), 0, 0, 20.0f, WHITE);
      }
    
    EndDrawing();
  }

  // Cleanup & close.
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

  nstr_destroy(debug_str);
  tdebug_cleanup();
  
  CloseWindow();
}
