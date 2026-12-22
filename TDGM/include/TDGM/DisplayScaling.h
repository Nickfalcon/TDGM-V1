#pragma once

namespace tdgm::display
{
    enum class DisplayScalingModes
    {
        DIRECT_RENDERING,
        FIT_ASPECT_RATIO,
        STRETCH_TO_FILL,
        FILL_AND_CROP,
        INTEGER_SCALING
    };

    void SetDisplayScalingMode(DisplayScalingModes disSM);
    DisplayScalingModes GetDisplayScalingMode();
    
    struct ScalingResolution
    {
        int width;
        int height;
    };

    void SetScalingResolution(int width, int height);
    ScalingResolution GetScalingResolution();

    enum class ScalingFilter
    {
        POINT, // Good for pixel art games
        BILINEAR // Good for standard 2D / 3D games
    };

    void SetScalingFilter(ScalingFilter filter);
    ScalingFilter GetScalingFilter();

    void UpdateScaling(bool forceUpdate = false);
    void BeginScaling();
    void EndScaling();

    void ShutDownScaling();
}