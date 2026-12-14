#pragma once

#include "SPRSprite.h"
#include "../Memory/SafeAllocator.h"
#include "../UI/TextBox.h"

// sizeof == 0x448
// Responsible for displaying a text box background with the 3D engine,
// optionally including the border, but not any text. Note that while the
// border has rounded corners, the background itself is just a rectangle.
// One instance can draw multiple text boxes by changing the pointer
class BoxGraphics3D
{
public:
    /* 0x000 */ SPRSprite tiles_[8];
    /* 0x440 */ TextBox* activeBox_;
    /* 0x444 */ SafeAllocator* allocator_;

    void Reset();
    void Destroy();
    void Create();

    // the data pointer isn't used, file is loaded from the active NARC instead
    void LoadFromFile(SafeAllocator* alloc, const void* data);
    void Update(int numTicks);

    void Draw(CBool drawBorder, int unused);
    void Draw(fix32_t x, fix32_t y, fix32_t w, fix32_t h, CBool drawBorder, int unused);

    // Make the text box referenced by activeBox_ visible, Update()
    // makes it fully visible in one frame
    void BeginDisplay();
    // Should cause a collapsing fade out effect, but I don't recognise it
    // anywhere
    void EndDisplay();

    // emitted at 02066cc0 (usa) / 0206843c (jpn)
    inline void GetBoxPosition(short* outX, short* outY)
    {
        if (activeBox_ != NULL)
        {
            *outX = activeBox_->x;
            *outY = activeBox_->y;
        }
    }

    // emitted at 0204c2c4 (usa) / 020432fc (jpn)
    inline void SetBoxPosition(short x, short y)
    {
        if (activeBox_ != NULL)
        {
            activeBox_->x = x;
            activeBox_->y = y;
        }
    }

    // not emitted?
    inline void GetBoxSize(short* outW, short* outH)
    {
        if (activeBox_ != NULL)
        {
            *outW = activeBox_->width;
            *outH = activeBox_->height;
        }
    }

    // emitted at 02042c3c (usa) / 02043314 (jpn)
    inline void SetBoxSize(short w, short h)
    {
        if (activeBox_ != NULL)
        {
            activeBox_->width = w;
            activeBox_->height = h;
        }
    }

    // emitted at 02043110 (usa) / 02043884 (jpn)
    inline void ResetBoxStatus()
    {
        if (activeBox_ != NULL)
            activeBox_->status = 0;
    }

    // emitted at 0205cd6c (usa) / 0205e09c (jpn)
    inline CBool IsBoxActive() // don't make this const
    {
        if (activeBox_ != NULL)
            return activeBox_->status == 2;
        return false;
    }

    // emitted at 0205ce28 (usa) / 0205e158 (jpn)
    inline CBool IsBoxHidden()
    {
        if (activeBox_ != NULL)
            return activeBox_->status == 0;
        return true;
    }
};