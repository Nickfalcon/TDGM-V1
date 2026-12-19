#include "DisplayScaling.h"

static tdgm::display::DisplayScalingModes displayScalingModes;

void tdgm::display::SetDisplayScalingMode(DisplayScalingModes disSM)
{
    switch (disSM)
    {
        case tdgm::display::DisplayScalingModes::DIRECT_RENDERING:
        break;

        case tdgm::display::DisplayScalingModes::FILL_AND_CROP:
        break;

        case tdgm::display::DisplayScalingModes::FIT_ASPECT_RATIO:
        break;

        case tdgm::display::DisplayScalingModes::INTEGER_SCALING:
        break;

        case tdgm::display::DisplayScalingModes::STRETCH_TO_FILL:
        break;
    }
}

tdgm::display::DisplayScalingModes tdgm::display::GetDisplayScalingMode()
{
    return DisplayScalingModes();
}