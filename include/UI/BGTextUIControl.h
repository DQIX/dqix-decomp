#pragma once

#include "../Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "../Graphics/Vector.h"
#include "../Graphics/BGLayer.h"
#include "../Graphics/Font.h"

// sizeof == 0xe0 (in both jpn and usa).
// Represents a UI control drawn on a single BG layer (in text mode).
// Used for dialogue with most unnamed NPCs (BG3) and the menu (BG2).
// Also used for various small popups e.g. the "view all monsters" / "view by family"
// choice in bestiary. While this class does support & have code for drawing
// a solid background, most instances of this have a partially transparent
// background, which is accomplished by rendering the background separately
// on a different BG layer (and not in this class). Those instances will have
// the 'transparent background' flag set here despite appearances.
//
// The class represents a single control and not the entire UI: e.g. in the menu,
// the "Items" / "Spells and Abilities" / ... box is one instance of this, while
// the (e.g.) "Everyday Items" / "Important Items" / "Treasure Maps" that appears
// over the top is a second. They are connected in a singly linked list.
// 
// The 'elements' within one of these represent pieces within the control,
// usually interactable, such as the 8 items in a party member's inventory. 
class BGTextUIControl
{
public:
    enum eUIControlFlags
    {
        UIControlFlags_Created = 1,
        UIControlFlags_ElementHighlighted = 2,
        UIControlFlags_TransparentBackground = 4,
        UIControlFlags_HasPageArrows = 8,
        // also removes wire borders from elements
        UIControlFlags_Borderless = 0x10,
        UIControlFlags_MaybeHidden = 0x20,
        UIControlFlags_GrayCursorVisible = 0x40,
        UIControlFlags_Unknown_80 = 0x80
    };

public:
    /* 0x00   */ BGTextUIControl* next_;
    /* 0x04   */ BGLayer* layer_;
    /* 0x08   */ unsigned char* charBuffer_; // pixel data
    /* 0x0c   */ short elementXValues_[18];
    /* 0x30   */ short elementYValues_[18];
    /* 0x54   */ short elementWidths_[18];
    /* 0x78   */ short elementHeights_[18];
                 // values 0-4, 0 = uninitialized, 1 = ready to stage?
                 // 3 = fully loaded?
                 // 4 = ??? from 4 it moves back to 3
                 // Might be a remnant of old code to let UI scroll in?
    /* 0x9c   */ int status_;
    /* 0xa0   */ unsigned int charVramOffset_;
    /* 0xa4   */ unsigned int charBufferSize_;
    /* 0xa8   */ short widthInTiles_; // actual width = width in tiles * 8
    /* 0xaa   */ short heightInTiles_; // actual height = height in tiles * 8
    /* 0xac   */ short leftTile_;
    /* 0xae   */ short topTile_;
    /* 0xb0   */ short textXOffset_;
    /* 0xb2   */ short textYOffset_;
    /* 0xb4   */ short hSpacing_;
    /* 0xb6   */ short vSpacing_;
    /* 0xb8   */ short hSpacingOverride_;
    /* 0xba   */ short vSpacingOverride_;
    /* 0xbc   */ short cursorX_;
    /* 0xbe   */ short cursorY_;
                 // seems to be some remnant to allow UI to scroll in vertically?
                 // if you change this manually, the rounded corners of the background
                 // in the main menu move accordingly. In practice here it's either
                 // 0 or the full heightInTiles_
    /* 0xc0   */ short visibleHeightInTiles_;
                 // 0 to 15, *or* 0xffff if each tile has its own palette index
    /* 0xc2   */ unsigned short paletteIndex_;
                 // I don't see this used anywhere within the class but it's set alongside vram offset
                 // so probably related to that in some way
    /* 0xc4   */ unsigned char unknown_c4_;
    /* 0xc5   */ unsigned char flags_;
    /* 0xc6   */ unsigned char unknown_c6_; // appears to shift the frame element left?
    /* 0xc7   */ unsigned char fontSize_; // useless in usa version but still exists
    /* 0xc8   */ BGLayer::Sprite sprite_; // to represent screen (index) data
    /* 0xd8.0 */ unsigned char pageNumbersEnabled_ : 1;
    /* 0xd8.1 */ unsigned char pageNumberDirty_ : 1;
#if defined(usa)
                 // if true, PrepareMenu initializes the char buffer by memcpying
                 // from BG2 character data instead of zero initializing
                 // not sure where this is used / why it's usa exclusive
    /* 0xd8.2 */ unsigned char isCharDataPersistent_ : 1;
    /* 0xd8.3 */ unsigned char unknown_bits_d8_ : 5; // set to zero then never used
#elif defined(jpn)
    /* 0xd8.2 */ unsigned char unknown_bits_d8_ : 6; // set to zero then never used
#endif

    /* 0xd9   */ unsigned char currentPageNumber_; // zero-indexed
    /* 0xda   */ unsigned char pageCount_;
                 // top, bottom, left, right
    /* 0xdb   */ char backgroundMargins_[4];

    void GetElementBounds(short elementID, short* outX, short* outY, short* outW, short* outH) const;
    void SetElementBounds(short elementID, short x, short y, short w, short h);
    void Reset();
    void Destroy();

    void SetMargins(const char* margins);
    // SafeAllocator used to allocate index buffer
    void AllocateSprite(SafeAllocator* allocator, void* pixelBuffer, unsigned int indexBufferSize);

    bool IsFullyLoaded() const;
    // Returns true if the index buffer pointer is not null and status != 0
    // (i.e. the dimensions for the index buffer are configured)
    bool IsIndexBufferUsable() const;

    void UseDefaultSettings();
    void Update(int numTicks);
    void Display(); // needs to run every frame

    // updates and reassigns indices
    void FullUpdate();

    void Create(const char* markup, int vramOffset, int unused, bool vCentering, bool expandToFit, unsigned char fontIndex);

#if defined(usa)
    void LoadMenuPage(const char* markup, bool expandToFit, unsigned char fontIndex);
    void BlitGlyph(const VarWidthGlyph* glyph, short x, short y,
        unsigned char color, unsigned char font);
#elif defined(jpn)
    void LoadMenuPage(const char* markup, bool expandToFit);
    void BlitGlyph(const void* src, short x, short y, int fontSize,
        unsigned char bitmaskHigh, unsigned char bitmaskLow);
#endif

    void BlitBitmap1Bit(const void* src, short x, short y, short width, short height,
        unsigned char bitmaskHigh, unsigned char bitmaskLow);
    void BlitBitmap4Bit(const void* src, short x, short y, short width, short height,
        unsigned char bitmaskHigh, unsigned char bitmaskLow);

    void FillRectangle(int colorIndex, short left, short top, short right, short bottom);

    // First two arguments are probably x, y but they're never used, the control's dimensions
    // themselves are used instead. w, h are only checked to be non-negative
    void DrawRoundedRectangleBorder(short, short, short w, short h, const char* margins);
    void GetElementBoundArrays(short** outXArray, short** outYArray, short** outWArray, short** outHArray);
    void SetVRAMOffset(int offset, unsigned char argc4);

    // creates the control without any markup, as just a rectangle. If it has a border
    // it will be a rounded rectangle, otherwise it has sharp corners
    void CreateBasicRectangle(short x, short y, short w, short h, unsigned char borderColor, bool noBackground, bool noBorder, const char* margins);
    void DrawDividingLine(short y);
#if defined(usa)
    void RenderText(short x, short y, const char* text, unsigned char size, unsigned char colorIndex, 
        short* outW, short* outH, unsigned char fontIndex);
#elif defined(jpn)
    void RenderText(short x, short y, const char* text, unsigned char size, unsigned char colorIndex,
        short* outW, short* outH);
#endif

    void RenderNumber(short x, short y, int number, unsigned char size, unsigned char colorIndex,
        short* outW, short* outH, bool rightAlign, unsigned char numDigits,
        bool alwaysShowSign, bool fixedNumDigits);

    void FillRectangle2(int colorIndex, short left, short top, short right, short bottom);
    void BlitGrayCursor(short x, short y); 
    void DrawPageArrows();

    void UploadCharData();

    // Test specified corners of this control (1 = top left, 2 = top right, 4 = bottom left,
    // 8 = bottom right) to see if they align with an edge of a control further down the list
    // (i.e. a menu behind it). Returns 0 if no overlap, 1,2,3,4 for alignment to a
    // left/top/right/bottom edge, and 5 for generic overlap
    int TestCornerOverlapAlignment(unsigned int corners);

    // wraps BlitGrayCursor() in calls to map and unmap the memory
    void DrawGrayCursor();

    void ResetPageNumbers(bool enabled);
    void SetPageNumber(unsigned char to);
    void SetPageCount(unsigned char to);

private:

#if defined(usa)
    void PrepareMenu(const char* markup, short border, unsigned char font);
#elif defined(jpn)
    void PrepareMenu(const char* markup, short border);
#endif

#if defined(usa)
    short PrepareText(const char* text, int unused, bool vCentering, bool expandToFit, unsigned char fontIndex);
#elif defined(jpn)
    short PrepareText(const char* text, int unused, bool vCentering, bool expandToFit);
#endif

    void AssignIndices();
    void RoundBackgroundCorners();
    void ClearElementBounds();
    bool CheckValueTag(const char** ppText, const char* candidate, short* outValues, int numValues);
    unsigned char* GetCharacterBase() const;
    void RefreshPageNumberGraphics(bool stage);

    inline short GetWidth() const { return widthInTiles_ << 3; }
    inline short GetHeight() const { return heightInTiles_ << 3; }
};