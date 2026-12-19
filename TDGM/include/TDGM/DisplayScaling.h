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

    //static ScalingResolution scalingResolution;

    void SetScalingResolution(int width, int height);
    ScalingResolution GetScalingResolution();

    void UpdateScalingWhenReSized(bool forceUpdate = false);
}