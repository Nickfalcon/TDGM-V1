#include "TDGM/ApplicationLoop.h"
#include "raylib.h"
#include "TDGM/DisplayScaling.h"

void ApplicationLoop()
{
  // Update
  tdgm::display::UpdateScaling();
  UpdateApp();

  // Begin drawing
  BeginDrawing();
  ClearBackground(BLACK);

  tdgm::display::BeginScaling();

  // Game drawing
  RenderApp();

  // Finish scaling
  tdgm::display::EndScaling();
  EndDrawing();

}

void UpdateApp()
{
}

void RenderApp()
{
  DrawCircle(100, 100, 40, RED);
}
