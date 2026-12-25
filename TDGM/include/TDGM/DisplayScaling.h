#pragma once

#include "raylib.h"

namespace tdgm::display
{
    Vector2 GetScaledMousePosition();

    enum class DisplayScalingMode
    {
        DIRECT_RENDERING,
        FIT_ASPECT_RATIO,
        STRETCH_TO_FILL,
        FILL_AND_CROP,
        INTEGER_SCALING
    };

    void SetDisplayScalingMode(DisplayScalingMode mode);
    DisplayScalingMode GetDisplayScalingMode();

    struct ScalingResolution
    {
        int width;
        int height;
    };

    void SetScalingResolution(int width, int height);
    ScalingResolution GetScalingResolution();

    enum class ScalingFilter
    {
        POINT,   // Good for pixel art games
        BILINEAR // Good for standard 2D / 3D games
    };

    void SetScalingFilter(ScalingFilter filter);
    ScalingFilter GetScalingFilter();

    void UpdateScaling(bool forceUpdate = false);
    void BeginScaling();
    void EndScaling();

    void ShutdownScaling();
}