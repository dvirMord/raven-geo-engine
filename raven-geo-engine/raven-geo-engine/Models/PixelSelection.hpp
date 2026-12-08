#pragma once

namespace Models
{
    // the pixel the client chose, and the size of the image it chose it on
    struct PixelSelection
    {
        double selectedPixelX = 0.0;
        double selectedPixelY = 0.0;
        double imageWidthPixels = 0.0;
        double imageHeightPixels = 0.0;
    };
}
