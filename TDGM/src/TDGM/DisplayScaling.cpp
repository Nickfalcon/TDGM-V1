#include <algorithm>
#include "TDGM/DisplayScaling.h"
#include "raylib.h"

static RenderTexture2D displayRenderTexture = {};
static tdgm::display::ScalingResolution scalingResolution = {1, 1};
static tdgm::display::DisplayScalingModes currentDisplayScalingMode = tdgm::display::DisplayScalingModes::DIRECT_RENDERING;
static tdgm::display::ScalingFilter currentScalingFilter = tdgm::display::ScalingFilter::POINT;


void tdgm::display::SetDisplayScalingMode(DisplayScalingModes disSM)
{
    if (currentDisplayScalingMode == disSM)
    {
        return;
    }

    if (disSM == DisplayScalingModes::DIRECT_RENDERING)
    {
        if (displayRenderTexture.id != 0)
        {
            UnloadRenderTexture(displayRenderTexture);
            displayRenderTexture = {};
        }

        currentDisplayScalingMode = disSM;
        return;
    }

    // Switching from direct to other scaling mode
    if (currentDisplayScalingMode == DisplayScalingModes::DIRECT_RENDERING)
    {
        displayRenderTexture = LoadRenderTexture(scalingResolution.width, scalingResolution.height);
        SetScalingFilter(currentScalingFilter);
    }

    // Update the scaling mode and recalculate scaling
    currentDisplayScalingMode = disSM;
    tdgm::display::UpdateScaling(true);
}

tdgm::display::DisplayScalingModes tdgm::display::GetDisplayScalingMode()
{
    return currentDisplayScalingMode;
}

void tdgm::display::SetScalingResolution(int width, int height)
{
    if (scalingResolution.width == width && scalingResolution.height == height)
    {
        return;
    }
    scalingResolution.width = width;
    scalingResolution.height = height;

    if (displayRenderTexture.id != 0)
    {
        UnloadRenderTexture(displayRenderTexture);
        displayRenderTexture = {};
        displayRenderTexture = LoadRenderTexture(scalingResolution.width, scalingResolution.height);
        SetScalingFilter(currentScalingFilter);
        UpdateScaling(true);
    }
}

tdgm::display::ScalingResolution tdgm::display::GetScalingResolution()
{
  return scalingResolution;
}

static Rectangle sourceRec = {};
static Rectangle destRec = {};

void tdgm::display::SetScalingFilter(ScalingFilter filter)
{
    currentScalingFilter = filter;

    if (displayRenderTexture.id == 0 )
    {
        return;
    }

    switch (filter)
    {
        case ScalingFilter::POINT:
            SetTextureFilter(displayRenderTexture.texture, TEXTURE_FILTER_POINT);
            break;
        
        case ScalingFilter::BILINEAR:
            SetTextureFilter(displayRenderTexture.texture, TEXTURE_FILTER_BILINEAR);
            break;
    }
}

tdgm::display::ScalingFilter tdgm::display::GetScalingFilter()
{
  return currentScalingFilter;
}

void tdgm::display::UpdateScaling(bool forceUpdate)
{
    if (IsWindowResized() || forceUpdate) // Only update when resized to optimize performance
    {
        sourceRec = {0, 0, static_cast<float>(displayRenderTexture.texture.width), -static_cast<float>(displayRenderTexture.texture.height)};
        switch (currentDisplayScalingMode)
        {
            case tdgm::display::DisplayScalingModes::DIRECT_RENDERING: // Renders directly to the window (the defult option)
            {

            }
            break;

            case tdgm::display::DisplayScalingModes::FILL_AND_CROP: // Fits the image while preserving aspect ratio
            {
                
                float scaleX = static_cast<float>(GetScreenWidth()) / displayRenderTexture.texture.width;
                float scaleY = static_cast<float>(GetScreenHeight()) / displayRenderTexture.texture.height;

                float maxScale = std::max(scaleX, scaleY);

                destRec = {(static_cast<float>(GetScreenWidth()) - displayRenderTexture.texture.width * maxScale) / 2, (static_cast<float>(GetScreenHeight()) - displayRenderTexture.texture.height * maxScale) / 2, static_cast<float>(displayRenderTexture.texture.width * maxScale), static_cast<float>(displayRenderTexture.texture.height * maxScale)};
            
            }
            break;

            case tdgm::display::DisplayScalingModes::FIT_ASPECT_RATIO: // Fills the window, cropping excess content (letterboxing)
            {
                float scaleX = static_cast<float>(GetScreenWidth()) / displayRenderTexture.texture.width;
                float scaleY = static_cast<float>(GetScreenHeight()) / displayRenderTexture.texture.height;

                float minScale = std::min(scaleX, scaleY);

                destRec = {(static_cast<float>(GetScreenWidth()) - displayRenderTexture.texture.width * minScale) / 2, (static_cast<float>(GetScreenHeight()) - displayRenderTexture.texture.height * minScale) / 2, static_cast<float>(displayRenderTexture.texture.width * minScale), static_cast<float>(displayRenderTexture.texture.height * minScale)};
            }
            break;

            case tdgm::display::DisplayScalingModes::INTEGER_SCALING: // Scales using whole-number multipliers
            {
                float scaleX = static_cast<float>(GetScreenWidth()) / displayRenderTexture.texture.width;
                float scaleY = static_cast<float>(GetScreenHeight()) / displayRenderTexture.texture.height;

                int minScale = std::max(1, static_cast<int>(std::min(scaleX, scaleY)));

                destRec = {(static_cast<float>(GetScreenWidth()) - displayRenderTexture.texture.width * minScale) / 2, (static_cast<float>(GetScreenHeight()) - displayRenderTexture.texture.height * minScale) / 2, static_cast<float>(displayRenderTexture.texture.width * minScale), static_cast<float>(displayRenderTexture.texture.height * minScale)};
            }
            break;

            case tdgm::display::DisplayScalingModes::STRETCH_TO_FILL: // Stretches the image to fill the window
            {
                destRec = {0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight())};
            }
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

void tdgm::display::ShutDownScaling()
{
    if (displayRenderTexture.id != 0)
    {
        UnloadRenderTexture(displayRenderTexture);
        displayRenderTexture = {};
    }
}
