#pragma once

#include <std_library_functions.h>
#include "../Graphics/Vector.h"
#include "TextBox.h"
#include "GridMenu.h"

// sizeof == 0x238 (usa), 0x1c8 (jpn)
class DialogueOptionManager
{
public:
    // sizeof == 0x18
    // No idea what this is/does, it doesn't seem to be read anywhere,
    // only written to.
    struct Substruct_4
    {
        // initialized to 0, 0, 8, 8 as fix32_t. Might be ints instead
        fix32_t unknown_0;
        fix32_t unknown_4;
        fix32_t unknown_8;
        fix32_t unknown_c;
        unsigned short unknown_10; // probably a color
        unsigned char unknown_12;
        unsigned char unknown_13;
        unsigned char unknown_14;
        unsigned char unknown_15;
        bool unknown_16;

        void Reset();
        void SetFields(bool value16);

    };

public:
    /* usa: 0x000, jpn: 0x000 */ char unk_0[4];
    /* usa: 0x004, jpn: 0x004 */ Substruct_4 unknown_4_;
    /* usa: 0x01c, jpn: 0x01c */ DualInputGridMenu gridMenu_;
    /* usa: 0x0b4, jpn: 0x0b4 */ TextBox textBox_;
    /* usa: 0x0d0, jpn: 0x0d0 */ int textWidth_;
    /* usa: 0x0d4, jpn: 0x0d4 */ int hSpacing_;
    /* usa: 0x0d8, jpn: 0x0d8 */ int vSpacing_;
    /* usa: 0x0dc, jpn: 0x0dc */ int numTouchRegions_;
    /* usa: 0x0e0, jpn: 0x0e0 */ short touchRegionXArray_[8];
    /* usa: 0x0f0, jpn: 0x0f0 */ short touchRegionYArray_[8];
    /* usa: 0x100, jpn: 0x100 */ short touchRegionWidthArray_[8];
    /* usa: 0x110, jpn: 0x110 */ short touchRegionHeightArray_[8];
#ifdef jpn
    /* usa: 0x120, jpn: 0x120 */ unsigned short textWords_[72];
#else
    /* usa: 0x120, jpn: 0x120 */ unsigned short textWords_[128];
#endif
    /* usa: 0x220, jpn: 0x1b0 */ unsigned short optionTextOffsets_[8];
    /* usa: 0x230, jpn: 0x1c0 */ unsigned short totalNumWords_;
    /* usa: 0x232, jpn: 0x1c2 */ unsigned char numOptions_;
    /* usa: 0x233, jpn: 0x1c3 */ bool visible_;
                                 // if false, the box is grayed out (if drawn with 3D engine)
                                 // and can't be interacted with. I haven't seen this anywhere
    /* usa: 0x234, jpn: 0x1c4 */ bool acceptingInput_;

    void Reset();
    void Destroy();
    
    void Update(int numTicks);
    void Draw(bool use2D);

    void EmptyFunction() const;
    int GetSelection() const;

    void AddOption(const char* text);
#if defined(usa)
    void ConfigureTouchRegions(bool alignWidth, int widthAdjust);
#elif defined(jpn)
    void ConfigureTouchRegions();
#endif
    void Show();
    void ShowInstant();
    bool IsActive();

    // fake function that gets optimized out to make inlines get emitted 
    // in the right place
    bool Unused_IsHidden();

    void Hide();
    void HideInstant();

    // returns -1 if no selection made
    int GetTouchInputSelection() const;
};