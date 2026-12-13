#ifdef usa

#include "UI/Text.h"
#include "NitroSDK/Graphics.h"
#include "Graphics/Vector.h"
#include "NitroSDK/BGBases.h"
#include "NitroSDK/ColorEffects.h"
#include "Filesystem/FileIO.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/VRAMStaging.h"
#include "GameState/GameState.h"
#include "Util/StringTests.h"
#include "Resource/PAC.h"
#include "Filesystem/GPC.h"
#include <globaldefs.h>
#include <asmhacks.h>

// there's a lot of unused rodata in this TU, this emits it easily
int unused_function_to_emit_missing_rodata()
{
    static const char a = 15, b = 15, c = 15, d = 6,
        e = 0, f = 240, g = 0, h = 0;
    static const int A = 0x800, B = 0x3000, C = 0x1000, D = 0x2,
        E = 0x800, F = 0x900, G = 0x800, H = 0x2,
        I = 0x74, J = 0x300, K = 0x74, L = 0x4800;
    static const char colors[] = { 1, 1, 1, 1, 1, 1, 1, 1, 15 };
    static const unsigned short xValues[] = { 0, 0, 2, 2, 0, 1, 1, 2, 1 };
    static const unsigned short yValues[] = { 0, 2, 0, 2, 1, 0, 2, 1, 1 };
}

struct GlyphPixelBuffer { unsigned char pixels[0x80]; };

union StagingSpace
{
    struct
    {
        unsigned short backgroundIndexBuffer[0x400];
        unsigned short textBorderIndexBuffer[0x400];
    };

    GlyphPixelBuffer glyphPixelData[32];
};

extern char data_01ff9740[];
extern char data_02108760[];

static unsigned short* s_glyphIndexAllocationBuffer; 
static char* s_secondaryScratchBuffer;
static MonospaceFont* s_monospaceFont8;
static char* s_fullMessageBuffer;
static StagingSpace* s_stagingSpace;
static char* s_primaryScratchBuffer;
static unsigned char* s_windowBorderTiles;
static TextManager* s_managerInstance;
static void* s_unknownSoundObject;
static void* s_unknownExtraBuffer;
static char* s_currentPageMessageBuffer;

static SafeAllocator s_cursorAllocator;

static VarWidthFontIndexFile* s_fontIndexFilePtrs[2];
static VarWidthFontDataFile* s_fontDataFilePtrs[2];

static const int s_fontSpacingTable[2] = { 2, 3 };

void FixMonospaceFontPointers(void* fileData);
void LoadCustomFonts(SafeAllocator* alloc);

extern "C"
{
    // probably atoi
    int func_02005a94(const char*);

    void* func_0203dce4(void*, int);
    void* func_0203cf4c();
    void func_02040af0(void*, fix32_t);

    void func_0205e944(void*, int);
    void func_0205eaa0(void*, int, void*);
    void func_0205eabc(void*, void*, int);

    // close quest screen maybe?
    void func_0208beb4(void*);

    void* func_02094a00();
    void func_02094a10(void*);
    void func_02094a20(void*, SafeAllocator*);
    void func_02094a24(void*);
    MonospaceFont* func_02094b44(void*, int);

    void func_020bc078(void*);

    // alternative strlen
    int func_020d2ff0(const char*);
    
    // populate noun from item ID?
    void func_020dcf7c(short, Noun*);
}

namespace StringBuilders
{
int AddXTag(char* buffer, int x)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<X=%d>", x) - buffer;
}

int AddYTag(char* buffer, int y)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<Y=%d>", y) - buffer;
}

int AddXYTag(char* buffer, int x, int y)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<XY=%d,%d>", x, y) - buffer;
}

int AddWidthTag(char* buffer, int w)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<W=%d>", w) - buffer;
}

int AddHeightTag(char* buffer, int h)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<H=%d>", h) - buffer;
}

int AddWidthHeightTag(char* buffer, int w, int h)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<WH=%d,%d>", w, h) - buffer;
}

int Unused_AddEncTag(char* buffer, int enc)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<ENC=%d>", enc) - buffer;
}

int AddIndexedTag(char* buffer, int index, const char* value)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<N=%d>%s</N>", index, value) - buffer;
}

int AddSolidRectTag(char* buffer, int col, int x, int y, int width, int height)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<SDRC=%d,%d,%d,%d,%d>", col, x, y, width, height) - buffer;
}

int Unused_AddSolidTag(char* buffer, int a, int b)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<SOLID=%d,%d>", a, b) - buffer;
}

int AddFrameTag(char* buffer, int col, int x, int y, int width, int height)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<FRAME=%d,%d,%d,%d,%d>", col, x, y, width, height) - buffer;
}

int AddWireTag(char* buffer, int col, int x, int y, int width, int height)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<WIRE=%d,%d,%d,%d,%d>", col, x, y, width, height) - buffer;
}

int AddLineTag(char* buffer, int y)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<LINE=%d>", y) - buffer;
}

int AddLineXTag(char* buffer, int col, int left, int right, int y)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<LINEX=%d,%d,%d,%d>", col, left, right, y) - buffer;
}

int AddLineYTag(char* buffer, int col, int x, int top, int bottom)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<LINEY=%d,%d,%d,%d>", col, x, top, bottom) - buffer;
}

int AddSizeTag(char* buffer, int size)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<SIZE=%d>", size) - buffer;
}

int AddReducedPaletteTag(char* buffer, int reducedEnum)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    switch (reducedEnum)
    {
    case 0:
        writePos += sprintf(writePos, "<PLTT=15>"); // white
        break;
    case 5:
        writePos += sprintf(writePos, "<PLTT=11>"); // orange ('pink')
        break;
    case 4:
        writePos += sprintf(writePos, "<PLTT=13>"); // yellow
        break;
    case 6:
        writePos += sprintf(writePos, "<PLTT=9>"); // red
        break;
    }
    return writePos - buffer;
}

int AddPaletteTag(char* buffer, int palette)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<PLTT=%d>", palette) - buffer;
}

int Unused_AddSLTTag(char* buffer, int value)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<SLT=%d>", value) - buffer;
}

int AddCursorTag(char* buffer, int cursorPos)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<CURSOR=%d>", cursorPos) - buffer;
}

// not sure of purpose, but used in bank when depositing/withdrawing.
// removing it doesn't get rid of the arrows though
int AddUATag(char* buffer, int arg1, int arg2, int arg3)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<UA=%d,%d,%d>", arg1, arg2, arg3) - buffer;
}

int Unused_AddUBTag(char* buffer, int arg1, int arg2, int arg3)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<UB=%d,%d,%d>", arg1, arg2, arg3) - buffer;
}

int Unused_AddDATag(char* buffer, int arg1, int arg2, int arg3)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<DA=%d,%d,%d>", arg1, arg2, arg3) - buffer;
}

// same call site as UA (bank)
int AddDBTag(char* buffer, int arg1, int arg2, int arg3)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<DB=%d,%d,%d>", arg1, arg2, arg3) - buffer;
}

// create a line of dots at the bottom right of the control
int AddTenTag(char* buffer, int dotCount, int dotSize)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<TEN=%d,%d>", dotCount, dotSize) - buffer;
}

// used for e.g. "Whose?" when assigning skill points out of battle
int AddTitleTag(char* buffer, const char* text, int yCoord)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<TITLE=%d>%s</TITLE>", yCoord, text) - buffer;
}

// used somewhere in overlay 3 (shops, inn, bank?) but I couldn't find it
int AddTalkTag(char* buffer, const char* text)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<TALK>%s</TALK>", text) - buffer;
}

int AddXRightTag(char* buffer, const char* text, int xright)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, "<XR=%d>%s</XR>", xright, text) - buffer;
}

int AddText(char* buffer, const char* text)
{
    char* writePos = buffer + func_020d2ff0(buffer);
    return writePos + sprintf(writePos, text) - buffer;
}

int AddCenteredText(char* buffer, const char* text, int containerWidth, int fontID)
{
    int requiredWidth = MeasureTextWidth(text, fontID);
    sprintf(buffer + func_020d2ff0(buffer), "<W=%d>", ((containerWidth - requiredWidth) >> 1) + 1);
    sprintf(buffer + func_020d2ff0(buffer), text);
    return func_020d2ff0(buffer);
}   

}

int MeasureTextWidth(const char* text, int fontID)
{
    if (text == NULL)
        return 0;

    unsigned char spaceSize = s_fontSpacingTable[fontID];
    unsigned char lastGlyphIndex = 0xff;
    unsigned char thisGlyphIndex;
    int totalWidth = 0;

    while (true)
    {
        if (*text == 0)
            break;

        int thisCharWidth = spaceSize + 1;
        int glyphIndex = GetNextFontGlyphIndex(text, fontID);
        if (glyphIndex < 0)
        {
            lastGlyphIndex = 0xff;
            text++;
        }
        else
        {
            thisGlyphIndex = glyphIndex;
            const VarWidthGlyph* entry = GetFontGlyphByIndex(glyphIndex, fontID);
            int kerning = GetFontGlyphKerning(lastGlyphIndex, thisGlyphIndex, fontID);
            thisCharWidth = entry->width + 1 + kerning;
            text += entry->tagLength;
            lastGlyphIndex = thisGlyphIndex;
        }
        totalWidth += thisCharWidth;
    }
    return totalWidth - 1;
}

unsigned char GetFontIDBySize(int size)
{
    unsigned char id = 0; // s7
    if (size == 12)
        id = 1; // me
    return id;
}

TextManager* TextManager::GetInstance()
{
    return s_managerInstance;
}

const unsigned char* GetWindataTile(int id)
{
    return s_windowBorderTiles + (id * 32);
}

static inline void SetF8MesFile(void* to)
{
    if (to != NULL)
        s_monospaceFont8 = (MonospaceFont*)to;
}

void InitializeTextSystem(SafeAllocator* alloc)
{
    void* allocatorBuffer = alloc->Allocate(0x400);
    s_cursorAllocator.CreateTypeA(allocatorBuffer, 0x400);
    s_managerInstance = (TextManager*)alloc->Allocate(sizeof(TextManager));
    s_stagingSpace = (StagingSpace*)alloc->Allocate(0xf99);
    s_managerInstance->bgRenderer_ = (BGTextUIControl*)alloc->Allocate(sizeof(BGTextUIControl));
    s_fullMessageBuffer = (char*)alloc->Allocate(0x960);
    s_glyphIndexAllocationBuffer = (unsigned short*)alloc->Allocate(0x280);
    s_currentPageMessageBuffer = (char*)alloc->Allocate(0x280);
    s_unknownExtraBuffer = alloc->Allocate(0x960);
    s_primaryScratchBuffer = (char*)alloc->Allocate(0x960);
    s_secondaryScratchBuffer = (char*)alloc->Allocate(0x960);
    LoadCustomFonts(alloc);
    BackgroundLoader::AddLockGlobal();

    unsigned int winDataSize = 0;
    void* winData = LoadFileIntoMemory("/data/ani/windata3.bncg", g_fileScratchSpace, &winDataSize);
    BGLayer::CharacterData charData;
    charData.Reset();
    if (winData != NULL)
        memcpy(&charData, winData, 12);
    
    unsigned int winDataVRAMSize = charData.GetVRAMSize();
    s_windowBorderTiles = (unsigned char*)alloc->Allocate(winDataVRAMSize);
    unsigned char* borderTileSource = g_fileScratchSpace;
    memcpy(s_windowBorderTiles, borderTileSource + 0x10, winDataVRAMSize);

    unsigned int fontInnerFileOffset;
    unsigned int zero = 0;
    unsigned int fontInnerFileSize = 0;
    unsigned char* fontLv5Storage = g_fileScratchSpace;
    unsigned int bufferCapacity = 0x30000;
    ScopedGPCReader reader;

    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&reader.pGPCFile, &reader.machine,
            "/data/pack_lv5/font_lv5.gp2",
            fontLv5Storage, &fontInnerFileSize, bufferCapacity, false, NULL))
    {
        fontInnerFileOffset = fontInnerFileSize;
        DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine, 
            fontLv5Storage + fontInnerFileOffset, &fontInnerFileSize,
            bufferCapacity - fontInnerFileOffset, "f8.mes");
        unsigned int alignedLength = (fontInnerFileSize + 3) & ~3;
        reader.Reset();
        // silly remnant of jpn code with 4 monospace fonts
        fontInnerFileSize = zero + (zero + (zero + alignedLength));
        memcpy(data_01ff9740, fontLv5Storage + fontInnerFileOffset, fontInnerFileSize);
    }

    BackgroundLoader::RemoveLockGlobal();
    s_cursorAllocator.Reset();
    TextManager* mgr = s_managerInstance;
    mgr->cursorObjectsAllocator_ = &s_cursorAllocator;

    void* unknownObject = alloc->Allocate(0x68);
    func_02094a24(unknownObject);
    func_02094a20(unknownObject, alloc);
    func_02094a10(unknownObject);
    FixMonospaceFontPointers(data_01ff9740 + zero);

    SetF8MesFile(data_01ff9740 + zero);
    
    s_managerInstance->fullMessage_ = s_fullMessageBuffer;
    s_managerInstance->messageGlyphHandles_ = s_glyphIndexAllocationBuffer;
    s_managerInstance->currentPageMessage_ = s_currentPageMessageBuffer;
    s_managerInstance->unknown_5c_ = s_unknownExtraBuffer;
    s_managerInstance->scratchBufferA_ = s_primaryScratchBuffer;
    s_managerInstance->scratchBufferB_ = s_secondaryScratchBuffer;
}

char* GetTextTagEnd(char* input)
{
    if (input != NULL)
    {
        while (*input != 0)
        {
            if (input[0] == '>' && input[1] != '>')
                return input;
            input++;
        }
    }
    return NULL;
}

int GetNextFontGlyphIndex(const char* tag, int fontID)
{
    if (tag == NULL)
        return -1;
    const VarWidthFontIndexFile* indexFile = s_fontIndexFilePtrs[fontID];
    for (unsigned int i = 0; i < indexFile->numGlyphs; i++)
    {
        const VarWidthGlyph& glyph = indexFile->glyphs[i];
        if (memcmp(glyph.tag, tag, glyph.tagLength) == 0)
            return i;
    }
    return -1;
}

VarWidthGlyph* GetNextFontGlyph(const char* tag, int fontID)
{
    if (tag == NULL)
        return NULL;

    VarWidthFontIndexFile* indexFile = s_fontIndexFilePtrs[fontID];
    for (unsigned int i = 0; i < indexFile->numGlyphs; i++)
    {
        VarWidthGlyph* glyph = &indexFile->glyphs[i];
        if (memcmp(glyph->tag, tag, glyph->tagLength) == 0)
            return glyph;
    }

    return NULL;
}

VarWidthGlyph* GetFontGlyphByIndex(int glyph, int fontID)
{
    VarWidthFontIndexFile* file = s_fontIndexFilePtrs[fontID];
    if (glyph >= 0 && glyph < file->numGlyphs)
        return &file->glyphs[glyph];
    return NULL;
}

int GetFontGlyphKerning(int leftGlyphIndex, int rightGlyphIndex, int fontID)
{
    VarWidthFontIndexFile* file = s_fontIndexFilePtrs[fontID];
    unsigned int numKerningEntries = file->numKerningEntries;

    VarWidthFontIndexFile::KerningEntry* loopEntry = file->kerning;
    uint16_t targetPair = (leftGlyphIndex & 0xff) | ((rightGlyphIndex & 0xff) << 8);
    for (unsigned int i = 0; i < numKerningEntries; i++)
    {
        if (loopEntry->glyphPair == targetPair)
            return loopEntry->kerningAmount;
        loopEntry++;
    }
    return 0;
}

VarWidthFontDataFile* GetFontDataFile(int fontID)
{
    return s_fontDataFilePtrs[fontID];
}

int GetFontSpaceSize(int fontID)
{
    return s_fontSpacingTable[fontID];
}

int MeasureNumberTextWidth(int fontID, int num)
{
    char buffer[32] = {0};
    if (num < 0)
        num = -num;
    sprintf(buffer, "%d", num);
    return MeasureTextWidth(buffer, fontID);
}

int MeasureNumberTextWidthGivenSize(int fontSize, int num)
{
    return MeasureNumberTextWidth(GetFontIDBySize(fontSize), num);
}

int ConvertAsciiToIndices(const char* decoded, unsigned char* output, int fontType)
{
    if (output == NULL)
        return 0;
    if (decoded == NULL)
    {
        if (output != NULL)
            output[0] = '\0';
        return 0;
    }

    int outputLength = 0;
    while (true)
    {
        char decodedChar = *decoded;
        if (decodedChar == '\0')
        {
            *output = '\0';
            break;
        }

        int tagLength = 1;
        unsigned char outByte = 0;

        VarWidthGlyph* glyph = GetNextFontGlyph(decoded, fontType);
        if (glyph != NULL)
        {
            tagLength = glyph->tagLength;
        }
        if (decodedChar == ' ')
            outByte = 0xff;
        int lookupGlyphIndex = GetNextFontGlyphIndex(decoded, fontType);
        if (lookupGlyphIndex > 0)
            outByte = lookupGlyphIndex;

        *output = outByte;
        output++;
        decoded += tagLength;
        outputLength++;
    }
    return outputLength;
}

void ConvertIndicesToAscii(const unsigned char* encoded, char* output, int fontType)
{
    if (output == NULL)
        return;

    if (encoded == NULL)
    {
        if (output != NULL)
            output[0] = '\0';
        return;
    }
    
    while (true)
    {
        unsigned char encodedByte = *encoded;
        if (encodedByte == '\0')
        {
            *output = '\0';
            return;
        }
        const char fallback[] = " ";
        const void* copySource = fallback;
        int copyLength = 1;
        VarWidthGlyph* glyph = GetFontGlyphByIndex(encodedByte, fontType);
        if (glyph != NULL)
        {
            copySource = glyph->tag;
            copyLength = glyph->tagLength;
        }

        memcpy(output, copySource, copyLength);
        encoded++;
        output += copyLength;
    }
}

static void LoadCustomFont(SafeAllocator* alloc, const char* name, VarWidthFontIndexFile** ppIndex, VarWidthFontDataFile** ppData)
{
    char fileName[64] = {0};
    sprintf(fileName, "data/pack_lv5/fi_%s.bin", name);
    unsigned int fileSize = 0;
    LoadFileIntoMemory(fileName, g_fileScratchSpace, &fileSize);

    if (fileSize != 0)
    {
        *ppIndex = (VarWidthFontIndexFile*)alloc->Allocate(fileSize);
        memcpy(*ppIndex, g_fileScratchSpace, fileSize);
        VarWidthFontIndexFile* basePtr = *ppIndex;
        intptr_t baseAddr = (intptr_t)basePtr;
        // convert stored offsets into legitimate pointers
        basePtr->kerning = (VarWidthFontIndexFile::KerningEntry*)(baseAddr + (intptr_t)basePtr->kerning);
        basePtr->glyphs = (VarWidthGlyph*)(baseAddr + (intptr_t)basePtr->glyphs);
        basePtr->tagPool = (const char*)(baseAddr + (intptr_t)basePtr->tagPool);

        VarWidthGlyph* entry;
        for (unsigned int i = 0; i < basePtr->numGlyphs; i++)
        {
            entry = basePtr->glyphs + i;
            entry->tag = (const char*)(baseAddr + (intptr_t)entry->tag);
        }
    }

    memset(fileName, 0, sizeof(fileName));
    sprintf(fileName, "data/pack_lv5/fd_%s.bin", name);
    fileSize = 0;
    LoadFileIntoMemory(fileName, g_fileScratchSpace, &fileSize);

    if (fileSize != 0)
    {
        *ppData = (VarWidthFontDataFile*)alloc->Allocate(fileSize);
        memcpy(*ppData, g_fileScratchSpace, fileSize);
        VarWidthFontDataFile* basePtr = *ppData;
        basePtr->pixelData = (unsigned char*)((intptr_t)basePtr + (intptr_t)basePtr->pixelData);
    }
}

void LoadCustomFonts(SafeAllocator* alloc)
{
    if (ALWAYS_FALSE())
        return;
    
    BackgroundLoader::AddLockGlobal();
    LoadCustomFont(alloc, "s7", &s_fontIndexFilePtrs[0], &s_fontDataFilePtrs[0]);
    LoadCustomFont(alloc, "me", &s_fontIndexFilePtrs[1], &s_fontDataFilePtrs[1]);
    BackgroundLoader::RemoveLockGlobal();
}

void FixMonospaceFontPointers(void* fileData)
{
    if (fileData == NULL)
        return;
    MonospaceFont* font = (MonospaceFont*)fileData;
    font->sjisKeys = (unsigned char*)((intptr_t)font + (intptr_t)font->sjisKeys);
    font->pixelData = (unsigned char*)((intptr_t)font + (intptr_t)font->pixelData);
}

MonospaceFont* GetMonospaceFont(int size)
{
    MonospaceFont* font = NULL;
    switch (size)
    {
    case 8:
        font = s_monospaceFont8;
        break;
    }
    return font;
}

void* GetFontStagingSpace()
{
    return s_stagingSpace;
}

const void* GetMonospaceGlyphBitmap(MonospaceFont* font, const char* sjis)
{
    if (font == NULL)
        return NULL;
    int numEntries;
    const unsigned char* keyLookup;
    int i;
    unsigned char byte0, byte1;
    if (sjis == NULL)
    {
        byte0 = 0;
        byte1 = 0;
    }
    else
    {
        byte0 = sjis[0];
        byte1 = sjis[1];
    }

    numEntries = font->numEntries;
    keyLookup = font->sjisKeys;
    for (i = 0; i < numEntries; keyLookup += 2, i++)
    {
        if (byte0 == keyLookup[0] && byte1 == keyLookup[1])
            return font->pixelData + i * font->stride;
    }

    return NULL;
}

const void* GetMonospaceGlyphBitmap(int size, const char* sjis)
{
    if (sjis == NULL)
        return NULL;

    MonospaceFont* font = GetMonospaceFont(size);
    const void* bitmap = GetMonospaceGlyphBitmap(font, sjis);
    if (bitmap != NULL)
        return bitmap;

    font = func_02094b44(func_02094a00(), size);
    bitmap = GetMonospaceGlyphBitmap(font, sjis);
    return bitmap;
}

int TextManager::AcquireGlyphVRAM(unsigned char* bitfield, unsigned int numBytes)
{
    for (unsigned int byteIdx = 0; byteIdx < numBytes; bitfield++, byteIdx++)
    {
        unsigned char currentByte = *bitfield;
        for (int bit = 0; bit < 8; bit++)
        {
            unsigned char mask = 1 << bit;
            if (!(currentByte & mask))
            {
                *bitfield |= mask;
                return byteIdx * 8 + bit;
            }
        }
    }
    return -1;
}

void TextManager::ReleaseGlyphVRAM(unsigned char* bitfield, int idx)
{
    unsigned int lookupIdx = idx >> 3;
    unsigned int lookupBit = idx & 7;
    bitfield[lookupIdx] &= ~(1 << lookupBit);
}

void TextManager::SetActiveTextBox(TextBox* to)
{
    boxGraphics_.activeBox_ = to;
}

void TextManager::RevertActiveTextBox()
{
    SetActiveTextBox(&mainTextBox_);
}

void TextManager::SetTextureArena(TextureArena* to)
{
    textureArena_ = to;
}

void TextManager::ConfigureForOverworldMessage()
{
    textHSpacing_ = 12;
    textVSpacing_ = 16;
    ConfigureMainTextBox(2, 146, 252, 74);
    voiceSfxEnabled_ = false;
    isWindowVisible_ = false;
    textEffects_ |= 2;
}

void TextManager::ConfigureMainTextBox(int x, int y, int width, int height)
{
    boxCenterX_ = x + (width >> 1);
    boxGraphics_.SetBoxPosition(x, y);
    boxGraphics_.SetBoxSize(width, height);
    textX_ = x;
    textY_ = y + 8;
    viewport_.Set(x, y + 8, x + width, y + height);
}

void TextManager::Initialize()
{
    partySize_ = -1;
    numAlivePlayers_ = -1;
    objRenderer_ = NULL;
    fullSpaceWidth_ = 9;
    unknownQuestData_ = NULL;
    dialogueOptions_.Reset();
    nextYesNoDefault_ = 0;
    memset(glyphVRAMAllocationStatus_, 0, sizeof(glyphVRAMAllocationStatus_));
    cursorObjectsLoadHandle_ = -1;
    cursorObjects_ = NULL;
    cursorMetatiles_ = NULL;
    cursorSpriteList_ = NULL;
    cursorSpriteID_ = 0;
    isCursorAnimationPlaying_ = true;
    cursorLoadStatus_ = 0;
    unknown_2e8_ = 0;
    memset(customStrings_, 0, sizeof(customStrings_));
    combatTextNumber_ = 0;
    memset(customNumbers_, 0, sizeof(customNumbers_));
    voiceSoundEffectTimer_ = 0;
    isManualTextMode_ = false;
    fadeRescaledAlpha_ = 0;
    for (int i = 0; i < 0x80; i++)
    {
        renderGlyphs_[i].Reset();
        glyphRefcounts_[i] = 0;
    }
    chosenQuestionResponse_ = 0;
    unknown_958_ = 0;
    clippingEnabled_ = 0;
    clipWindows_[0].Initialize(0, 0);
    clipWindows_[1].Initialize(0, 1);
    mainTextBox_.Reset();
    speakerTextBox_.Reset();
    boxGraphics_.Reset();
    boxGraphics_.activeBox_ = &mainTextBox_;
    boxGraphics_.SetBoxPosition(0, 128);
    boxGraphics_.SetBoxSize(256, 64);
    isWindowVisible_ = true;
    textureArena_ = NULL;
    isUsingBGRenderer_ = false;
    ResetTextBGLayers();
    unknownSkipTagFlag_ = true;
    unknown_994_ = -1;
    unknown_19bc_ = false;
    voiceSfxEnabled_ = true;
    speakerVoiceType_ = 0;
    voicePlaybackState_ = 0;
    isVerticalScrollInProgress_ = false;
    unknown_19b5_ = 0;
    pauseType_ = 0;
    textColor_ = 0x7fff;
    unknownGyouParameter_ = 3;
    numAllocatedGlyphs_ = 0;
    waitDurationQueueConsumptionIndex_ = 0;
    waitDurationQueueInsertionIndex_ = 0;
    RecordWaitTimeValue(0, -1);
    isCentered_ = false;
    viewport_.left = 0;
    viewport_.top = 0;
    viewport_.right = 256;
    viewport_.bottom = 192;
    viewport_.Set(0, 136, 256, 192);
    isViewportInUse_ = true;
    textX_ = 0;
    textY_ = 136;
    textHSpacing_ = 12;
    textVSpacing_ = 16;
    nextPageCursorBlinkTimer_ = 0;
    isNextPageCursorVisibleThisFrame_ = false;
    verticalScrollAmount_ = 0;
    npcID_ = -1;
    prevNPCRotation_ = 0;
    boxCenterX_ = 128;
    memset(unknown_95c_, 0, sizeof(unknown_95c_));
    memset(unknown_97c_, 0, sizeof(unknown_97c_));
    finishedProcessingSpeaker_ = 1;
    memset(speakerName_, 0xff01, sizeof(speakerName_));
    memset(speakerAsciiName_, 0, sizeof(speakerAsciiName_));
    speakerNameLength_ = 0;
    speakerNameWidth_ = 0;
    preventBoxClose_ = false;
    maybeQuestID_ = -1;
    voiceVolumeTable_[0] = voiceVolumeTable_[1] = voiceVolumeTable_[2]
        = voiceVolumeTable_[3] = 127;
    fontSize_ = 8;
    textEffects_ = 0;
    acceptLInput_ = false;
    acceptRInput_ = false;
    isBoxPersistent_ = 0;
    isUsingBGRenderer_ = false;
    unknown_19ce_ = false;
    func_020bc078(&s_unknownSoundObject);
    autoTimerPaused_ = 0;
    overrideAutoParameter_ = -1;
    fontID_ = 1;
    isWindowVisible_ = false;
}

void TextManager::Destroy()
{
    boxGraphics_.Destroy();
    Close();
    Cleanup();
    objRenderer_ = NULL;
}

void TextManager::DestroyRenderGlyphs()
{
    memset(glyphVRAMAllocationStatus_, 0, sizeof(glyphVRAMAllocationStatus_));
    numAllocatedGlyphs_ = 0;
    for (int i = 0; i < 0x80; i++)
    {
        renderGlyphs_[i].Destroy();
        glyphRefcounts_[i] = 0;
    }
    verticalScrollAmount_ = 0;
    pauseType_ = 0;
    voiceSfxEnabled_ = false;
    isVerticalScrollInProgress_ = false;
}

void TextManager::ResetBoxes()
{
    boxGraphics_.ResetBoxStatus();
    boxGraphics_.activeBox_ = &speakerTextBox_;
    boxGraphics_.ResetBoxStatus();
    boxGraphics_.activeBox_ = &mainTextBox_;
    isWindowVisible_ = false;
    nextPageCursorBlinkTimer_ = 0;
    isNextPageCursorVisibleThisFrame_ = false;
    unknown_19bd_ = false;
    npcID_ = -1;
    prevNPCRotation_ = 0;
}

void TextManager::ResetTextBGLayers()
{
    pauseType_ = 0;
    maybeMasterEnable_ = 0;
    if (isUsingBGRenderer_)
    {
        isUsingBGRenderer_ = false;
        StagingSpace* stagingSpace = s_stagingSpace;
        memset(stagingSpace, 0, sizeof(StagingSpace));
        StageMemoryToVRAM(VRAMSubregion_MainBG2Screen, 
            stagingSpace->backgroundIndexBuffer, 0, 0x800, true, false);
        StageMemoryToVRAM(VRAMSubregion_MainBG3Screen, 
            stagingSpace->backgroundIndexBuffer, 0, 0x800, true, false);
        void* bg1screen = (void*)GetMainBG1ScreenBase();
        if (bg1screen != NULL)
            memset(bg1screen, 0, 0x800);
        BG2OFS = 0;
        // set enabled layers: enable bg0, bg1, obj, disable bg2, bg3
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1300;
    }
    if (objRenderer_ != NULL)
        objRenderer_->RequestClose();
    objRenderer_ = NULL;
}

void TextManager::Cleanup()
{
    DestroyRenderGlyphs();
    ResetTextBGLayers();
    ResetBoxes();
}

void TextManager::Close()
{
    isUsingBGRenderer_ = false;
    numAllocatedGlyphs_ = 0;
    for (int i = 0; i < 0x80; i++)
    {
        renderGlyphs_[i].Destroy();
        glyphRefcounts_[i] = 0;
    }
    ResetTextBGLayers();
    boxGraphics_.ResetBoxStatus();
    boxGraphics_.activeBox_ = &speakerTextBox_;
    boxGraphics_.ResetBoxStatus();
    boxGraphics_.activeBox_ = &mainTextBox_;
    isWindowVisible_ = false;
    npcID_ = -1;
    prevNPCRotation_ = 0;
}

void TextManager::InitializeRenderGlyphs()
{
    if (textureArena_ != NULL)
        RenderGlyph::s_paletteBase = textureArena_->GetPaletteVRAMOffset();
    
    static const unsigned short glyphPalette[] =
    {
        0x0000, 0x18c6, 0x18c6, 0x7fff,
        0x0f0a, 0x0f0a, 0x56b5, 0x6b5a,
        0x7fff, 0x7fff, 0x7fff, 0x7fff,
        0x7fff, 0x14a5, 0x0000, 0x7fff
    };

    StageMemoryToVRAM(VRAMSubregion_TexturePalette,
        glyphPalette, RenderGlyph::s_paletteBase, 0x20, true, true);
    for (int i = 0; i < 0x80; i++)
    {
        renderGlyphs_[i].Destroy();
        glyphRefcounts_[i] = 0;
    }
    RefreshGraphics(false);
}

void TextManager::LoadCursorGraphics()
{
    if (cursorObjectsAllocator_ == NULL)
        return;
    
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (cursorLoadStatus_ == 0)
    {
        if (cursorObjects_ == NULL)
        {
            GrottoStruct* grotto = GameState::GetInstance()->GetGrottoStruct();
            if (grotto == NULL || grotto->unknown_0 == 0 || grotto->unknown_2 != 0)
            {
                cursorObjectsLoadHandle_ = loader->QueueLoadFileInGP2(
                    "data/ani/obj_tm.gp2", "obj_tm_<LG>.pac", NULL);
                cursorLoadStatus_++;
            }
        }
    }
    else if (cursorLoadStatus_ == 1)
    {
        if (loader->GetTaskStatus(cursorObjectsLoadHandle_) != 0)
        {
            cursorObjectsAllocator_->Reset();
            cursorObjects_ = (OBJSpriteSet*)cursorObjectsAllocator_->Allocate(sizeof(OBJSpriteSet));
            cursorMetatiles_ = (OBJSpriteSet::Metatile*)cursorObjectsAllocator_->Allocate(6 * sizeof(OBJSpriteSet::Metatile));
            cursorSpriteList_ = (OBJSpriteSet::List*)cursorObjectsAllocator_->Allocate(sizeof(OBJSpriteSet::List));
            if (cursorObjects_ != NULL && cursorMetatiles_ != NULL && cursorSpriteList_ != NULL)
            {
                cursorObjects_->Reset();
                for (unsigned short i = 0; i < 6; i++)
                    cursorMetatiles_[i].Reset();
                cursorSpriteList_->Reset();
                cursorObjects_->engine_ = 0;
                cursorObjects_->SetMetatiles(cursorMetatiles_, 6);
                cursorObjects_->sprites_ = cursorSpriteList_;
                cursorSpriteID_ = 0;
                
                const char* filename;
                void* pacData;
                unsigned int pacLength;
                loader->GetLoadedFileByID(cursorObjectsLoadHandle_, &pacData, &pacLength);
                int fileCount = GetNumFilesInPAC(pacData);
                for (int i = 0; i < fileCount; i++)
                {
                    unsigned int subfileLength;
                    void* subfile = GetFileInPACByIndex(pacData, i, &filename, &subfileLength);
                    cursorObjects_->LoadFromNitroFile(subfile, subfileLength, cursorObjectsAllocator_);
                }
            }
            loader->RemoveTask(cursorObjectsLoadHandle_);
            cursorObjectsLoadHandle_ = -1;
            cursorLoadStatus_++;
        }
    }
    else if (cursorLoadStatus_ == 2)
    {
        if (cursorObjects_ == NULL || cursorSpriteList_ == NULL)
        {
            cursorObjects_ = NULL;
            cursorMetatiles_ = NULL;
            cursorSpriteList_ = NULL;
            cursorSpriteID_ = 0;
            cursorObjectsLoadHandle_ = -1;
            cursorLoadStatus_ = 0;
        }
    }
}

void TextManager::UpdatePendingMessages(unsigned int minTicks)
{
    InternalUpdatePendingMessages(minTicks);
}

struct TextBoxBounds
{
    short x, y, width, height;

    short Left() const { return x; }
    short Top() const { return y; }

    void Clear()
    {
        x = 0;
        y = 0;
        width = 0;
        height = 0;
    }

    void SetBounds(short ax, short ay, short aw, short ah)
    {
        x = ax;
        y = ay;
        width = aw;
        height = ah;
    }
};

static void DrawTextBoxBorderTile(BGTextUIControl* renderer, short x, short y, int idx)
{
    if (renderer == NULL)
        return;
    const unsigned char* tileBase = s_windowBorderTiles;
    unsigned int offset = idx * 32;
    tileBase += offset;
    renderer->BlitBitmap4Bit(tileBase, x, y, 8, 8, 0xf0, 0x0f);
}

static void DrawTextBoxBorder2D(BGTextUIControl* renderer, const TextBoxBounds* bounds)
{
    if (renderer == NULL || bounds == NULL)
        return;
    // inline accessors necessary for register allocation
    short left = bounds->Left();
    short top = bounds->Top();
    short right = left + bounds->width;
    short bottom = top + bounds->height;
    top -= renderer->topTile_ * 8;
    bottom -= renderer->topTile_ * 8;
    right -= 8;
    bottom -= 8;
    if (left < 0 || top < 0 || bottom < 0 || right < 0) return;
    for (short x = left + 8; x < right; x += 8)
        DrawTextBoxBorderTile(renderer, x, top, WindataTile_WindowBorder_Top);
    for (short x = left + 8; x < right; x += 8)
        DrawTextBoxBorderTile(renderer, x, bottom, WindataTile_WindowBorder_Bottom);
    for (short y = top + 8; y < bottom; y += 8)
        DrawTextBoxBorderTile(renderer, left, y, WindataTile_WindowBorder_Left);
    for (short y = top + 8; y < bottom; y += 8)
        DrawTextBoxBorderTile(renderer, right, y, WindataTile_WindowBorder_Right);
    DrawTextBoxBorderTile(renderer, left, top, WindataTile_WindowBorder_TopLeft);
    DrawTextBoxBorderTile(renderer, right, top, WindataTile_WindowBorder_TopRight);
    DrawTextBoxBorderTile(renderer, left, bottom, WindataTile_WindowBorder_BottomLeft);
    DrawTextBoxBorderTile(renderer, right, bottom, WindataTile_WindowBorder_BottomRight);
}

static void DrawTextBoxBackground(unsigned short* tileBuffer, const TextBoxBounds* bounds, int boxStyle)
{
    if (tileBuffer == NULL || bounds == NULL)
        return;

    if (bounds->width == 0 || bounds->height == 0)
        return;

    short left = bounds->Left();
    short top = bounds->Top();
    short right = left + bounds->width;
    short bottom = top + bounds->height;

    static const unsigned char tileCornerStyleLookup[25] =
    {
        0x19, 0x1b, 0x1e, 0x20, 0x1a, 0x1f, 0x1c, 0x1d,
        0x19, 0x1b, 0x24, 0x25, 0x1a, 0x14, 0x1c, 0x1d,
        0x21, 0x23, 0x26, 0x27, 0x22, 0x14, 0x1c, 0x1d,
        0
    };

    const unsigned char* tileLookup = tileCornerStyleLookup + 8 * boxStyle;
    left >>= 3;
    top >>= 3;
    right >>= 3;
    bottom >>= 3;
    short topRow = top * 32;
    short bottomRow = bottom * 32;
    int tileBaseIndex = WindataTile_WindowBackground - 1;
    *(tileBuffer + topRow + left) = tileLookup[0] - tileBaseIndex;
    *(tileBuffer + topRow + right) = tileLookup[1] - tileBaseIndex;
    *(tileBuffer + bottomRow + left) = tileLookup[2] - tileBaseIndex;
    *(tileBuffer + bottomRow + right) = tileLookup[3] - tileBaseIndex;
    for (short x = left + 1; x < right; x++)
    {
        *(tileBuffer + topRow + x) = tileLookup[4] - tileBaseIndex;
        *(tileBuffer + bottomRow + x) = tileLookup[5] - tileBaseIndex;
    }
    for (short y = top + 1; y < bottom; y++)
    {
        short row = y * 32;
        *(tileBuffer + row + left) = tileLookup[6] - tileBaseIndex;
        *(tileBuffer + row + right) = tileLookup[7] - tileBaseIndex;
    }
    for (short y = top + 1; y < bottom; y++)
    {
        short row = y * 32;
        for (short x = left + 1; x < right; x++)
            *(tileBuffer + row + x) = 1;
    }
}

static void ClearGlyphTextureVRAM(TextureArena* arena)
{
    void* staging = AllocateVRAMStagingMemory(0x80 * 96);
    if (staging == NULL)
        return;
    
    unsigned int vramOffset = (unsigned short)arena->GetImageHandle() << 3;
    memset(staging, 0, 0x80 * 96);
    StageMemoryToVRAM(VRAMSubregion_TextureImage,
        staging, vramOffset, 0x80 * 96, true, false);
    FreeVRAMStagingMemory(staging);
}

void TextManager::RefreshGraphics(bool arg)
{
    if (isUsingBGRenderer_)
    {
        int shakeX, shakeY;
        GetBoxShakeOffset(&shakeX, &shakeY);
        ClearBGRenderer(bgRenderer_);

        BGTextUIControl* ui = bgRenderer_;
        unsigned char* pixelBuffer = ui->charBuffer_;
        if (pixelBuffer != NULL)
        {
            ui->charBuffer_ = pixelBuffer; // wtf?
            isUsingBGRenderer_ = false;
            InternalDraw(true);
            isUsingBGRenderer_ = true;
            if (isBoxShakeInProgress_)
                firstGlyphToDraw_ = 0;

            TextBoxBounds mainBoxBounds, speakerBoxBounds, optionBoxBounds;
            mainBoxBounds.Clear();
            speakerBoxBounds.Clear();
            optionBoxBounds.Clear();

            if ((maybeMasterEnable_ && isWindowVisible_) || isBoxPersistent_)
            {
                if (isWindowVisible_)
                {
                    ConfigureMainTextBox(2, 116, 252, 74);
                    mainBoxBounds.SetBounds(shakeX + 2, shakeY + 116, 252, 74);
                    DrawTextBoxBorder2D(bgRenderer_, &mainBoxBounds);
                    mainBoxBounds.SetBounds(2, 116, 252, 74);
                }

                if (hasSpeaker_ && speakerIdentified_)
                {
                    BoxGraphics3D* substruct = &boxGraphics_;
                    substruct->activeBox_ = &speakerTextBox_;
                    if (substruct->IsBoxActive())
                    {
                        short boxX, boxY, boxW, boxH;
                        substruct->GetBoxPosition(&boxX, &boxY);
                        substruct->GetBoxSize(&boxW, &boxH);

                        speakerBoxBounds.SetBounds(boxX + shakeX, boxY + shakeY, boxW, boxH);
                        DrawTextBoxBorder2D(bgRenderer_, &speakerBoxBounds);
                        speakerBoxBounds.SetBounds(boxX, boxY, boxW, boxH);
                    }
                    substruct->activeBox_ = &mainTextBox_;
                }

                if (pauseType_ == 6 && isDialogueOptionMenuActive_ && dialogueOptions_.visible_)
                {
                    optionBoxBounds.SetBounds(dialogueOptions_.textBox_.x,
                        dialogueOptions_.textBox_.y,
                        dialogueOptions_.textBox_.width,
                        dialogueOptions_.textBox_.height);
                    DrawTextBoxBorder2D(bgRenderer_, &optionBoxBounds);
                }
            }

            BGTextUIControl* elt = bgRenderer_;
            if (elt != NULL)
            {
                short i;
                short tileX = elt->leftTile_;
                short tileY = elt->topTile_;
                short numTilesX = elt->widthInTiles_;
                int vramOffset = (tileX + 32 * tileY) * 32;
                const unsigned char* source;
                short numTilesY = elt->heightInTiles_;
                source = elt->charBuffer_;
                for (i = 0; i < numTilesY; i++)
                {
                    int rowSize = numTilesX * 32;
                    StageMemoryToVRAM(VRAMSubregion_MainBG3Character,
                        source, vramOffset, rowSize, true, false);
                    source += rowSize;
                    vramOffset += 32 * 32;
                }
            }

            int oldShakeX = nextShakeX_;
            int oldShakeY = nextShakeY_;
            BG2OFS = ((-oldShakeX) & 0x1ff) | (((-oldShakeY) << 16) & 0x1ff0000);
            nextShakeX_ = shakeX;
            nextShakeY_ = shakeY;

            if (pauseType_ != 1 && pauseType_ != 0)
            {
                memset(s_stagingSpace->backgroundIndexBuffer, 0, 0x800);
                if ((maybeMasterEnable_ && isWindowVisible_) || isBoxPersistent_)
                {
                    if (isWindowVisible_)
                    {
                        unsigned short* windowTiles = s_stagingSpace->backgroundIndexBuffer;
                        DrawTextBoxBackground(windowTiles, &mainBoxBounds, 0);
                        DrawTextBoxBackground(windowTiles, &speakerBoxBounds, 1);
                        DrawTextBoxBackground(windowTiles, &optionBoxBounds, 2);
                        StageMemoryToVRAM(VRAMSubregion_MainBG2Screen,
                            windowTiles, 0, sizeof(s_stagingSpace->backgroundIndexBuffer), true, false);
                    }
                }

                if (!isWindowVisible_)
                    StageMemoryToVRAM(VRAMSubregion_MainBG2Screen,
                        s_stagingSpace->backgroundIndexBuffer, 0,
                        sizeof(s_stagingSpace->backgroundIndexBuffer),
                        true, false);
                
                if (startTextPosition_ == currentTextPosition_ || maybeMasterEnable_ == 0)
                {
                    StagingSpace* stagingSpace = s_stagingSpace;
                    for (unsigned short i = 0; i < 0x100; i++)
                        stagingSpace->textBorderIndexBuffer[i] = 0;
                    for (unsigned short i = 0x100; i < 0x300; i++)
                        stagingSpace->textBorderIndexBuffer[i] = i;
                    StageMemoryToVRAM(VRAMSubregion_MainBG3Screen,
                        stagingSpace->textBorderIndexBuffer, 
                        0, sizeof(stagingSpace->textBorderIndexBuffer), true, false);
                }
            }
            // switch off BG1 display, switch the others on
            DISPCNT = (DISPCNT & ~0x1f00) | 0x1d00;
        }

        FreeVRAMStagingMemory(bgRenderer_->charBuffer_);

        if (maybeMasterEnable_ == 0)
        {
            DestroyRenderGlyphs();
            ResetTextBGLayers();
            ResetBoxes();
        }
    }
    if (unknown_19ce_ && lastFrameTextPosition_ == 0)
        ClearGlyphTextureVRAM(textureArena_);

    for (int i = 0; i < 2; i++)
        clipWindows_[i].SetEnabled(false);

    if (arg && maybeMasterEnable_ == 0)
        return;

    if (textureArena_ != NULL)
    {
        RenderGlyph* rglyph;
        for (int i = 0; i < 0x80; i++)
        {
            if (glyphRefcounts_[i] == 0)
                continue;
            rglyph = &renderGlyphs_[i];
            if (!rglyph->vramUploadPending)
                continue;
            if (isUsingBGRenderer_ || unknown_19ce_)
                rglyph->vramUploadPending = false;
            else
            {
                textureArena_->Restore();
                rglyph->UploadToVRAM();
                textureArena_->Save();
            }
            ReleaseGlyphVRAM(glyphVRAMAllocationStatus_, rglyph->bitAllocationIndex);
        }
    }

    if (mainTextBox_.status >= 2)
    {
        clipWindows_[0].SetBoundsXYWH(4, 118, 248, 70);
        if (clippingEnabled_)
            clipWindows_[0].SetEnabled(true);
    }

    if (dialogueOptions_.textBox_.status >= 2)
    {
        clipWindows_[1].SetBoundsXYWH(dialogueOptions_.textBox_.x + 2,
            dialogueOptions_.textBox_.y + 2,
            dialogueOptions_.textBox_.width - 4,
            dialogueOptions_.textBox_.height - 4);
        if (clippingEnabled_)
            clipWindows_[1].SetEnabled(true);
    }

    for (int i = 0; i < 2; i++)
        clipWindows_[i].Apply();
}

void TextManager::CreateTextBoxGraphics()
{
    boxGraphics_.Create();
}

void TextManager::LoadTextBoxGraphics(SafeAllocator *alloc, const void *data)
{
    boxGraphics_.LoadFromFile(alloc, data);
}

bool TextManager::TryAdvanceMessage()
{
    if (maybeMasterEnable_ == 0)
        return true;
    if (isBoxShakePending_ == 0 && isBoxShakeInProgress_)
        return false;

    unsigned short allowedKeys = KEY_X | KEY_A | KEY_B;
    if (acceptLInput_)
        allowedKeys |= KEY_L;
    if (acceptRInput_)
        allowedKeys |= KEY_R;

    bool anyInput = false;
    if (g_keyManager.TestKeysPressed(allowedKeys))
        anyInput = true;
    if (g_keyManager.TestKeysPressed(KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))
        anyInput = true;
    if (g_touchInput.released_ && g_touchInput.prevTimeHeld_ < 20)
        anyInput = true;

    if (GetNextWord() == ControlWord_PageT)
    {
        unsigned int dt = GameState::GetInstance()->GetTickCount();
        if (pageTTimer_ != 0)
        {
            if (pageTTimer_ <= dt)
            {
                pageTTimer_ = 0;
                anyInput = true;
            }
            else
                pageTTimer_ -= dt;
        }
    }

    if (!anyInput)
        return false;

    switch (pauseType_)
    {
    case 0: // waiting for A, final page
        if (preventBoxClose_)
            return false;
        if (GetNextWord() == ControlWord_EndRTurn)
        {
            void* npc = func_0203dce4(func_0203cf4c(), npcID_);
            if (npc != NULL)
                func_02040af0(npc, prevNPCRotation_);
        }
        return true;
    case 1: // waiting for A, not final page
        nextPageCursorBlinkTimer_ = 0;
        isNextPageCursorVisibleThisFrame_ = false;
        bgVRAMClearNeeded_ = true;
        firstGlyphToDraw_ = 0;
        lastFrameTextPosition_ = 0;
        voiceSoundEffectTimer_ = 0;
        ReleaseMainMessageGlyphs();
        pauseType_ = 5;
        LoadNextPage();
        if (!silentPageAdvance_)
            func_0205eaa0(&data_02108760, 1, NULL);
        break;
    case 3:
        unknown_19bd_ = false;
        break;
    case 2: // pad-wait or pad-wait-no-cursor
        if (GetNextWord() == ControlWord_PadWaitNoCursor)
        {
            while (currentTextPosition_ < messageGlyphHandlesWritePosition_)
            {
                unsigned short nextWord = messageGlyphHandles_[currentTextPosition_];
                if (IsNextCharacterControlAlt(&nextWord))
                {
                    int numExtraWords = GetControlWordNumExtraWords(&nextWord);
                    if (numExtraWords != 0)
                    {
                        currentTextPosition_ += numExtraWords;
                        currentTextPosition_++;
                        continue;
                    }
                    if (nextWord == ControlWord_End || nextWord == ControlWord_Close)
                        break;
                    if (nextWord == ControlWord_RTurn)
                    {
                        currentNPCRotation_ = prevNPCRotation_;
                        isNPCTurning_ = true;
                        UpdateNPCTurn(1);
                    }
                    else if (nextWord == ControlWord_SlashQuest)
                    {
                        if (unknownQuestData_ != NULL)
                            func_0208beb4(unknownQuestData_);
                    }
                }
                currentTextPosition_++;
            }
            StopVoiceSoundEffect();
            pauseType_ = 0;
            Cleanup();
        }
        else
        {
            if (!silentPageAdvance_)
                func_0205eaa0(&data_02108760, 1, 0);
            ResumeTextScroll();
            voiceSoundEffectTimer_ = 0;
        }
        break;
    }
    return false;
}

int TextManager::GetControlWordNumExtraWords(const void* text) const
{
    int numExtraWords = 0;

    unsigned short word;
    memcpy(&word, text, 2);
    if (!IsNextCharacterControlAlt(&word))
        return numExtraWords;
    switch (word)
    {
    case ControlWord_X:
    case ControlWord_Y:
    case ControlWord_W:
    case ControlWord_H:
        numExtraWords = 1;
        break;
    case ControlWord_XY:
    case ControlWord_WH:
        numExtraWords = 2;
        break;
    }
    return numExtraWords;
}

bool TextManager::IsNextCharacterControlAlt(const void* text) const
{
    unsigned short word;
    memcpy(&word, text, 2);
    if ((word & 0xff00) == 0xff00)
        return true;
    return false;
}

void TextManager::ResumeTextScroll()
{
    pauseType_ = 5;
    currentTextPosition_++;
}

void TextManager::Update(unsigned int numTicks)
{
    InternalUpdate(numTicks);
}

void TextManager::Draw()
{
    if (objRenderer_ != NULL)
    {
        if (objRenderer_->BeginRender() != NULL)
        {
            InternalDraw(false);
            objRenderer_->EndRender();
            objRenderer_->FreeStagingMemory();
        }
    }
    else
        InternalDraw(false);
}

void TextManager::DrawDialogueOptions(bool use2D)
{
    if (pauseType_ == 6 && isDialogueOptionMenuActive_)
        dialogueOptions_.Draw(use2D);
}

static void GetCursorDrawPosition(const BGTextUIControl* elt, short* outX, short* outY)
{
    if (elt == NULL)
        return;
    short width = elt->widthInTiles_;
    short left = elt->leftTile_;
    short height = elt->heightInTiles_;
    width *= 8;
    left *= 8;
    height *= 8;
    *outX = left + (width >> 1);
    *outY = height - 10;
}

void TextManager::DrawBlinkingCursor(bool use2D)
{
    if (pauseType_ == 1 || pauseType_ == 3 || pauseType_ == 2)
    {
        if (!isNextPageCursorPresent_)
            return;
        if (use2D)
        {
            short x, y;
            GetCursorDrawPosition(bgRenderer_, &x, &y);
            int left = x - 3;
            int top = y;
            int right = x + 4;
            int bottom = y + 4;
            bgRenderer_->FillRectangle2(0, left, top, right, bottom);
        }
    }
    if (isNextPageCursorVisibleThisFrame_ != true)
        return;
    
    if (use2D)
    {
        short baseX, baseY;
        GetCursorDrawPosition(bgRenderer_, &baseX, &baseY);
        if (nextPageCursorBlinkTimer_ > 15)
        {
            for (short scanline = 0; scanline < 4; scanline++)
                bgRenderer_->FillRectangle2(15, 
                    baseX - (3 - scanline), baseY + scanline,
                    baseX + (4 - scanline), baseY + scanline + 1);
        }
        return;
    }

    short boxWidth = mainTextBox_.width;
    short boxHeight = mainTextBox_.height;
    int cursorXMiddle = mainTextBox_.x + (boxWidth >> 1);
    int cursorYBottom = mainTextBox_.y + boxHeight - 3;
    if (objRenderer_ != NULL)
    {
        if (nextPageCursorBlinkTimer_ > 15)
        {
            int cursorTop = boxHeight - 8;
            for (short scanline = 0; scanline < 4; scanline++)
                objRenderer_->FillRectangle(15,
                (boxWidth >> 1) - (3 - scanline), cursorTop + scanline, 
                (4 - scanline) + (boxWidth >> 1), cursorTop + scanline + 1);
        }
    }
    else
    {
        GXFIFO_MATRIX_PUSH = 0;
        GXFIFO_VERTEX_COLOR = 0x7fff;
        // texture size 16x16
        GXFIFO_TEXIMAGE_PARAMS = (1 << 20) | (1 << 23);
        // show front & back, alpha = 31, polygon ID 0x3e = 62
        GXFIFO_POLYGON_ATTRIBUTES = 0x3e1f00c0;
        GXFIFO_MATRIX_PUSH = 0;
        GXFIFO_MATRIX_TRANSLATE = cursorXMiddle << 12;
        GXFIFO_MATRIX_TRANSLATE = cursorYBottom << 12;
        GXFIFO_MATRIX_TRANSLATE = MAKEFIX32(1024);
        GXFIFO_MATRIX_SCALE = MAKEFIX32(6);
        GXFIFO_MATRIX_SCALE = MAKEFIX32(6);
        GXFIFO_MATRIX_SCALE = MAKEFIX32(1);
        GXFIFO_POLYGON_BEGIN = 0;
        GXFIFO_VERTEX_16 = 0 | 0;
        GXFIFO_VERTEX_16 = 0;
        GXFIFO_VERTEX_16 = (0xf000 << 16) | 0xf000;
        GXFIFO_VERTEX_16 = 0;
        GXFIFO_VERTEX_16 = (0xf000 << 16) | 0x1000;
        GXFIFO_VERTEX_16 = 0;
        GXFIFO_POLYGON_END = 0;
        GXFIFO_MATRIX_POP = 1;
        GXFIFO_MATRIX_POP = 1;
    }
}

void TextManager::GetLineCenteringOffsets(int *outXs, int *outYs) const
{
    InternalGetLineCenteringOffsets(outXs, outYs);
}

static inline void WriteControlWord(char** ppText, int control)
{
    unsigned short u16ctrl = control;
    *((*ppText)++) = u16ctrl;
    *((*ppText)++) = u16ctrl >> 8;
}

void TextManager::ConvertFormatTagsAndSpecialCharacters(const char* in, char* out)
{
    if (in == NULL || out == NULL)
        return;

    in = HandleImmediateBoxTags(in);
    while (true)
    {
        if (*in == 0)
            break;
        char ch0 = in[0];
        char ch1 = in[1];
        if ((ch0 == '\\' && ch1 == 'n') || (ch0 == '\r' && ch1 == '\n'))
        {
            WriteControlWord(&out, ControlWord_LineBreak);
            in += 2;
            continue;
        }
        if (ch0 == '\n')
        {
            WriteControlWord(&out, ControlWord_LineBreak);
            in += 1;
            continue;
        }
        if (ch0 == '<')
        {
            bool processedTag = true;
            const char* tagEnd = strchr(in, '>');
            if (tagEnd == NULL)
                break;
            const char* afterTagEnd = tagEnd + 1;
            if (CaseInsensitiveDoesStringBeginWith(in + 1, "TIME="))
            {
                int timeArg = func_02005a94(in + 6);
                if (timeArg < 0)
                    timeArg = 0;
                RecordWaitTimeValue(timeArg);
                WriteControlWord(&out, ControlWord_Time);
            }
            else
                processedTag = false;

            if (processedTag)
            {
                in = afterTagEnd;
                continue;
            }
        }

        *out++ = *in++;
    }
    WriteControlWord(&out, ControlWord_End);
}

const char* TextManager::HandleImmediateBoxTags(const char* in)
{
    bool moreToGo = true;
    while (moreToGo)
    {
        if (CaseInsensitiveDoesStringBeginWith(in, "<RECT="))
        {
            bool prematureEnd = false;
            int readOffset = 6;
            int tagLength = 6;
            while (in[tagLength] != '>')
            {
                if (in[tagLength] == 0)
                    return in + tagLength;
                tagLength++;
            }

            int rectX = func_02005a94(in + readOffset);
            while (in[readOffset] != ',')
            {
                if (in[readOffset] == '>')
                {
                    in += readOffset + 1;
                    prematureEnd = true;
                    break;
                }
                readOffset++;
            }
            if (prematureEnd)
                return in;

            readOffset++;
            int rectY = func_02005a94(in + readOffset);
            while (in[readOffset] != ',')
            {
                if (in[readOffset] == '>')
                {
                    in += readOffset + 1;
                    prematureEnd = true;
                    break;
                }
                readOffset++;
            }
            if (prematureEnd)
                return in;

            readOffset++;
            int rectW = func_02005a94(in + readOffset);
            while (in[readOffset] != ',')
            {
                if (in[readOffset] == '>')
                {
                    in += readOffset + 1;
                    prematureEnd = true;
                    break;
                }
                readOffset++;
            }
            if (prematureEnd)
                return in;

            readOffset++;
            int rectH = func_02005a94(in + readOffset);

            if (rectX < 0)
                rectX = 0;
            if (rectX > 256)
                rectX = 256;
            if (rectY < 0)
                rectY = 0;
            if (rectY > 192)
                rectY = 192;
            if (rectW < 0)
                rectW = 256 - rectX;
            if (rectW > 256)
                rectW = 256 - rectX;
            if (rectH < 0)
                rectH = 192 - rectY;
            if (rectH > 192)
                rectH = 192 - rectY;
            ConfigureMainTextBox(rectX, rectY, rectW, rectH);
            in += tagLength + 1;
        }
        else if (CaseInsensitiveDoesStringBeginWith(in, "<WIN>"))
        {
            isWindowVisible_ = false;
            in += 5;
        }
        else if (CaseInsensitiveDoesStringBeginWith(in, "<CEN>"))
        {
            isCentered_ = true;
            in += 5;
        }
        else if (CaseInsensitiveDoesStringBeginWith(in, "<MOJI="))
        {
            int readOffset = 6;
            int tagLength = 6;
            while (in[tagLength] != '>')
            {
                if (in[tagLength] == 0)
                    return in + tagLength;
                tagLength++;
            }
            int mojiArg1 = func_02005a94(in + readOffset);
            if (mojiArg1 <= 0)
                mojiArg1 = 12;
            while (in[readOffset] != ',')
            {
                if (in[readOffset] == '>')
                {
                    in += readOffset + 1;
                    break;
                }
                readOffset++;
            }
            readOffset++;
            int mojiArg2 = func_02005a94(in + readOffset);
            if (mojiArg2 <= 0)
                mojiArg2 = 16;
            textHSpacing_ = mojiArg1;
            textVSpacing_ = mojiArg2;
            in += tagLength + 1;
        }
        else if (CaseInsensitiveDoesStringBeginWith(in, "<SKIP="))
        {
            unknownSkipTagFlag_ = false;
            in += 6;
        }
        else
            moreToGo = false;
    }
    return in;
}

void TextManager::ClearBGRenderer(BGTextUIControl* element)
{
    element->Reset();
    unsigned char* allocation = (unsigned char*)AllocateVRAMStagingMemory(0x4800);
    if (allocation == NULL)
        return;
    if (bgVRAMClearNeeded_)
    {
        bgVRAMClearNeeded_ = false;
        memset(allocation, 0, 0x4800);
    }
    element->leftTile_ = 0;
    element->topTile_ = 6;
    element->widthInTiles_ = 32;
    element->heightInTiles_ = 18;
    element->charBuffer_ = allocation;
    element->charBufferSize_ = (32 * 18) * 32;
    element->charVramOffset_ = 0;
    element->paletteIndex_ = 0;
    element->textXOffset_ = 0;
    element->textYOffset_ = 0;
    element->hSpacing_ = 8;
    element->vSpacing_ = 8;
    element->hSpacingOverride_ = 8;
    element->vSpacingOverride_ = 8;
}

static void ReloadBGLayers()
{
    // enable obj and BG3, disable the rest
    DISPCNT = (DISPCNT & ~0x1f00) | 0x1100;
    BG2OFS = 0;
    BG3OFS = 0;
    // preserve priority and mosaic, set screen base block = 29, rest 0
    BG1CNT = (BG1CNT & 0x43) | 0x1d00;
    BG2CNT = (BG2CNT & 0x43) | 0x1e00; // screen base block = 30
    BG3CNT = (BG3CNT & 0x43) | 0x1f08; // screen base block = 31, char base block 2

    StagingSpace* stagingSpace = s_stagingSpace;
    const void* windowGraphics = GetGameResources()->paletteData_2c;

    BGLayer layer;
    layer.Reset();
    layer.engine_ = 0;
    layer.bgIndex_ = 3;
    // loads palettes into main BG vram (palette shared across BG0 to 3)
    // layer.Reset() sets the mask of accepted palettes to 0xffff, so all 16 
    // palettes get overwritten by this
    layer.ProcessGraphicsFile(windowGraphics, NULL, 0);

    if (stagingSpace != NULL)
    {
        memset(stagingSpace, 0, 0x1000);
        for (unsigned char i = 0; i < 6; i++)
            StageMemoryToVRAM(VRAMSubregion_MainBG3Character,
                stagingSpace, 0x1000 * i, 0x1000, true, false);
        
        const void* windowBackgroundData = s_windowBorderTiles + 0x280;
        if (windowBackgroundData != NULL)
            StageMemoryToVRAM(VRAMSubregion_MainBG2Character,
                windowBackgroundData, 0x20, 0x900, true, false);
    }

    if (stagingSpace != NULL)
    {
        memset(stagingSpace, 0, 0x1000);
        StageMemoryToVRAM(VRAMSubregion_MainBG2Screen,
            stagingSpace, 0, 0x800, true, false);
        unsigned short* screenBuffer = stagingSpace->textBorderIndexBuffer;
        for (unsigned short i = 0; i < 0x300; i++)
        {
            *screenBuffer = i;
            screenBuffer++;
        }
        StageMemoryToVRAM(VRAMSubregion_MainBG3Screen,
            stagingSpace, 0, 0x800, true, false);
        void* bg1Base = (void*)GetMainBG1ScreenBase();
        if (bg1Base != NULL)
            memset(bg1Base, 0, 0x800);
    }

    // blend between BG2 (box background) and BG0 (3D engine) in a 10:6 ratio
    ColorEffect_ConfigureAlphaBlend(ADDR_BLDCNT, 1 << 2, 1 << 0, 10, 6);
    // set priority, BG3 at the top (priority 0 is highest)
    BG0CNT = (BG0CNT & ~3) | 3;
    BG1CNT = (BG1CNT & ~3) | 2;
    BG2CNT = (BG2CNT & ~3) | 1;
    BG3CNT = (BG3CNT & ~3) | 0;
}

void TextManager::AddMessage(const char* msg, int graphicsMode)
{
    unknown_19bd_ = true;
    ProcessTextContinuation(msg);
    if (!isUsingBGRenderer_ && graphicsMode == 1) // 2d
    {
        nextPageCursorBlinkTimer_ = 0;
        isNextPageCursorVisibleThisFrame_ = false;
        bgVRAMClearNeeded_ = true;
        firstGlyphToDraw_ = 0;
        ReloadBGLayers();
    }
    isUsingBGRenderer_ = false;
    unknown_19ce_ = false;
    if (graphicsMode == 1)
        isUsingBGRenderer_ = true;
    else if (graphicsMode == 1) // ...
        unknown_19ce_ = true;
    if (isUsingBGRenderer_)
    {
        isUsingBGRenderer_ = true;
        nextPageCursorBlinkTimer_ = 0;
        isNextPageCursorVisibleThisFrame_ = false;
        bgVRAMClearNeeded_ = true;
        firstGlyphToDraw_ = 0;
    }
    if (unknown_19ce_)
    {
        lastFrameTextPosition_ = 0;
        ClearGlyphTextureVRAM(textureArena_);
    }
    partySize_ = -1;
    numAlivePlayers_ = -1;
}

void TextManager::ShowMessage(const char *msg, int graphicsMode, int width)
{
    GameState* gs = GameState::GetInstance();
    short probablyItemID = gs->unknown_7f58_;
    Noun itemNoun;
    itemNoun.Reset();
    if (probablyItemID > 0)
    {
        char singular[0x80] = {0};
        char plural[0x80] = {0};
        itemNoun.singularName_ = singular;
        itemNoun.pluralName_ = plural;
        func_020dcf7c(probablyItemID, &itemNoun);
        items_[0] = &itemNoun;
    }
    fontID_ = 1;
    if (msg == NULL)
        return;

    // what's the point of this?!
    int length = func_020d2ff0(msg);
    for (int i = 0; i < length; )
    {
        int copyLength = 0x40;
        char scratch[67] = {0};
        if (length < i + 0x40)
            copyLength = length - i;
        memcpy(scratch, msg + i, copyLength);
        i += copyLength;
    }

    for (int i = 0; i < 4; i++)
    {
        unknownTagSTArray1_[i] = -1;
        unknownTagSTArray2_[i] = 0;
    }
    unknownTagSTArrayIndex_ = 0;
    unknownOtherTagSTArrayIndex_ = 0;
    confirmYesNoWithL_ = true;
    isClosing_ = false;
    closeTimer_ = 0;
    textEffects_ = 0;
    fadeRescaledAlpha_ = 0;
    fontSize_ = 8;

    if (pauseType_ == 3)
        AddMessage(msg, graphicsMode);
    else
    {
        unsigned short indexBufferLength = speakerNameLength_;
        for (unsigned short i = 0; i < indexBufferLength; i++)
            ReleaseGlyphByIndex(speakerName_[i]);

        // bug? this writes 0x01 and not 0xff01
        memset(speakerName_, 0xff01, sizeof(speakerName_));
        memset(speakerAsciiName_, 0, sizeof(speakerAsciiName_));
        hasSpeaker_ = 0;
        speakerIdentified_ = 0;
        speakerNameLength_ = 0;
        speakerNameWidth_ = 0;
        offsetPastSpeakerEnd_ = 0;
        finishedProcessingSpeaker_ = true;
        silentPageAdvance_ = false;
        isManualTextMode_ = false;
        acceptLInput_ = true;
        acceptRInput_ = true;
        voiceVolumeTable_[0] = voiceVolumeTable_[1] =
            voiceVolumeTable_[2] = voiceVolumeTable_[3] = 127;
        func_0205e944(data_02108760, 127);
        memset(glyphVRAMAllocationStatus_, 0, sizeof(glyphVRAMAllocationStatus_));
        memset(fullMessage_, 0, 0x960);
        memset(messageGlyphHandles_, 0, 0x280);
        memset(currentPageMessage_, 0, 0x280);
        unknown_19bd_ = true;
        numAllocatedGlyphs_ = 0;
        for (int i = 0; i < 0x80; i++)
        {
            renderGlyphs_[i].Destroy();
            glyphRefcounts_[i] = 0;
        }
        unknownSkipTagFlag_ = true;
        textHSpacing_ = 12;
        textVSpacing_ = 16;
        textColor_ = 0x7fff;
        unknownGyouParameter_ = 3;
        ConfigureMainTextBox(2, 128, 252, 62);
        speakerTextBox_.Reset();
        isCentered_ = false;
        isWindowVisible_ = true;
        boxCenterX_ = 128;
        verticalScrollAmount_ = 0;
        voiceSoundEffectTimer_ = 0;
        unknown_994_ = -1;
        nextShakeX_ = 0;
        nextShakeY_ = 0;
        chosenQuestionResponse_ = 0;
        unknown_958_ = 0;
        waitDurationQueueConsumptionIndex_ = 0;
        waitDurationQueueInsertionIndex_ = 0;
        pageTParameter_ = 0;
        RecordWaitTimeValue(0, -1);
        isBoxShakeInProgress_ = false;
        boxShakeTimer_ = 30;
        isBoxShakePending_ = 0;
        recoveryFirstFlag_ = false;
        recoverySecondFlag_ = false;
        unknown_19c8_ = 0;
        isJinglePlaying_ = false;
        recoveryAmount_ = 0;
        isUsingBGRenderer_ = false;
        unknown_19ce_ = false;
        bgVRAMClearNeeded_ = false;
        if (graphicsMode == 1)
            isUsingBGRenderer_ = true;
        else if (graphicsMode == 1)
            unknown_19ce_ = true;

        if (isUsingBGRenderer_)
        {
            bgVRAMClearNeeded_ = true;
            firstGlyphToDraw_ = 0;
            ReloadBGLayers();
        }

        if (unknown_19ce_)
        {
            lastFrameTextPosition_ = 0;
            ClearGlyphTextureVRAM(textureArena_);
        }

        char* tempBufferA = scratchBufferA_;
        char* tempBufferB = scratchBufferB_;
        SubstituteValueTags(msg, tempBufferA);
        SubstituteUnsupportedCharacters(tempBufferA, tempBufferB, fontID_);
        SubstituteConditionals(tempBufferB, tempBufferA, fontID_);
        SubstituteNamesAndArticles(tempBufferA, tempBufferB, fontID_);
        SubstituteCaps(tempBufferB, tempBufferA, fontID_);
        SubstituteControlTags(tempBufferA, tempBufferB);
        LoadFirstPage(tempBufferB, width);
        ConfigureMainTextBox(2, 116, 252, 74);
        textX_ = 2;
        textY_ = 126;
        textHSpacing_ = 12;
        textVSpacing_ = 20;
        if (objRenderer_ != NULL)
        {
            OBJTextUI::OBJGraphics* gfx = objRenderer_->GetGraphics();
            if (gfx != NULL)
            {
                gfx->baseX = 2;
                gfx->baseY = 116;
                gfx->width = 252;
                gfx->height = 74;
                objRenderer_->CreateInVRAM(-1);
                if (objRenderer_->BeginRender() != NULL)
                {
                    objRenderer_->DrawTextBoxBorder();
                    objRenderer_->EndRender();
                    objRenderer_->FreeStagingMemory();
                }
            }
        }
        memset(unknown_95c_, 0, sizeof(unknown_95c_));
        memset(unknown_97c_, 0, sizeof(unknown_97c_));
        unknown_994_ = -1;
        unknown_19bc_ = false;
        pauseType_ = 5;
        voiceSfxEnabled_ = true;
        speakerVoiceType_ = 0;
        nextPageCursorBlinkTimer_ = 0;
        isNextPageCursorVisibleThisFrame_ = false;
        unknown_19b5_ = 0;
        fastForward_ = false;
        isNextPageCursorPresent_ = true;
        isVerticalScrollInProgress_ = false;
        for (int i = 0; i < 2; i++)
            clipWindows_[i].SetEnabled(false);
        if (textureArena_ != NULL)
            textureArena_->Reset(); 
    }
    partySize_ = -1;
    numAlivePlayers_ = -1;
    if (probablyItemID > 0)
        gs->unknown_7f58_ = 0;
}

void TextManager::PlayVoiceSoundEffect()
{
    if (voicePlaybackState_ == 1 || !voiceSfxEnabled_)
        return;
    switch (speakerVoiceType_)
    {
    case 0: // default / neutral pitch
        func_0205eaa0(data_02108760, 10, &s_unknownSoundObject);
        break;
    case 1: // male
        func_0205eaa0(data_02108760, 12, &s_unknownSoundObject);
        break; 
    case 2: // female
        func_0205eaa0(data_02108760, 11, &s_unknownSoundObject);
        break;
    }
    voicePlaybackState_ = 1;
}

void TextManager::StopVoiceSoundEffect()
{
    if (voicePlaybackState_ == 0 || !voiceSfxEnabled_)
        return;
    func_0205eabc(data_02108760, &s_unknownSoundObject, 0);
    voicePlaybackState_ = 0;
}

void TextManager::UpdateCursorBlink()
{
    if (pauseType_ == 1 || pauseType_ == 3 || pauseType_ == 2)
    {
        if (isNextPageCursorPresent_)
        {
            nextPageCursorBlinkTimer_++;
            nextPageCursorBlinkTimer_ &= 0x1f;
            isNextPageCursorVisibleThisFrame_ = nextPageCursorBlinkTimer_ > 15;
        }
    }
    else
    {
        nextPageCursorBlinkTimer_ = 0;
        isNextPageCursorVisibleThisFrame_ = false;
    }
}

void TextManager::HandleUnknownInput_02045740()
{
    unknown_958_++;
    unknown_958_ &= 0x1f;
    if (g_keyManager.TestKeysPressed(KEY_UP))
    {
        chosenQuestionResponse_--;
        if (chosenQuestionResponse_ < 0)
            chosenQuestionResponse_ = unknownGyouParameter_ - 1;
        unknown_994_ = chosenQuestionResponse_;
        unknown_958_ = 0;
    }
    else if (g_keyManager.TestKeysPressed(KEY_DOWN))
    {
        chosenQuestionResponse_++;
        if (chosenQuestionResponse_ >= unknownGyouParameter_)
            chosenQuestionResponse_ = 0;
        unknown_994_ = chosenQuestionResponse_;
        unknown_958_ = 0;
    }
}

int TextManager::GetChosenAnswer() const
{
    return chosenQuestionResponse_;
}

void TextManager::RecordWaitTimeValue(int value)
{
    waitDurationQueue_[waitDurationQueueInsertionIndex_] = value;
    waitDurationQueueInsertionIndex_++;
    waitDurationQueueInsertionIndex_ %= 4;
}

void TextManager::RecordWaitTimeValue(int value, int slot)
{
    if (slot == -1)
    {
        for (int i = 0; i < 4; i++)
            waitDurationQueue_[i] = value;
    }
    else
        waitDurationQueue_[slot] = value;
}

void BlitGlyphTo4BitPixelBuffer(int x, int y, const VarWidthGlyph* glyph, unsigned char* dstBuffer,
    int bufferW, int bufferH, unsigned char color, unsigned char fontID)
{
    if (glyph == NULL || dstBuffer == NULL)
        return;
    int sourceOffsetBit = glyph->dataOffset;
    const VarWidthFontDataFile* fontData = s_fontDataFilePtrs[fontID];
    unsigned char colorMaskHigh = color << 4;
    unsigned char colorMaskLow = color & 0x0f;
    int scanlineStride = fontData->bitsPerScanline >> 3;
    char initialBitShift = 7 - (sourceOffsetBit & 7);
    int dstBufferStride = bufferW >> 1;
    for (int srcY = 0; srcY < 12; srcY++)
    {
        char bitShift = initialBitShift;
        const unsigned char* readPtr = fontData->pixelData + (scanlineStride * srcY) + (sourceOffsetBit >> 3);
        int dstY = y + srcY;
        int dstBufferYOffset = dstBufferStride * dstY;
        if (dstY < 0 || bufferH <= dstY)
            continue;

        for (int srcX = 0; srcX < glyph->width; srcX++)
        {
            int dstX = x + srcX;
            if (dstX < 0 || bufferW <= dstX)
                continue;
            if (*readPtr & (1 << bitShift))
            {
                if (dstX & 1)
                {
                    *(dstBuffer + dstBufferYOffset + (dstX >> 1)) &= 0x0f;
                    *(dstBuffer + dstBufferYOffset + (dstX >> 1)) |= colorMaskHigh;
                }
                else
                {
                    *(dstBuffer + dstBufferYOffset + (dstX >> 1)) &= 0xf0;
                    *(dstBuffer + dstBufferYOffset + (dstX >> 1)) |= colorMaskLow;
                }
            }
            bitShift--;
            if (bitShift < 0)
            {
                bitShift = 7;
                readPtr++;
            }
        }
    }
}

int TextManager::AllocateTextGlyph(unsigned char glyphIndex, const VarWidthGlyph* glyph, unsigned char fontID)
{
    if (glyph == NULL)
        return 0;
    
    GlyphPixelBuffer* pixelBufferArray = s_stagingSpace->glyphPixelData;
    unsigned char* refcountArray = glyphRefcounts_;
    RenderGlyph* renderGlyphs = renderGlyphs_;
    int vramSlot = AcquireGlyphVRAM(glyphVRAMAllocationStatus_, sizeof(glyphVRAMAllocationStatus_));
    if (vramSlot < 0)
        return 0;

    for (int i = 0; i < 0x80; i++)
    {
        if (refcountArray[i] != 0)
            continue;
        if (textureArena_ != NULL)
        {
            GlyphPixelBuffer* chosenPixelBuffer = pixelBufferArray + vramSlot;
            RenderGlyph* targetRenderGlyph = renderGlyphs + i;
            bool shadow = false;
            bool outline = false;
            if (!isUsingBGRenderer_)
            {
                memset(chosenPixelBuffer, 0, sizeof(GlyphPixelBuffer));
                if (textEffects_ & 0x80)
                {
                    outline = true;
                    static const short outlineXOffsets[] =
                    {
                        1, 2, 2, 3, 2
                    };
                    static const short outlineYOffsets[] =
                    {
                        2, 1, 3, 2, 2
                    };
                    static const unsigned char outlineColors[] =
                    {
                        1, 1, 1, 1, 15
                    };

                    for (unsigned char j = 0; j < 5; j++)
                        BlitGlyphTo4BitPixelBuffer(outlineXOffsets[j], outlineYOffsets[j],
                            glyph, chosenPixelBuffer->pixels, 16, 16, outlineColors[j], fontID);
                }
                else if (textEffects_ & 2)
                {
                    shadow = true;
                    BlitGlyphTo4BitPixelBuffer(2, 2, glyph, chosenPixelBuffer->pixels, 16, 16, 1, fontID);
                    BlitGlyphTo4BitPixelBuffer(1, 1, glyph, chosenPixelBuffer->pixels, 16, 16, 15, fontID);
                }
                else
                    BlitGlyphTo4BitPixelBuffer(1, 1, glyph, chosenPixelBuffer->pixels, 16, 16, 15, fontID);
            }
        
            targetRenderGlyph->Populate(glyphIndex, glyph, chosenPixelBuffer->pixels, vramSlot,
                textureArena_->GetImageVRAMOffset() + i * 128, fontID);

            if (outline)
                targetRenderGlyph->hasOutline = true;
            if (shadow)
                targetRenderGlyph->hasShadow = true;
        }
        refcountArray[i] = 1;
        return i;
    }
    return 0;
}

int TextManager::GetAllocatedGlyphHandle(const VarWidthGlyph* glyph)
{
    if (glyph == NULL)
        return -1;
    for (int i = 0; i < 0x80; i++)
    {
        if (glyphRefcounts_[i] == 0)
            continue;
        RenderGlyph* rg = &renderGlyphs_[i];
        if (glyph != rg->baseGlyph)
            continue;
        if (textEffects_ & 0x80)
        {
            if (rg->hasOutline)
                return i;
        }
        else if (textEffects_ & 2)
        {
            if (rg->hasShadow)
                return i;
        }
        else
            return i;
    }
    return -1;
}

void TextManager::EnterManualTextMode()
{
    isManualTextMode_ = true;
    numAllocatedGlyphs_ = 0;
    for (int i = 0; i < 0x80; i++)
    {
        renderGlyphs_[i].Destroy();
        glyphRefcounts_[i] = 0;
    }
    if (textureArena_ != NULL)
        textureArena_->Reset();
}

unsigned short TextManager::AllocateTextGlyphs(const char* text, unsigned short* outWords, unsigned char fontID)
{
    if (text == NULL || outWords == NULL)
        return 0;

    char transformedText[512] = {0};
    ConvertFormatTagsAndSpecialCharacters(text, transformedText);
    unsigned short counter = 0;
    int srcIndex = 0;
    int dstIndex = 0;
    if (textureArena_ != NULL)
        textureArena_->Restore();

    while (true)
    {
        if (dstIndex > 0 && outWords[dstIndex - 1] == ControlWord_End)
            break;
        unsigned short controlCopy, control;
        memcpy(&control, transformedText + srcIndex, 2);
        if ((control & 0xff00) == 0xff00)
        {
            memcpy(&controlCopy, transformedText + srcIndex, 2);
            outWords[dstIndex] = controlCopy;
            srcIndex += 2;
            dstIndex++;
            counter++;

            int numExtraWords = GetControlWordNumExtraWords(&controlCopy);
            memcpy(outWords + dstIndex, transformedText + srcIndex, numExtraWords * 2L);
            counter += numExtraWords;
            srcIndex += numExtraWords * 2;
            dstIndex += numExtraWords;
        }
        else
        {
            VarWidthGlyph* glyph = GetNextFontGlyph(transformedText + srcIndex, fontID);
            int glyphIndex = GetNextFontGlyphIndex(transformedText + srcIndex, fontID);
            if (glyph != NULL && glyphIndex >= 0)
            {
                int resourceIndex = GetAllocatedGlyphHandle(glyph);
                if (resourceIndex == -1)
                {
                    outWords[dstIndex] = AllocateTextGlyph(glyphIndex, glyph, fontID);
                    numAllocatedGlyphs_++;
                    numAllocatedGlyphs_ &= 0x7f;
                }
                else
                {
                    unsigned short outputWord = resourceIndex;
                    outWords[dstIndex] = outputWord;
                    if (glyphRefcounts_[outputWord] < 0xff)
                        glyphRefcounts_[outputWord]++;
                }
                srcIndex += glyph->tagLength;
            }
            else
            {
                outWords[dstIndex] = ControlWord_Unknown_ff19;
                srcIndex++;
            }
            dstIndex++;
            counter++;
        }
    }
    if (textureArena_ != NULL)
        textureArena_->Save();
    return counter;
}

void TextManager::DrawAllocatedText(const unsigned short* words, int x, int y, unsigned short color,
    int, int, bool use2D, unsigned char fontID, int lineSpacing)
{
    if (words == NULL || !isManualTextMode_ || words[0] == 0xffff)
        return;

    bool longRepeats = true;
    unsigned short firstWord = words[0];
    for (int j = 1; j < 10; j++)
    {
        if (firstWord != words[j])
        {
            longRepeats = false;
            break;
        }
    }

    if (longRepeats)
        return;

    GXFIFO_MATRIX_PUSH = 0;
    RenderGlyph* glyph;
    unsigned char lastGlyphIndex = 0xff;
    unsigned char defaultSpacing = s_fontSpacingTable[fontID];
    int wordIdx = 0;
    int currentX = x;
    unsigned short thisWord = words[0];
    while (thisWord != ControlWord_End)
    {
        thisWord = words[wordIdx];
        wordIdx++;
        if ((thisWord & 0xff00) == 0xff00)
        {
            if (thisWord == ControlWord_LineBreak)
            {
                currentX = x;
                y += lineSpacing;
                lastGlyphIndex = 0xff;
                continue;
            }
            if (thisWord == ControlWord_Unknown_ff19)
            {
                currentX += defaultSpacing + 1;
                lastGlyphIndex = 0xff;
                continue;
            }
            break;
        }
        if (thisWord >= 0x80)
            break;
        glyph = &renderGlyphs_[thisWord];
        if (glyph->bitAllocationIndex < 0)
            break;
        unsigned char thisGlyphIndex = glyph->indexInFontFile;
        currentX += GetFontGlyphKerning(lastGlyphIndex, thisGlyphIndex, fontID);
        lastGlyphIndex = thisGlyphIndex;
        glyph->drawX = currentX;
        glyph->drawY = y;
        glyph->drawZ = 0;
        if (use2D)
        {
            unsigned char paletteIndex = 15;
            if (color != 0x7fff)
                paletteIndex = 5;
            RenderGlyph2D(bgRenderer_, glyph, currentX, y, paletteIndex);
        }
        else
            glyph->Draw3D(color, NULL, 31);

        if (glyph->baseGlyph != NULL)
            currentX += glyph->baseGlyph->width + 1;
    }
    GXFIFO_MATRIX_POP = 1;
}

int TextManager::MeasureAllocatedText(const unsigned short* wordList, int numWords, unsigned char fontID)
{
    if (wordList == NULL)
        return 0;
    if (numWords < 0)
        return 0;

    unsigned char defaultSpacing = s_fontSpacingTable[fontID];
    int currentLength = 0;
    int maxLength = 0;
    unsigned char lastGlyphIndex = 0xff;

    for (int i = 0; i < numWords; i++)
    {
        unsigned short word = wordList[i];
        if (word == ControlWord_End)
            break;
        else if (word == ControlWord_LineBreak)
        {
            if (maxLength < currentLength)
                maxLength = currentLength;
            currentLength = 0;
            lastGlyphIndex = 0xff;
        }
        else if (word == ControlWord_Unknown_ff19)
        {
            lastGlyphIndex = 0xff;
            currentLength += defaultSpacing + 1;
        }
        else if (IsNextCharacterControlAlt(&word))
        {
            lastGlyphIndex = 0xff;
        }
        else
        {
            RenderGlyph* rglyph = &renderGlyphs_[word];
            unsigned char thisGlyphIndex = rglyph->indexInFontFile;
            currentLength += GetFontGlyphKerning(lastGlyphIndex, thisGlyphIndex, fontID);
            lastGlyphIndex = thisGlyphIndex;
            int width = defaultSpacing;
            if (rglyph->baseGlyph != NULL)
                width = rglyph->baseGlyph->width;
            currentLength += width + 1;
        }
    }

    if (currentLength < maxLength)
        currentLength = maxLength;
    return currentLength;
}

void TextManager::FreeTextGlyphs(unsigned short* wordList, int len)
{
    if (wordList == NULL || len < 0)
        return;

    for (int i = 0; i < len; i++)
    {
        unsigned short word = wordList[i];
        wordList[i] = ControlWord_End;
        if (word == ControlWord_End)
            return;

        if ((word & 0xff00) == 0xff00 || word >= 0x80)
            continue;

        RenderGlyph* rglyph = &renderGlyphs_[word];
        if (rglyph->bitAllocationIndex < 0)
            continue;
        glyphRefcounts_[word]--;
        if (glyphRefcounts_[word] == 0)
        {
            rglyph->Destroy();
            numAllocatedGlyphs_--;
            numAllocatedGlyphs_ &= 0x7f;
        }
    }
}

void TextManager::ClearCachedData()
{
    partySize_ = -1;
    numAlivePlayers_ = -1;
    partyMemberIndex_ = -1;
    memset(tmapSecStrings_, 0, sizeof(tmapSecStrings_));
    memset(actorString_, 0, sizeof(actorString_));
    memset(selectionString_, 0, sizeof(selectionString_));
    memset(targetString_, 0, sizeof(targetString_));
    memset(actionString_, 0, sizeof(actionString_));
    memset(customStrings_, 0, sizeof(customStrings_));
    memset(customNumbers_, 0, sizeof(customNumbers_));
    memset(numberAlignments_, 0, sizeof(numberAlignments_));
    memset(numberLengths_, 0, sizeof(numberLengths_));
    combatTextNumber_ = 0;
    unknown_901_ = 0;
    unknown_8f0_ = 0;
    unknown_2e8_ = 0;
    for (int i = 0; i < 2; i++)
    {
        actors_[i] = NULL;
        actions_[i] = NULL;
        targets_[i] = NULL;
        items_[i] = NULL;
        monsters_[i] = NULL;
    }
    vocation_ = NULL;
    reflex_ = NULL;
    maybeIsTargetParty_ = false;
    maybeIsActorParty_ = false;
    maybeMultipleTargets_ = false;
    maybeTargetingMultipleGroups_ = false;
}

static void CopyStringSafe(const char* src, char* dst, int bufferSize)
{
    if (src == NULL || dst == NULL)
        return;
    strncpy(dst, src, bufferSize - 1);
    dst[bufferSize - 1] = '\0';
}

void TextManager::StorePartyMemberIndex(char idx)
{
    partyMemberIndex_ = idx;
}

void TextManager::StoreMapSectionString(int section, const char *str)
{
    CopyStringSafe(str, tmapSecStrings_[section], sizeof(tmapSecStrings_[section]));
}

void TextManager::StoreActorString(const char *str)
{
    CopyStringSafe(str, actorString_, sizeof(actorString_));
}

void TextManager::StoreSelString(const char *str)
{
    CopyStringSafe(str, selectionString_, sizeof(selectionString_));
}

void TextManager::StoreTargetString(const char *str)
{
    CopyStringSafe(str, targetString_, sizeof(targetString_));
}

void TextManager::StoreActionString(const char *str)
{
    CopyStringSafe(str, actionString_, sizeof(actionString_));
}

void TextManager::StoreCustomString(int index, const char *str)
{
    if (str == NULL || index < 0 || index >= 16)
        return;
    strncpy(customStrings_[index], str, sizeof(customStrings_[index]) - 1);
    customStrings_[index][sizeof(customStrings_[index]) - 1] = '\0';
}

void TextManager::StoreCustomValue(int index, int value)
{
    if (index >= 0 && index < 16)
        customNumbers_[index] = value;
}

void TextManager::SetValueAlignment(int index, int alignment)
{
    if(index >= 0 && index < 16)
        numberAlignments_[index] = alignment;
}

void TextManager::SetValueLength(int index, int length)
{
    if (index >= 0 && index < 16)
        numberLengths_[index] = length;
}


void TextManager::ProcessMarkup(int unused, const char* input, char* output,
    int boxWidth, int margin, unsigned char fontID)
{
    if (input == NULL || output == NULL)
        return;
    char scratch[0x960] = {0};
    SubstituteValueTags(input, scratch);
    SubstituteUnsupportedCharacters(scratch, output, fontID);
    SubstituteConditionals(output, scratch, fontID);
    SubstituteNamesAndArticles(scratch, output, fontID);
    SubstituteCaps(output, scratch, fontID);
    CalculateNewlines(false, scratch, output, boxWidth, margin, false, fontID);
}

void TextManager::SetObjRenderer(OBJTextUI* ui)
{
    objRenderer_ = ui;
}

#endif