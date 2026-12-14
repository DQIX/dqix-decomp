#pragma once

#include "std_library_functions.h"

// sizeof == 0x24 == 36.
// Uses the NDS's windowing feature to alter visibility of layers within
// a rectangular region.
class ClipWindow
{
public:
    struct Bounds { int left; int top; int right; int bottom; };

    /* 0x00 */ bool enabled_;
    /* 0x01 */ unsigned char screen_; // 0 = main, 1 = sub
    /* 0x02 */ unsigned char windowID_; // 0 or 1
    /* 0x04 */ int innerLayers_;
    /* 0x08 */ CBool innerColorEffects_; // whether to apply BLDALPHA & BLDY inside
    /* 0x0c */ int outerLayers_;
    /* 0x10 */ CBool outerColorEffects_; // whether to apply BLDALPHA & BLDY outside
    /* 0x14 */ Bounds bounds_;

public:
    void Initialize(int screen, int windowID);
    void Apply();
    void UpdateLayers();

    void SetEnabled(bool);
    void ConfigureInterior(int layers, CBool enableColorEffects);
    void SetBoundsXYWH(int x, int y, int width, int height);
    void SetScreen(unsigned char screen);
};