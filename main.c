#include "raylib.h"
#include "raymath.h"

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 450; 

void UpdateDrawFrame(void); 

int main(void)
{
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Koch Snowflake");

#if defined(PLATFORM_WEB)
  emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
#else
  SetTargetFPS(60);
  while (!WindowShouldClose())
    {
      UpdateDrawFrame(); 
    }
#endif

  CloseWindow();

  return 0; 
}

void koch_snowflake(float startPosX, float startPosY, float endPosX, float endPosY)
{
  Vector2 startPos = { startPosX, startPosY };
  Vector2 endPos = { endPosX, endPosY };
  Vector2 difference = Vector2Subtract(endPos, startPos);

  if (Vector2Distance(startPos, endPos) < 5)
    {
      DrawLine(startPos.x, startPos.y, endPos.x, endPos.y, BLUE);
      return;
    }

  Vector2 three = { 3, 3 };
  
  Vector2 a = Vector2Divide(difference, three);
  
  Vector2 p = Vector2Add(startPos, a);
  Vector2 q = Vector2Add(startPos, Vector2Scale(Vector2Divide(difference, three), 2)); 

  Vector2 pq = Vector2Subtract(q, p); 
  Vector2 rotated = Vector2Rotate(pq, 60 * DEG2RAD);
  Vector2 r = Vector2Add(p, rotated);

  koch_snowflake(startPos.x, startPos.y, p.x, p.y);
  koch_snowflake(p.x, p.y, r.x, r.y);
  koch_snowflake(r.x, r.y, q.x, q.y);
  koch_snowflake(q.x, q.y, endPos.x, endPos.y);
} 

void UpdateDrawFrame(void)
{
  Vector2 center = { SCREEN_WIDTH/2.f, SCREEN_HEIGHT/2.f };
  float L = 300.f; 
  float h = (sqrtf(3) / 2.f) * L;

  static Camera2D camera = { 0 };
  camera.target = (Vector2){ center.x + 20.0f, center.y + 20.0f };
  camera.offset = (Vector2){ center.x , center.y };
  camera.rotation = 0.0f;
  camera.zoom = 1.0f;


  if (camera.zoom == 0.0f) {
    camera.target = (Vector2){ 0, 0 }; // dünya merkezine bak
    camera.offset = (Vector2){ SCREEN_WIDTH/2.f, SCREEN_HEIGHT/2.f }; // ekran ortası
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
  }

  // Kamera hareket (ok tuşları)
  float moveSpeed = 10.0f / camera.zoom;
  if (IsKeyDown(KEY_RIGHT)) camera.target.x += moveSpeed;
  if (IsKeyDown(KEY_LEFT))  camera.target.x -= moveSpeed;
  if (IsKeyDown(KEY_DOWN))  camera.target.y += moveSpeed;
  if (IsKeyDown(KEY_UP))    camera.target.y -= moveSpeed;
  
  camera.target = (Vector2){ center.x + 20, center.y + 20 };

  camera.zoom = expf(logf(camera.zoom) + ((float)GetMouseWheelMove() * 0.1f));
  if (camera.zoom > 10.0f) camera.zoom = 10.0f;
  else if (camera.zoom < 0.1f) camera.zoom = 0.1f;
  
  if (IsKeyPressed(KEY_R))
    {
      camera.zoom = 1.0f;
    }
  
  BeginDrawing();

  ClearBackground(BLACK);

  BeginMode2D(camera); 
  
  koch_snowflake(center.x - L/2, center.y + h/2, center.x + L/2, center.y + h/2);
  koch_snowflake(center.x + L/2, center.y + h/2, center.x, center.y - h/2);
  koch_snowflake(center.x, center.y - h/2, center.x - L/2, center.y + h/2);

  EndMode2D(); 
  
  EndDrawing();
}
