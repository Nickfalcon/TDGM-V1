#include "TDGM/ApplicationLoop.h"
#include "raylib.h"

void ApplicationLoop()
{
  while (!WindowShouldClose())
  {
    BeginDrawing();
    ClearBackground(BLANK);
    EndDrawing();
  }
}