#include "TDGM/ApplicationLoop.h"
#include "TDGM/Application.h"
#include "raylib.h"
#include "TDGM/DisplayScaling.h"
#include "rlImGui.h"
#include "imgui.h"

void UpdateApp()
{

}

void RenderApp()
{
  ClearBackground(GREEN);
  DrawRectangle(1, 1, 100, 100, BLUE);
  DrawCircle(100, 100, 40, RED);
}

void RenderOutOfScaling()
{
   ImGui::ShowDemoWindow();
}
