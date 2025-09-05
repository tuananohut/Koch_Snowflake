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

  BeginDrawing();

  ClearBackground(BLACK);
  
  koch_snowflake(center.x - L/2, center.y + h/2, center.x + L/2, center.y + h/2);
  koch_snowflake(center.x + L/2, center.y + h/2, center.x, center.y - h/2);
  koch_snowflake(center.x, center.y - h/2, center.x - L/2, center.y + h/2);
  
  EndDrawing(); 
} 
