#include "TDGM/DisplayScaling.h"
#include "raylib.h"

static RenderTexture2D displayRenderTexture;
static tdgm::display::ScalingResolution scalingResolution = {1, 1};
static tdgm::display::DisplayScalingModes currentDisplayScalingMode;

void tdgm::display::SetDisplayScalingMode(DisplayScalingModes disSM)
{
    if (currentDisplayScalingMode == disSM)
    {
        return;
    }

    if (displayRenderTexture.id != 0)
    {
        UnloadRenderTexture(displayRenderTexture);
    }

    if (disSM == DisplayScalingModes::DIRECT_RENDERING)
    {
        currentDisplayScalingMode = disSM;
        tdgm::display::UpdateScaling(true);
        return;
    }
    
    displayRenderTexture = LoadRenderTexture(scalingResolution.width, scalingResolution.height);
    currentDisplayScalingMode = disSM;
    tdgm::display::UpdateScaling(true);
}

tdgm::display::DisplayScalingModes tdgm::display::GetDisplayScalingMode()
{
    return currentDisplayScalingMode;
}

void tdgm::display::SetScalingResolution(int width, int height)
{
    scalingResolution.width = width;
    scalingResolution.height = height;

    if (displayRenderTexture.id != 0)
    {
        UnloadRenderTexture(displayRenderTexture);
        displayRenderTexture = LoadRenderTexture(scalingResolution.width, scalingResolution.height);
        UpdateScaling(true);
    }
}

tdgm::display::ScalingResolution tdgm::display::GetScalingResolution()
{
  return scalingResolution;
}

static Rectangle sourceRec = {};
static Rectangle destRec = {};

void tdgm::display::UpdateScaling(bool forceUpdate)
{
    if (IsWindowResized() || forceUpdate) // Only update when resized to optimize performance
    {
        sourceRec = {0, 0, static_cast<float>(displayRenderTexture.texture.width), -static_cast<float>(displayRenderTexture.texture.height)};
        switch (currentDisplayScalingMode)
        {
            case tdgm::display::DisplayScalingModes::DIRECT_RENDERING: // Renders directly to the window (the defult option)
            break;

            case tdgm::display::DisplayScalingModes::FILL_AND_CROP: // Fits the image while preserving aspect ratio
            
            break;

            case tdgm::display::DisplayScalingModes::FIT_ASPECT_RATIO: // Fills the window, cropping excess content
            
            break;

            case tdgm::display::DisplayScalingModes::INTEGER_SCALING: // Scales using whole-number multipliers
            
            break;

            case tdgm::display::DisplayScalingModes::STRETCH_TO_FILL: // Stretches the image to fill the window
            destRec = {0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
            break;
        }
    }
    else
    {
        return;
    }
}

void tdgm::display::BeginScaling()
{
    if (currentDisplayScalingMode == tdgm::display::DisplayScalingModes::DIRECT_RENDERING)
    {
        return;
    }
    
    BeginTextureMode(displayRenderTexture);
    ClearBackground(BLANK);
}

void tdgm::display::EndScaling()
{
    if (currentDisplayScalingMode == tdgm::display::DisplayScalingModes::DIRECT_RENDERING)
    {
        return;
    }

    EndTextureMode();
    DrawTexturePro(displayRenderTexture.texture, sourceRec, destRec, {0, 0}, 0.0f, WHITE);
}
