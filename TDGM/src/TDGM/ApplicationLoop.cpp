#include "TDGM/ApplicationLoop.h"
#include "TDGM/Application.h"
#include "raylib.h"
#include "TDGM/DisplayScaling.h"

void UpdateApp()
{
  tdgm::Application::Exit();
}

void RenderApp()
{
  ClearBackground(GREEN);
  DrawCircle(100, 100, 40, RED);
}
