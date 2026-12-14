#pragma once

#include "../Graphics/ClipWindow.h"
#include "../Graphics/OBJBlitter.h"
#include <globaldefs.h>

// sizeof == 0x4c.
// Used for rendering text/UI elements with the OBJ system, predominantly dialogue
// while in the items/spells & abilities menu and the yes/no option box in shops.
// owns bytes 1c0-1ff for the relevant engine's obj standard palette (i.e. palettes 14, 15)
class OBJTextUI
{
public:
    // sizeof == 0xc
    struct Region
    {
        /* 0x00 */ unsigned int shapeSize;
                   // relative to the owning OBJGraphics' vram offset
        /* 0x04 */ unsigned int relVramOffset;
        /* 0x08 */ unsigned char x;
        /* 0x09 */ unsigned char y;
        /* 0x0a */ unsigned char width;
        /* 0x0b */ unsigned char height;

        void Reset();
    };

    // sizeof == 0xc
    struct CharBufferDesc
    {
        /* 0x00 */ unsigned int offset;
        /* 0x04 */ unsigned int length;
        /* 0x08 */ unsigned char layer;

        unsigned char* GetBase() const;
        void Reset();
    };

    // sizeof == 0x18
    struct CharacterBuffers
    {
        /* 0x00 */ CharBufferDesc mainCharData;
        /* 0x0c */ CharBufferDesc oldCharData;

        void ConfigureMainCharBuffer(unsigned int offset, unsigned int length, unsigned char layer);
        void ConfigureOldCharBuffer(unsigned int offset, unsigned int length, unsigned char layer);

        void SaveOldCharData();
        void RestoreOldCharData();
    };

    // sizeof == 0x40
    struct OBJGraphics
    {
        /* 0x00   */ OBJBlitter::BlitRegion* blitRegions;
        /* 0x04   */ OBJBlitter* blitter;
        /* 0x08   */ Region* regions;
        /* 0x0c   */ CharacterBuffers charBuffers;
        /* 0x24   */ Region backgroundRegion;
                     // pixel data copied from stagingBuffer + vramOffset into (obj vram base) + vramOffset
        /* 0x30   */ unsigned int vramOffset;
        /* 0x34   */ unsigned int charDataSize;
        /* 0x38   */ unsigned char baseX;
        /* 0x39   */ unsigned char baseY;
        /* 0x3a   */ unsigned char width;
        /* 0x3b   */ unsigned char height;
        /* 0x3c   */ unsigned char numRegions;
        /* 0x3d   */ unsigned char oamIndexBase;
        /* 0x3e   */ unsigned char engine;
        /* 0x3f.0 */ unsigned char readyToSubmit : 1;
        /* 0x3f.1 */ unsigned char pendingClose : 1;

        unsigned int GetPixelDataSize() const;
        void Reset();
    };

    // sizeof == 0x8
    struct BoundingRect
    {
        /* 0x00 */ short left;
        /* 0x02 */ short top;
        /* 0x04 */ short right;
        /* 0x06 */ short bottom;

        void Set(short l, short t, short r, short b);
    };

    /* 0x00 */ unsigned char* stagingBuffer_;
    /* 0x04 */ OBJGraphics* graphics_;
    /* 0x08 */ char numOptions_;
    /* 0x0c */ BoundingRect optionBounds_[3];
               // 0: default (white), 1: highlight (green)
    /* 0x24 */ unsigned short textColors_[2];
    /* 0x28 */ ClipWindow clipWindow_;

public:
    void Initialize(int screen, int windowID);
    // loads to palette #14
    void LoadColorToPalette(int palettePosition, int index);
    void SetColor(int index, unsigned short value);
    void ReloadDefaultColors();

    void SubmitToOAM();
    void ConfigureClipWindow();
    OBJGraphics* GetGraphics();
    unsigned int CreateInVRAM(unsigned int objVramSize);
    void RequestClose();

    bool CreateYesNoBox(unsigned int objVramSize);
    void GetOptionPosition(short* outX, short* outY, int option);

    int GetTouchSelection();
    int GetPointSelection(short x, short y);

    void* BeginRender();
    void Clear();

    void DrawTextBoxBorder();
#if defined(usa)
    void DrawText(int textID, int x, int y, const char* text,
        unsigned char colorIndex, unsigned char fontIndex);
#elif defined(jpn)
    void DrawText(int textID, int x, int y, const char* text, unsigned char size, unsigned char colorIndex);
#endif
    void FillRectangle(unsigned char colorIndex, short left, short top, short right, short bottom);

    void EndRender();
    void FreeStagingMemory();
};