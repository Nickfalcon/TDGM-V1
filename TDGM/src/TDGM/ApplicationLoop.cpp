#include "TDGM/ApplicationLoop.h"
#include "raylib.h"
#include "TDGM/DisplayScaling.h"

void ApplicationLoop()
{
  // Update
  tdgm::display::UpdateScaling();
  BeginDrawing();
  tdgm::display::BeginScaling();

  // Draw
  ClearBackground(BLACK);
  DrawCircle(100, 100, 20, RED);


  tdgm::display::RenderScaling();
  EndDrawing();

}