#include "DisplayScaling.h"
#include "raylib.h"

static RenderTexture2D displayRenderTexture;

static tdgm::display::DisplayScalingModes currentDisplayScalingMode;

void tdgm::display::SetDisplayScalingMode(DisplayScalingModes disSM)
{
    currentDisplayScalingMode = disSM;
    tdgm::display::UpdateScalingWhenReSized(true);
}

tdgm::display::DisplayScalingModes tdgm::display::GetDisplayScalingMode()
{
    return currentDisplayScalingMode;
}

void tdgm::display::UpdateScalingWhenReSized(bool forceUpdate = false)
{
    if (IsWindowResized() || forceUpdate) // Only update when resized to optimize performance
    {
        UnloadRenderTexture(displayRenderTexture);

        switch (currentDisplayScalingMode)
        {
            case tdgm::display::DisplayScalingModes::DIRECT_RENDERING:
            break;

            case tdgm::display::DisplayScalingModes::FILL_AND_CROP:
            displayRenderTexture = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());
            break;

            case tdgm::display::DisplayScalingModes::FIT_ASPECT_RATIO:
            displayRenderTexture = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());
            break;

            case tdgm::display::DisplayScalingModes::INTEGER_SCALING:
            displayRenderTexture = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());
            break;

            case tdgm::display::DisplayScalingModes::STRETCH_TO_FILL:
            displayRenderTexture = LoadRenderTexture(GetScreenWidth(), GetScreenHeight());
            break;
        }
    }
    else
    {
        return;
    }
}