#pragma once

#include <std_library_functions.h>
#include <asmhacks.h>

struct Viewport
{
    /* 0x00 */ int left;
    /* 0x04 */ int top;
    /* 0x08 */ int right;
    /* 0x0c */ int bottom;

    void Set(int l, int t, int r, int b)
    {
        left = l;
        top = t;
        right = r;
        bottom = b;
    }
};

#ifdef usa
struct VarWidthGlyph
{
    // usually a single character, but can be e.g. "<1>". Most likely when
    // this is found in a string, the corresponding glyph is rendered. Points
    // into the tag pool (after setup is done)
    /* 0x00   */ const char* tag;
    /* 0x04   */ int8_t width;
    /* 0x05.0 */ int8_t tagLength : 6;
    /* 0x05.6 */ int8_t isVowel : 1;
    /* 0x05.7 */ int8_t unk_5_bit_7 : 1;
    /* 0x06   */ int16_t dataOffset; // offset, in *bits*, of each scanline within FontDataFile data
};

// note for posterity: be careful if porting this to 64-bit, the file is loaded
// by memcpy where all pointers hold 32-bit offsets from the start of the file
// and then struct base gets added!
struct VarWidthFontIndexFile
{
    /* 0x00 */ unsigned int maybeSignature; // seems to hold "1.1\0"
    /* 0x04 */ unsigned int numGlyphs;
    /* 0x08 */ unsigned int numKerningEntries;

    struct KerningEntry
    {
        // low 8 bits: first (left) glyph, high 8 bits: second (right) glyph
        uint16_t glyphPair;
        // negative: move closer together, positive: move further apart
        int8_t kerningAmount;
        char pad_3[1];
    };

    /* 0x0c */ KerningEntry* kerning;
    /* 0x10 */ VarWidthGlyph* glyphs;
    /* 0x14 */ const char* tagPool; // pool of all null-terminated tags
};

struct VarWidthFontDataFile
{
    /* 0x00 */ unsigned int maybeSignature; // seems to hold "1.0\0"
    /* 0x04 */ unsigned short bitsPerScanline;
    /* 0x06 */ char unk_6[6];
    /* 0x0c */ unsigned char* pixelData;
};

#endif

// Standard font format in JPN, found in font_lv5.gp2.
// Still exists in international version, but only as one file f8.mes
// in font_lv5.gp2, used for a couple of jpn characters?
struct MonospaceFont
{
    /* 0x00 */ uint16_t stride;
    /* 0x02 */ unsigned char glyphWidth;
    /* 0x03 */ unsigned char glyphHeight;
    /* 0x04 */ char unk_4[2];
    /* 0x06 */ int16_t numEntries;
    /* 0x08 */ unsigned char* sjisKeys;
    /* 0x0c */ unsigned char* pixelData;
};

// sizeof == 0x1c.
struct RenderGlyph
{
    /* usa: 0x00, jpn: 0x00 */ const void* textureData;
    /* usa: 0x04, jpn: 0x04 */ unsigned int textureVRAMOffset;
    /* usa: 0x08, jpn: 0x08 */ int bitAllocationIndex;
    /* usa: 0x0c, jpn: 0x0c */ int drawX;
    /* usa: 0x10, jpn: 0x10 */ int drawY;
#if defined(usa)
    /* usa: 0x14, jpn: 0x14 */ short drawZ;
#elif defined(jpn)
    /* usa: 0x14, jpn: 0x14 */ int drawZ;
#endif

#ifdef jpn
    union {
    /* usa: ----, jpn: 0x18 */ char characterBytes[2];
    /* usa: ----, jpn: 0x18 */ unsigned short characterWord;
    };
    /* usa: ----, jpn: 0x1a */ unsigned char fontSize;
#endif

    /* usa: 0x16.0, jpn: 0x1b.0 */ unsigned char vramUploadPending : 1;
    /* usa: 0x16.1, jpn: 0x1b.1 */ unsigned char hasShadow : 1;
    /* usa: 0x16.2, jpn: 0x1b.2 */ unsigned char hasOutline : 1;

#if defined(usa)
    /* usa: 0x16.3, jpn: ---- */ unsigned char fontIndex : 1;
    /* usa: 0x17,   jpn: ---- */ unsigned char indexInFontFile;
    /* usa: 0x18,   jpn: ---- */ const VarWidthGlyph* baseGlyph;
#endif

    void Reset();
    void Destroy();

    const char* GetGlyphTag() const;

#if defined(usa)
    void Populate(unsigned char glyphIndexInFile, const VarWidthGlyph* baseGlyph, 
        const void* pixels, int bitAllocIndex, int textureVRAMOff, unsigned char fontIndex);
#elif defined(jpn)
    void Populate(const char* text, const void* pixels, int bitAllocIndex,
        int textureVRAMOff, unsigned char fontSize);
#endif

    void UploadToVRAM();

    void Draw3D(int color, const Viewport* vp, int alpha);

    inline void SetPosition(int x, int y, short z)
    {
        if (ALWAYS_FALSE()) return; // forces emission
        drawX = x;
        drawY = y;
        drawZ = z;
    }

    static unsigned int s_paletteBase;
};