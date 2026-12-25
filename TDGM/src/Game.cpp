#include "TDGM/ApplicationLoop.h"
#include "TDGM/Application.h"
#include "raylib.h"
#include "TDGM/DisplayScaling.h"
#include "rlImGui.h"
#include "imgui.h"

static void DrawSettingsWindow() // Another test function, can be removed
{
  ImGui::Begin("TDGM Settings");

  static int windowSize[2] = {GetScreenWidth(), GetScreenHeight()};
  if (IsWindowResized())
  {
    windowSize[0] = GetScreenWidth();
    windowSize[1] = GetScreenHeight();
  }

  ImGui::InputInt2("Window size", windowSize);
  if (ImGui::Button("Apply window size") && windowSize[0] > 0 && windowSize[1] > 0)
  {
    SetWindowSize(windowSize[0], windowSize[1]);
  }

  auto current = tdgm::display::GetScalingResolution();
  static int resolution[2] = {current.width, current.height};
  ImGui::InputInt2("Scaling size", resolution);
  if (ImGui::Button("Apply scaling size") && resolution[0] > 0 && resolution[1] > 0)
  {
    tdgm::display::SetScalingResolution(resolution[0], resolution[1]);
  }

  int mode = static_cast<int>(tdgm::display::GetDisplayScalingMode());
  if (ImGui::Combo("Mode", &mode, "Direct\0Fit\0Stretch\0Fill and crop\0Integer\0"))
  {
    tdgm::display::SetDisplayScalingMode(static_cast<tdgm::display::DisplayScalingMode>(mode));
  }

  int filter = static_cast<int>(tdgm::display::GetScalingFilter());
  if (ImGui::Combo("Filter", &filter, "Point\0Bilinear\0"))
  {
    tdgm::display::SetScalingFilter(static_cast<tdgm::display::ScalingFilter>(filter));
  }

   ImGui::Text("Window: %dx%d  FPS: %d", GetScreenWidth(), GetScreenHeight(), GetFPS());

  ImGui::End();
}

void UpdateApp()
{

}

void RenderApp()
{
  ClearBackground(GREEN);
  DrawRectangle(1, 1, 100, 100, BLUE);
  DrawCircle(100, 100, 40, RED);

  DrawCircleV(tdgm::display::GetScaledMousePosition(), 10, YELLOW);
}

void RenderOutOfScaling()
{
  // DemoWindow and DrawSettingsWindow can be deleted, just used as a test
  ImGui::ShowDemoWindow();
  DrawSettingsWindow();
}
