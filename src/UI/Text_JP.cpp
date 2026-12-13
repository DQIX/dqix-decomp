#ifdef jpn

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
#include "Resource/Script.h"
#include "Resource/GameStrings.h"
#include "Filesystem/GPC.h"
#include <globaldefs.h>

// cursed don't touch (this is an easy way to force string literals
// of the same length to appear in the right order)
static const char* const s_matchingHack[] = 
{
    "ÅÅ", "óŒ", "íÉ", "Åñ", "Åm", "éá", "ÇÅ", "Å{", "ÅQ",
    "Åj", "ê¬", "ÅA", "Ç`", "äD", "Å|", "ÅD",
    "îí", "â©", "ÅF", "ÅÑ", "ÇO", "ê‘", "ÅI", "ÅÉ", "Å^",
    "Ån", "Åi", "êÖ",
};

static const char* s_otherMatchingHack[] =
{
    "ÇOÇPÇQÇRÇSÇTÇUÇVÇWÇXÇfÇÕÇ¢Ç¶",
    "-!?{}()~,.",
    "Å|ÅIÅHÅuÅvÅiÅjÅ`ÅAÅD",
};

struct GlyphPixelBuffer
{
    unsigned char pixels[0x80];
};

union StagingSpace
{
    struct
    {
        unsigned short backgroundIndexBuffer[0x400];
        unsigned short textBorderIndexBuffer[0x400];
    };

    GlyphPixelBuffer glyphPixelData[32];
};

extern char data_01ff9760[];
extern char data_021086a4[];

static SafeAllocator s_cursorAllocator;

static StagingSpace* s_stagingSpace; // +30
static unsigned short* s_currentPageMessageBuffer; // +34
static TextManager* s_managerInstance; // +38
static char* s_primaryScratchBuffer; // +3c
static unsigned int* s_opcodeFuriganaSpacingTable; // +0
static unsigned char* s_windowBorderTiles; // +4
static char* s_secondaryScratchBuffer; // +8
static void* s_unknownSoundObject; // +c (note this does seem to be a pointer)
static unsigned short* s_glyphIndexAllocationBuffer; // +10
static MonospaceFont* s_monospaceFont6; // +14
static unsigned short* s_fullMessageBuffer; // +18
static void* s_unknownExtraBuffer; // +1c
static MonospaceFont* s_monospaceFont8; // +20
static MonospaceFont* s_monospaceFont10; // +24
static MonospaceFont* s_monospaceFont12; // +28
static unsigned int* s_furiganaSpacingTable; // +2c

extern "C"
{
    // probably atoi
    int func_020059b0(const char*);

    void* func_0203e1e0(void*, int);
    void* func_0203d484();
    void func_02040fec(void*, fix32_t);

    void func_0205fc30(void*, int);
    void func_0205fd8c(void*, int, void*);
    void func_0205fda8(void*, void*, int);

    // close quest screen maybe?
    void func_0208c78c(void*);

    void* func_020952d4();
    void func_020952e4(void*);
    void func_0209564c(void*, SafeAllocator*);
    void func_020956bc(void*);
    MonospaceFont* func_02095b40(void*, int);

    void func_020bdb44(void*);

    // alternative strlen
    int func_020d4a54(const char*);
    
    // populate noun from item ID?
    void func_020dcf7c(short, Noun*);
}

static inline unsigned char GetEncodingTestByte(const char* input)
{
    return *(const unsigned char*)input;
}

void StripFurigana(const char* input, char* output)
{
    if (input == NULL || output == NULL)
        return;
    while (*input != 0)
    {
        if (*input == '[')
        {
            bool foundSlash = false;
            bool foundClose = false;
            const char* interior = input + 1;
            const char* ending = NULL;
            while (*interior != 0)
            {
                if (*interior == '/')
                {
                    interior++;
                    foundSlash = true;
                    break;
                }
                unsigned char testByte = GetEncodingTestByte(interior);
                if ((testByte >= 0x81 && testByte <= 0x9f) || (testByte >= 0xe0 && testByte <= 0xea))
                    interior++;
                interior++;
            }
            while (*interior != 0)
            {
                if (*interior == ']')
                {
                    ending = interior + 1;
                    foundClose = true;
                    break;
                }
                unsigned char testByte = GetEncodingTestByte(interior);
                if ((testByte >= 0x81 && testByte <= 0x9f) || (testByte >= 0xe0 && testByte <= 0xea))
                    interior++;
                interior++;
            }

            if (foundSlash && foundClose)
            {
                input++;
                while (*input != '/')
                {
                    unsigned char testByte = GetEncodingTestByte(input);
                    if ((testByte >= 0x81 && testByte <= 0x9f) || (testByte >= 0xe0 && testByte <= 0xea))
                    {
                        *output = *input;
                        output++;
                        input++;
                    }
                    *output = *input;
                    output++;
                    input++;
                }
                input = ending;
                continue;
            }
        }
        
        unsigned char testByte = GetEncodingTestByte(input);
        if ((testByte >= 0x81 && testByte <= 0x9f) || (testByte >= 0xe0 && testByte <= 0xea))
        {
            *output = *input;
            output++;
            input++;
        }
        *output = *input;
        output++;
        input++;
    }
}

namespace StringBuilders
{
int AddXTag(char* buffer, int x)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<X=%d>", x) - buffer;
}

int AddYTag(char* buffer, int y)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<Y=%d>", y) - buffer;
}

int AddXYTag(char* buffer, int x, int y)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<XY=%d,%d>", x, y) - buffer;
}

int AddWidthTag(char* buffer, int w)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<W=%d>", w) - buffer;
}

int AddHeightTag(char* buffer, int h)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<H=%d>", h) - buffer;
}

int AddWidthHeightTag(char* buffer, int w, int h)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<WH=%d,%d>", w, h) - buffer;
}

int Unused_AddEncTag(char* buffer, int enc)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<ENC=%d>", enc) - buffer;
}

int AddIndexedTag(char* buffer, int index, const char* value)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<N=%d>%s</N>", index, value) - buffer;
}

int AddSolidRectTag(char* buffer, int col, int x, int y, int width, int height)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<SDRC=%d,%d,%d,%d,%d>", col, x, y, width, height) - buffer;
}

int Unused_AddSolidTag(char* buffer, int a, int b)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<SOLID=%d,%d>", a, b) - buffer;
}

int AddFrameTag(char* buffer, int col, int x, int y, int width, int height)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<FRAME=%d,%d,%d,%d,%d>", col, x, y, width, height) - buffer;
}

int AddWireTag(char* buffer, int col, int x, int y, int width, int height)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<WIRE=%d,%d,%d,%d,%d>", col, x, y, width, height) - buffer;
}

int AddLineTag(char* buffer, int y)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<LINE=%d>", y) - buffer;
}

int AddLineXTag(char* buffer, int col, int left, int right, int y)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<LINEX=%d,%d,%d,%d>", col, left, right, y) - buffer;
}

int AddLineYTag(char* buffer, int col, int x, int top, int bottom)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<LINEY=%d,%d,%d,%d>", col, x, top, bottom) - buffer;
}

int AddSizeTag(char* buffer, int size)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<SIZE=%d>", size) - buffer;
}

int AddReducedPaletteTag(char* buffer, int reducedEnum)
{
    char* writePos = buffer + func_020d4a54(buffer);
    switch (reducedEnum)
    {
    case 0:
        writePos += sprintf(writePos, "<WHITE>");
        break;
    case 5:
        writePos += sprintf(writePos, "<PINK>"); // the orange from low HP
        break;
    case 4:
        writePos += sprintf(writePos, "<YELLOW>");
        break;
    case 6:
        writePos += sprintf(writePos, "<RED>");
        break;
    }
    return writePos - buffer;
}

int AddPaletteTag(char* buffer, int palette)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<PLTT=%d>", palette) - buffer;
}

int Unused_AddSLTTag(char* buffer, int value)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<SLT=%d>", value) - buffer;
}

int AddCursorTag(char* buffer, int cursorPos)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<CURSOR=%d>", cursorPos) - buffer;
}

// not sure of purpose, but used in bank when depositing/withdrawing.
// removing it doesn't get rid of the arrows though
int AddUATag(char* buffer, int arg1, int arg2, int arg3)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<UA=%d,%d,%d>", arg1, arg2, arg3) - buffer;
}

int Unused_AddUBTag(char* buffer, int arg1, int arg2, int arg3)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<UB=%d,%d,%d>", arg1, arg2, arg3) - buffer;
}

int Unused_AddDATag(char* buffer, int arg1, int arg2, int arg3)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<DA=%d,%d,%d>", arg1, arg2, arg3) - buffer;
}

// same call site as UA (bank)
int AddDBTag(char* buffer, int arg1, int arg2, int arg3)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<DB=%d,%d,%d>", arg1, arg2, arg3) - buffer;
}

// used once in overlay 17 with args 3,2, not sure of purpose
int AddTenTag(char* buffer, int dotCount, int dotSize)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<TEN=%d,%d>", dotCount, dotSize) - buffer;
}

// used for e.g. "Whose?" when assigning skill points out of battle
int AddTitleTag(char* buffer, const char* text, int yCoord)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<TITLE=%d>%s</TITLE>", yCoord, text) - buffer;
}

// used somewhere in overlay 3 (shops, inn, bank?) but I couldn't find it
int AddTalkTag(char* buffer, const char* text)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<TALK>%s</TALK>", text) - buffer;
}

int AddText(char* buffer, const char* text)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, text) - buffer;
}

int AddCenteredText(char* buffer, const char* text, int containerWidth, int fontSize)
{
    int requiredWidth = func_020d4a54(text);
    requiredWidth *= fontSize;
    requiredWidth >>= 1;
    sprintf(buffer + func_020d4a54(buffer), "<W=%d>", ((containerWidth - requiredWidth) >> 1) + 1);
    sprintf(buffer + func_020d4a54(buffer), text);
    return func_020d4a54(buffer);
}

int Unused_AddIconTag(char* buffer, char icon)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<ICON=%c>", icon) - buffer;
}

int Unused_AddShopBuyUTag(char* buffer)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<SHOP_BUY_U>") - buffer;
}
int Unused_AddShopBuyDTag(char* buffer)
{
    char* writePos = buffer + func_020d4a54(buffer);
    return writePos + sprintf(writePos, "<SHOP_BUY_D>") - buffer;
}

}

short GetFuriganaSpacingFromTable(const unsigned int* table, unsigned char index);

short GetFuriganaSpacing(unsigned short jpnGlyphIndex)
{
    if (jpnGlyphIndex >= 0x50)
        return 0;
    return GetFuriganaSpacingFromTable(s_managerInstance->furiganaSpacingTable_, jpnGlyphIndex);
}

short GetFuriganaSpacing(const char* sjis)
{
    if (sjis == NULL)
        return 0;
    int glyphIndex = GetNextFontGlyphIndex(6, sjis);
    if (glyphIndex < 0)
        return 0;
    return GetFuriganaSpacing(glyphIndex);
}

int GetTextCenteringOffset(const char* text, int availableWidth, int fontSize)
{
    const char* const furiganaOpenMatch = "[";
    const char* furiganaOpen = strstr(text, furiganaOpenMatch);

    char strippedBuffer[0x20];
    char* strippedPtr = strippedBuffer;
    memset(strippedBuffer, 0, sizeof(strippedBuffer));
    if (furiganaOpen != NULL)
    {
        do
        {
            if (text != furiganaOpen)
            {
                unsigned int skipLength = furiganaOpen - text;
                memcpy(strippedPtr, text, skipLength);
                text += skipLength;
                strippedPtr += skipLength;
            }
            text++; // skip over the [

            const char* furiganaActivate = strstr(text, "/");
            if (furiganaActivate == NULL)
                break;
            unsigned int mainLength = furiganaActivate - text;
            memcpy(strippedPtr, text, mainLength);
            text += mainLength;
            strippedPtr += mainLength;

            const char* furiganaClose = strstr(text, "]");
            if (furiganaClose == NULL)
                break;
            text += (furiganaClose + 1 - text);
            furiganaOpen = strstr(text, furiganaOpenMatch);

        } while (furiganaOpen != NULL);
        // no more furigana, just copy the rest
        memcpy(strippedPtr, text, strlen(text));
        return (availableWidth - (fontSize * strlen(strippedBuffer) / 2)) >> 1;
    }
    else
        return (availableWidth - (fontSize * strlen(text) / 2)) >> 1;
}

static int LubyScript_StoreValues(Script::Parameter* params, int)
{
    unsigned int* storageTable = s_opcodeFuriganaSpacingTable;
    for (int i = 0; i < 10; i++)
        storageTable[i] = (params++)->ToInt();
    
    return 1;
}

static int LubyScript_Nop(Script::Parameter*, int)
{
    return 1;
}

short GetFuriganaSpacingFromTable(const unsigned int* table, unsigned char index)
{
    if (index >= 0x50)
        return 0;
    unsigned char shiftedEntry = table[index / 8] >> ((index % 8) * 4);
    return shiftedEntry & 0xf;
}

TextManager* TextManager::GetInstance()
{
    return s_managerInstance;
}

const unsigned char* GetWindataTile(int id)
{
    return s_windowBorderTiles + (id * 32);
}

static inline void RunFuriganaScript(unsigned int* table, void* file, unsigned int fileSize)
{
    void* fileCopy = file;
    s_opcodeFuriganaSpacingTable = table;
    Script furiganaScript;
    furiganaScript.Initialize();

    static Script::OpcodeLookupEntry furiganaOpcodes[] =
    {
        { 0x64, LubyScript_Nop },
        { 0x65, LubyScript_StoreValues },
        { 0 }
    };

    furiganaScript.SetOpcodeLookup(furiganaOpcodes);
    furiganaScript.Load(fileCopy, fileSize);
    furiganaScript.Execute();
}

static inline void SetF6MesFile(void* to)
{
    s_monospaceFont6 = (MonospaceFont*)to;
}

static inline void SetF8MesFile(void* to)
{
    if (to != NULL)
        s_monospaceFont8 = (MonospaceFont*)to;
}

static inline void SetF10MesFile(void* to)
{
    if (to != NULL)
        s_monospaceFont10 = (MonospaceFont*)to;
}

static inline void SetF12MesFile(void* to)
{
    if (to != NULL)
        s_monospaceFont12 = (MonospaceFont*)to;
}

static inline void FixMonospaceFontPointers(void* fileData)
{
    if (fileData == NULL)
        return;
    MonospaceFont* font = (MonospaceFont*)fileData;
    font->sjisKeys = (unsigned char*)((intptr_t)font + (intptr_t)font->sjisKeys);
    font->pixelData = (unsigned char*)((intptr_t)font + (intptr_t)font->pixelData);
}

void InitializeTextSystem(SafeAllocator* alloc)
{
    void* allocatorBuffer = alloc->Allocate(0x400);
    s_cursorAllocator.CreateTypeA(allocatorBuffer, 0x400);
    s_managerInstance = (TextManager*)alloc->Allocate(sizeof(TextManager));
    s_stagingSpace = (StagingSpace*)alloc->Allocate(0x1000);
    s_managerInstance->bgRenderer_ = (BGTextUIControl*)alloc->Allocate(sizeof(BGTextUIControl));
    s_fullMessageBuffer = (unsigned short*)alloc->Allocate(0x800);
    s_glyphIndexAllocationBuffer = (unsigned short*)alloc->Allocate(0x140);
    s_currentPageMessageBuffer = (unsigned short*)alloc->Allocate(0x140);
    s_unknownExtraBuffer = alloc->Allocate(0x800);
    s_primaryScratchBuffer = (char*)alloc->Allocate(0x800);
    s_secondaryScratchBuffer = (char*)alloc->Allocate(0x800);
    s_furiganaSpacingTable = (unsigned int*)alloc->Allocate(0x28);
    BackgroundLoader::AddLockGlobal();

    unsigned int furiganaScriptSize = 0;
    void* furiganaScriptFile = LoadFileIntoMemory("/data/bin/luby.bin", g_fileScratchSpace, &furiganaScriptSize);
    RunFuriganaScript(s_furiganaSpacingTable, furiganaScriptFile, furiganaScriptSize);

    s_managerInstance->furiganaSpacingTable_ = s_furiganaSpacingTable;

    unsigned int winDataSize = 0;
    void* winData = LoadFileIntoMemory("/data/ani/windata2.bncg", g_fileScratchSpace, &winDataSize);
    BGLayer::CharacterData charData;
    charData.Reset();
    if (winData != NULL)
        memcpy(&charData, winData, 12);
    
    unsigned int winDataVRAMSize = charData.GetVRAMSize();
    s_windowBorderTiles = (unsigned char*)alloc->Allocate(winDataVRAMSize);
    unsigned char* borderTileSource = g_fileScratchSpace;
    memcpy(s_windowBorderTiles, borderTileSource + 0x10, winDataVRAMSize);

    unsigned int fontInnerFileSize = 0;
    unsigned int f6AlignedLength;
    unsigned int f8AlignedLength;
    unsigned int f10AlignedLength;
    unsigned int f12AlignedLength;
    f6AlignedLength = f8AlignedLength = f10AlignedLength = 0;
    f12AlignedLength = 0;
    unsigned char* totalStorageStart;
    unsigned char* fontLv5Storage = g_fileScratchSpace;
    unsigned int bufferCapacity = 0x30000;
    ScopedGPCReader reader;

    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&reader.pGPCFile, &reader.machine, 
            "/data/pack_lv5/font_lv5.gp2",
            fontLv5Storage, &fontInnerFileSize, bufferCapacity, false, NULL))
    {
        fontLv5Storage += fontInnerFileSize;
        bufferCapacity -= fontInnerFileSize;
        totalStorageStart = fontLv5Storage;
        
        DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine, 
            fontLv5Storage, &fontInnerFileSize, bufferCapacity, "f6.mes");
        f6AlignedLength = (fontInnerFileSize + 3) & ~3;
        fontLv5Storage += f6AlignedLength;
        bufferCapacity -= f6AlignedLength;

        DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine,
            fontLv5Storage, &fontInnerFileSize, bufferCapacity, "f8.mes");
        f8AlignedLength = (fontInnerFileSize + 3) & ~3;
        fontLv5Storage += f8AlignedLength;
        bufferCapacity -= f8AlignedLength;

        DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine,
            fontLv5Storage, &fontInnerFileSize, bufferCapacity, "f10.mes");
        f10AlignedLength = (fontInnerFileSize + 3) & ~3;
        fontLv5Storage += f10AlignedLength;
        bufferCapacity -= f10AlignedLength;

        DecompressFileFromGPCByName(&reader.pGPCFile, &reader.machine,
            fontLv5Storage, &fontInnerFileSize, bufferCapacity, "f12.mes");
        f12AlignedLength = (fontInnerFileSize + 3) & ~3;
        fontLv5Storage += f12AlignedLength;
        bufferCapacity -= f12AlignedLength;

        reader.Reset();
        fontInnerFileSize = f6AlignedLength + f8AlignedLength + f10AlignedLength + f12AlignedLength;
        memcpy(data_01ff9760, totalStorageStart, fontInnerFileSize);
    }

    BackgroundLoader::RemoveLockGlobal();
    s_cursorAllocator.Reset();
    TextManager* mgr = s_managerInstance;
    mgr->cursorObjectsAllocator_ = &s_cursorAllocator;

    void* unknownObject = alloc->Allocate(0x68);
    func_020956bc(unknownObject);
    func_0209564c(unknownObject, alloc);
    func_020952e4(unknownObject);
    FixMonospaceFontPointers(data_01ff9760);
    FixMonospaceFontPointers(data_01ff9760 + f6AlignedLength);
    FixMonospaceFontPointers(data_01ff9760 + f6AlignedLength + f8AlignedLength);
    FixMonospaceFontPointers(data_01ff9760 + f6AlignedLength + f8AlignedLength + f10AlignedLength);

    SetF6MesFile(data_01ff9760);
    SetF8MesFile(data_01ff9760 + f6AlignedLength);
    SetF10MesFile(data_01ff9760 + f6AlignedLength + f8AlignedLength);
    SetF12MesFile(data_01ff9760 + f6AlignedLength + f8AlignedLength + f10AlignedLength);
    
    s_managerInstance->fullMessage_ = s_fullMessageBuffer;
    s_managerInstance->messageGlyphHandles_ = s_glyphIndexAllocationBuffer;
    s_managerInstance->currentPageMessage_ = s_currentPageMessageBuffer;
    s_managerInstance->unknown_5c_ = s_unknownExtraBuffer;
    s_managerInstance->scratchBufferA_ = s_primaryScratchBuffer;
    s_managerInstance->scratchBufferB_ = s_secondaryScratchBuffer;
}

MonospaceFont* GetMonospaceFont(int size)
{
    MonospaceFont* font = NULL;
    switch (size)
    {
    case 6:
        font = s_monospaceFont6;
        break;
    case 8:
        font = s_monospaceFont8;
        break;
    case 10:
        font = s_monospaceFont10;
        break;
    case 12:
        font = s_monospaceFont12;
        break;
    }
    return font;
}

void* GetFontStagingSpace()
{
    return s_stagingSpace;
}

#define WRITE_SJIS_FROM_RANGE(to, sjisBase, asciiBase, asciiChar) do { \
        const unsigned char* data = (const unsigned char*)sjisBase; \
        int diff = asciiChar - asciiBase; \
        to[0] = data[0]; \
        to[1] = data[1] + diff; \
    } while (false)

static void ConvertAsciiToShiftJIS(unsigned char* output, const char* input)
{
    if (output == NULL)
        return;
    if (input == NULL)
    {
        output[0] = 0;
        output[1] = 0;
        return;
    }

    int ch = input[0];
    if (ch >= 'A' && ch <= 'Z')
    {
        WRITE_SJIS_FROM_RANGE(output, JPSTRING_UPPER_A, 'A', ch);
        return;
    }

    if (ch >= 'a' && ch <= 'z')
    {
        WRITE_SJIS_FROM_RANGE(output, JPSTRING_LOWER_A, 'a', ch);
        return;
    }

    if (ch >= '0' && ch <= '9')
    {
        WRITE_SJIS_FROM_RANGE(output, JPSTRING_DIGIT_0, '0', ch);
        return;
    }

    const char* replacementSjis = input;

    struct AsciiConversionRule
    {
        char ascii;
        const char* sjis;
    } static const conversionRules[] =
    {
        { '+', "Å{" },
        { '-', "Å|" },
        { '*', "Åñ" },
        { '/', "Å^" },
        { '=', "ÅÅ" },
        { '[', "Åm" },
        { ']', "Ån" },
        { '(', "Åi" },
        { ')', "Åj" },
        { '_', "ÅQ" },
        { ',', "ÅA" },
        { '.', "ÅD" },
        { '!', "ÅI" },
        { '<', "ÅÉ" },
        { '>', "ÅÑ" },
        { ':', "ÅF" },
        {0}
    };

    for (const AsciiConversionRule* rule = conversionRules; true; rule++)
    {
        if (rule->ascii == 0)
            break;
        if (input[0] == rule->ascii)
        {
            replacementSjis = rule->sjis;
            break;
        }
    }
    output[0] = ((const unsigned char*)replacementSjis)[0];
    output[1] = ((const unsigned char*)replacementSjis)[1];
}

int GetNextFontGlyphIndex(const MonospaceFont* font, const char* text)
{
    if (font == NULL)
        return -1;
    if (text == NULL || text[0] == 0)
        return -1;
    unsigned char converted[2];
    ConvertAsciiToShiftJIS(converted, text);
    int numEntries = font->numEntries;
    const unsigned char* keyLookup = font->sjisKeys;
    for (int i = 0; i < numEntries; i++)
    {
        if (converted[0] == keyLookup[0] && converted[1] == keyLookup[1])
        {
            return i;
        }
        keyLookup += 2;
    }
    return -1;
}

int GetNextFontGlyphIndex(int fontSize, const char* text)
{
    if (text == NULL || text[0] == 0)
        return -1;
    MonospaceFont* font = GetMonospaceFont(fontSize);
    int index = GetNextFontGlyphIndex(font, text);
    if (index >= 0)
        return index;
    // fallback font or something?
    font = func_02095b40(func_020952d4(), fontSize);
    return GetNextFontGlyphIndex(font, text) | 0x40000000;
}

const void* GetMonospaceGlyphBitmap(MonospaceFont* font, const char* text)
{
    if (font == NULL)
        return NULL;

    unsigned char sjis[2];
    ConvertAsciiToShiftJIS(sjis, text);
    
    int numEntries = font->numEntries;
    const unsigned char* keyLookup = font->sjisKeys;
    for (int i = 0; i < numEntries; keyLookup += 2, i++)
    {
        if (sjis[0] == keyLookup[0] && sjis[1] == keyLookup[1])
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

    font = func_02095b40(func_020952d4(), size);
    bitmap = GetMonospaceGlyphBitmap(font, sjis);
    return bitmap;
}

const void* GetMonospaceGlyphBitmap(int size, int index)
{
    if (index < 0)
        return NULL;
    MonospaceFont* font;
    if (index & 0x40000000)
    {
        font = func_02095b40(func_020952d4(), size);
        index &= ~0x40000000;
    }
    else
        font = GetMonospaceFont(size);

    if (font == NULL)
        return NULL;
    if (font->numEntries <= index)
        return NULL;
    else
        return font->pixelData + index * font->stride;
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
    ConfigureMainTextBox(12, 144, 256, 48);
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
    RecordWaitTimeValue(0, -1); // bug/ub: writes to index -1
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
    isInFuriganaMode_ = false;
    boxCenterX_ = 128;
    memset(unknown_95c_, 0, sizeof(unknown_95c_));
    memset(unknown_97c_, 0, sizeof(unknown_97c_));
    finishedProcessingSpeaker_ = 1;
    memset(speakerName_, 0xff01, sizeof(speakerName_));
    speakerNameLength_ = 0;
    preventBoxClose_ = false;
    maybeQuestID_ = -1;
    voiceVolumeTable_[0] = voiceVolumeTable_[1] = voiceVolumeTable_[2]
        = voiceVolumeTable_[3] = 127;
    fontSize_ = 12;
    textEffects_ = 0;
    acceptLInput_ = false;
    acceptRInput_ = false;
    isBoxPersistent_ = false;
    isUsingBGRenderer_ = false;
    unknown_19ce_ = false;
    func_020bdb44(&s_unknownSoundObject);
    autoTimerPaused_ = 0;
    overrideAutoParameter_ = -1;
    isWindowVisible_ = false;
}

void TextManager::RecordWaitTimeValue(int value, int slot)
{
    if (slot == -1)
    {
        // bug: writes to index -1 each time?!
        for (int i = 0; i < 4; i++)
            waitDurationQueue_[slot] = value;
    }
    else if (slot < 0)
    {
        for (int i = 0; i < 4; i++)
            waitDurationQueue_[i] = value;
    }
    else if (slot >= 4)
    {
        for (int i = 0; i < 4; i++)
            waitDurationQueue_[i] = value;
    }
    else
        waitDurationQueue_[slot] = value;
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
    numAllocatedGlyphs_ = 14;
    for (int i = 14; i < 0x80; i++)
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
        StagingSpace* indices = s_stagingSpace;
        memset(indices, 0, sizeof(StagingSpace));
        StageMemoryToVRAM(VRAMSubregion_MainBG2Screen,
            indices->backgroundIndexBuffer, 0, 0x800, true, false);
        StageMemoryToVRAM(VRAMSubregion_MainBG3Screen,
            indices->backgroundIndexBuffer, 0, 0x800, true, false);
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
    numAllocatedGlyphs_ = 14;
    for (int i = 14; i < 0x80; i++)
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
    if (textureArena_ != NULL)
    {
        static const char* persistentGlyphs = "ÇOÇPÇQÇRÇSÇTÇUÇVÇWÇXÇfÇÕÇ¢Ç¶";
        textEffects_ = 0;
        const char* glyphSjis = persistentGlyphs;
        for (int i = 0; i < 14; i++, glyphSjis += 2)
        {
            int jpnGlyphIndex = GetNextFontGlyphIndex(12, glyphSjis);    
            AllocateTextGlyph(glyphSjis, jpnGlyphIndex, 12);
            glyphRefcounts_[i] = 1;
        }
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
                cursorObjectsLoadHandle_ = loader->QueueLoadFile("data/ani/obj_tm.pac", NULL);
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
        0x23, 0x25, 0x28, 0x2a, 0x24, 0x29, 0x26, 0x27,
        0x23, 0x25, 0x2e, 0x2f, 0x24, 0x1e, 0x26, 0x27,
        0x2b, 0x2d, 0x30, 0x31, 0x2c, 0x1e, 0x26, 0x27,
        0
    };

    const unsigned char* tileLookup = tileCornerStyleLookup + 8 * boxStyle;
    left >>= 3;
    top >>= 3;
    right >>= 3;
    bottom >>= 3;
    int tileBaseIndex = WindataTile_WindowBackground - 1;
    *(tileBuffer + top * 32 + left) = tileLookup[0] - tileBaseIndex;
    *(tileBuffer + top * 32 + right) = tileLookup[1] - tileBaseIndex;
    *(tileBuffer + bottom * 32 + left) = tileLookup[2] - tileBaseIndex;
    *(tileBuffer + bottom * 32 + right) = tileLookup[3] - tileBaseIndex;
    for (short x = left + 1; x < right; x++)
    {
        *(tileBuffer + top * 32 + x) = tileLookup[4] - tileBaseIndex;
        *(tileBuffer + bottom * 32 + x) = tileLookup[5] - tileBaseIndex;
    }
    for (short y = top + 1; y < bottom; y++)
    {
        *(tileBuffer + y * 32 + left) = tileLookup[6] - tileBaseIndex;
        *(tileBuffer + y * 32 + right) = tileLookup[7] - tileBaseIndex;
    }
    for (short y = top + 1; y < bottom; y++)
    {
        for (short x = left + 1; x < right; x++)
            *(tileBuffer + y * 32 + x) = 1;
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
        staging, vramOffset + 0x80 * 14, 0x80 * 96, true, false);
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

                if (hasSpeaker_ != 0 && speakerIdentified_ != 0)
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
                if (((maybeMasterEnable_ && isWindowVisible_) || isBoxPersistent_))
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
    case 0: // waiting for A, with cursor
        if (preventBoxClose_)
            return false;
        if (GetNextWord() == ControlWord_EndRTurn)
        {
            void* npc = func_0203e1e0(func_0203d484(), npcID_);
            if (npc != NULL)
                func_02040fec(npc, prevNPCRotation_);
        }
        return true;
    case 1: // waiting for A, no cursor
        nextPageCursorBlinkTimer_ = 0;
        isNextPageCursorVisibleThisFrame_ = false;
        bgVRAMClearNeeded_ = true;
        firstGlyphToDraw_ = 0;
        lastFrameTextPosition_ = 0;
        voiceSoundEffectTimer_ = 0;
        ReleaseMainMessageGlyphs();
        LoadNextPage();
        pauseType_ = 5;
        if (!silentPageAdvance_)
            func_0205fd8c(&data_021086a4, 1, NULL);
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
                if (IsWordControl(nextWord))
                {
                    int numExtraWords = GetControlWordNumExtraWords(nextWord);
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
                            func_0208c78c(unknownQuestData_);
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
                func_0205fd8c(&data_021086a4, 1, 0);
            ResumeTextScroll();
            voiceSoundEffectTimer_ = 0;
        }
        break;
    }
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

#define LOBYTE(ch) (char)((ch))
#define HIBYTE(ch) (char)((int)(ch) >> 8)

// still gets emitted but after ConvertFormatTags... so it's in the right place
static inline void WriteControlWord(char** ppText, int control)
{
    *((*ppText)++) = control;
    *((*ppText)++) = control >> 8;
}

void TextManager::ConvertFormatTagsAndSpecialCharacters(const char* in, char* out)
{
    static const char* sjisNumberBase = "ÇO";
    static const char* sjisLatinUpperCaseBase = "Ç`";
    static const char* sjisLatinLowerCaseBase = "ÇÅ";

    if (in == NULL || out == NULL)
        return;

    in = HandleImmediateBoxTags(in);
    while (true)
    {
        if (*in == 0)
            break;
        char ch0 = in[0];
        char ch1 = in[1];
        const char* afterTagEnd;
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
        if (ch0 == HIBYTE(JPCHAR_FULLSPACE) && ch1 == LOBYTE(JPCHAR_FULLSPACE))
        {
            WriteControlWord(&out, ControlWord_FullSpace);
            in += 2;
            continue;
        }
        if (ch0 == ' ')
        {
            WriteControlWord(&out, ControlWord_HalfSpace);
            in += 1;
            continue;
        }

        if (ch0 == '<')
        {
            const char* tagInner = in + 1;
            const char* tagEnd = strchr(in, '>');
            if (tagEnd == NULL)
                break;
            afterTagEnd = tagEnd + 1;
            if (CaseInsensitiveDoesStringBeginWith(tagInner, "TIME="))
            {
                int timeArg = func_020059b0(tagInner + 5);
                if (timeArg < 0)
                    timeArg = 0;
                RecordWaitTimeValue(timeArg, waitDurationQueueInsertionIndex_);
                waitDurationQueueInsertionIndex_++;
                WriteControlWord(&out, ControlWord_Time);
            }
            else if (DoesStringBeginWith(tagInner, "X="))
            {
                short xArg = func_020059b0(tagInner + 2);
                WriteControlWord(&out, ControlWord_X);
                WriteControlWord(&out, (unsigned short)xArg);
            }
            else if (DoesStringBeginWith(tagInner, "Y="))
            {
                short yArg = func_020059b0(tagInner + 2);
                WriteControlWord(&out, ControlWord_Y);
                WriteControlWord(&out, (unsigned short)yArg);
            }
            else if (DoesStringBeginWith(tagInner, "XY="))
            {
                const char* secondParam = strchr(tagInner + 3, ',');
                if (secondParam != NULL)
                {
                    short xArg = func_020059b0(tagInner + 3);
                    short yArg = func_020059b0(secondParam + 1);
                    WriteControlWord(&out, ControlWord_XY);
                    WriteControlWord(&out, (unsigned short)xArg);
                    WriteControlWord(&out, (unsigned short)yArg);
                }
            }
            else if (DoesStringBeginWith(tagInner, "W="))
            {
                short wArg = func_020059b0(tagInner + 2);
                WriteControlWord(&out, ControlWord_W);
                WriteControlWord(&out, (unsigned short)wArg);
            }
            else if (DoesStringBeginWith(tagInner, "H="))
            {
                short hArg = func_020059b0(tagInner + 2);
                WriteControlWord(&out, ControlWord_H);
                WriteControlWord(&out, (unsigned short)hArg);
            }
            else if (DoesStringBeginWith(tagInner, "WH="))
            {
                const char* secondParam = strchr(tagInner + 3, ',');
                if (secondParam != NULL)
                {
                    short wArg = func_020059b0(tagInner + 3);
                    short hArg = func_020059b0(secondParam + 1);
                    WriteControlWord(&out, ControlWord_WH);
                    WriteControlWord(&out, (unsigned short)wArg);
                    WriteControlWord(&out, (unsigned short)hArg);
                }
            }
        }
        else if (ch0 >= 'A' && ch0 <= 'Z')
        {
            int letterIndex = ch0 - 'A';
            // silly way to write it that gets a byte match
            char* writePtr = out;
            out++;
            const char* jpBase = sjisLatinUpperCaseBase;
            afterTagEnd = in + 1;
            *writePtr = *jpBase++;
            *out++ = *jpBase++ + letterIndex;
        }
        else if (ch0 >= 'a' && ch0 <= 'z')
        {
            int letterIndex = ch0 - 'a';
            char* writePtr = out;
            out++;
            const char* jpBase = sjisLatinLowerCaseBase;
            afterTagEnd = in + 1;
            *writePtr = *jpBase++;
            *out++ = *jpBase++ + letterIndex;
        }
        else if (ch0 >= '0' && ch0 <= '9')
        {
            int numberIndex = ch0 - '0';
            char* writePtr = out;
            out++;
            const char* jpBase = sjisNumberBase;
            afterTagEnd = in + 1;
            *writePtr = jpBase[0];
            *out++ = jpBase[1] + numberIndex;
        }
        else
        {
            static struct
            {
                const char* ascii;
                const char* sjis;
            } specialCharacterTable = {
                "-!?{}()~,.",
                "Å|ÅIÅHÅuÅvÅiÅjÅ`ÅAÅD"
            };

            const char* asciiChars = specialCharacterTable.ascii;
            char* asciiSearch = strchr(asciiChars, ch0);
            if (asciiSearch != NULL)
            {
                int index = asciiSearch - asciiChars;
                const char* replacement = specialCharacterTable.sjis + 2 * index;
                *out++ = *replacement++;
                *out++ = *replacement++;
                afterTagEnd = in + 1;
            }
            else if (strchr(asciiChars, ch0) != NULL) // why check this a second time?
            {
                afterTagEnd = in + 1;
            }
            else
            {
                afterTagEnd = in;
                *out++ = *afterTagEnd++;
                *out++ = *afterTagEnd++; 
            }
        }

        in = afterTagEnd;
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

            int rectX = func_020059b0(in + readOffset);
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
            int rectY = func_020059b0(in + readOffset);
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
            int rectW = func_020059b0(in + readOffset);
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
            int rectH = func_020059b0(in + readOffset);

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
        else if (CaseInsensitiveDoesStringBeginWith(in, "<GYOU="))
        {
            int readOffset = 6;
            int tagLength = 6;
            int gyouArg = func_020059b0(in + readOffset);
            while (in[tagLength] != '>')
            {
                if (in[tagLength] == 0)
                    return in + tagLength;
                tagLength++;
            }
            if (gyouArg < 1)
                gyouArg = 1;
            unknownGyouParameter_ = gyouArg;
            in += tagLength + 1;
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
            int mojiArg1 = func_020059b0(in + readOffset);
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
            int mojiArg2 = func_020059b0(in + readOffset);
            if (mojiArg2 <= 0)
                mojiArg2 = 16;
            textHSpacing_ = mojiArg1;
            textVSpacing_ = mojiArg2;
            in += tagLength + 1;
        }
        // note: color isn't handled here in international, presumably to support
        // changing color midway through the message?
        else if (CaseInsensitiveDoesStringBeginWith(in, "<COLOR="))
        {
            int readOffset = 7;
            int tagLength = 7;
            while (in[tagLength] != '>')
            {
                if (in[tagLength] == 0)
                    return in + tagLength;
                tagLength++;
            }

            bool prematureEnd = false;
            char colorName[3] = {0};
            char colorNameIdx = 0;
            memcpy(colorName, in + readOffset, 2);

            // white, brown, red, yellow, green, blue, purple, light blue, gray
            static const char* colorNameLookup[] =
            {
                "îí", "íÉ", "ê‘", "â©", "óŒ", "ê¬", "éá", "êÖ", "äD", ""
            };


            static const unsigned short colorCodeLookup[] =
            {
                0x7fff, 0x1ff, 0x1f, 0x3ff, 0x3e0, 0x7c00, 0x7c1f, 0x7fe0, 0x3def, 0
            };

            for (; colorNameLookup[colorNameIdx][0] != 0; colorNameIdx++)
            {
                if (memcmp(colorName, colorNameLookup[colorNameIdx], 2) == 0)
                {
                    textColor_ = colorCodeLookup[colorNameIdx];
                    in += tagLength + 1;
                    prematureEnd = true;
                    break;
                }
            }
            if (prematureEnd)
                continue;

            int red = func_020059b0(in + readOffset);
            if (red < 0)
                red = 255;
            if (red > 255)
                red = 255;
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
                continue;
            readOffset++;

            int green = func_020059b0(in + readOffset);
            if (green < 0)
                green = 255;
            if (green > 255)
                green = 255;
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
                continue;
            readOffset++;

            int blue = func_020059b0(in + readOffset);
            if (blue < 0)
                blue = 255;
            if (blue > 255)
                blue = 255;

            textColor_ = (red >> 3) | ((green >> 3) << 5) | ((blue >> 3) << 10);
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
    element->hSpacing_ = 12;
    element->vSpacing_ = 12;
    element->hSpacingOverride_ = 12;
    element->vSpacingOverride_ = 12;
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
    layer.ProcessGraphicsFile(windowGraphics, NULL, 0);

    if (stagingSpace != NULL)
    {
        memset(stagingSpace, 0, 0x1000);
        for (unsigned char i = 0; i < 6; i++)
            StageMemoryToVRAM(VRAMSubregion_MainBG3Character,
                stagingSpace, 0x1000 * i, 0x1000, true, false);
        
        const void* windowBackgroundData = s_windowBorderTiles + 0x3c0;
        if (windowBackgroundData != NULL)
            StageMemoryToVRAM(VRAMSubregion_MainBG2Character,
                windowBackgroundData, 0x20, 0x280, true, false);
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
}

void TextManager::ShowMessage(const char *msg, int graphicsMode)
{
    if (msg == NULL)
        return;

    for (int i = 0; i < 4; i++)
    {
        unknownTagSTArray1_[i] = -1;
        unknownTagSTArray2_[i] = 0;
    }
    unknownTagSTArrayIndex_ = 0;
    unknownOtherTagSTArrayIndex_ = 0;
    confirmYesNoWithL_ = true;
    isClosing_ = 0;
    closeTimer_ = 0;
    textEffects_ = 0;
    fadeRescaledAlpha_ = 0;
    fontSize_ = 12;

    if (pauseType_ == 3)
        AddMessage(msg, graphicsMode);
    else
    {
        unsigned short indexBufferLength = speakerNameLength_;
        unsigned short* indexBuffer = speakerName_;
        for (unsigned short i = 0; i < indexBufferLength; i++)
            ReleaseGlyphByIndex(10, indexBuffer[i]);

        // bug? this writes 0x01 and not 0xff01
        memset(speakerName_, 0xff01, sizeof(speakerName_));
        hasSpeaker_ = 0;
        speakerIdentified_ = false;
        speakerNameLength_ = 0;
        offsetPastSpeakerEnd_ = 0;
        finishedProcessingSpeaker_ = true;
        silentPageAdvance_ = false;
        isManualTextMode_ = false;
        acceptLInput_ = true;
        acceptRInput_ = true;
        voiceVolumeTable_[0] = voiceVolumeTable_[1] =
            voiceVolumeTable_[2] = voiceVolumeTable_[3] = 127;
        func_0205fc30(data_021086a4, 127);
        memset(glyphVRAMAllocationStatus_, 0, sizeof(glyphVRAMAllocationStatus_));
        memset(fullMessage_, 0, 0x800);
        memset(messageGlyphHandles_, 0, 0x140);
        memset(currentPageMessage_, 0, 0x140);
        unknown_19bd_ = true;
        numAllocatedGlyphs_ = 14;
        for (int i = 14; i < 0x80; i++)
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
        isInFuriganaMode_ = false;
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

        SubstituteJpnVariables(fontSize_, msg, scratchBufferA_);
        SubstituteJpnTags(scratchBufferA_, scratchBufferB_);
        LoadFirstPage(scratchBufferB_);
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
}

void TextManager::PlayVoiceSoundEffect()
{
    if (voicePlaybackState_ == 1 || !voiceSfxEnabled_)
        return;
    switch (speakerVoiceType_)
    {
    case 0: // default / neutral pitch
        func_0205fd8c(data_021086a4, 10, &s_unknownSoundObject);
        break;
    case 1: // male
        func_0205fd8c(data_021086a4, 12, &s_unknownSoundObject);
        break; 
    case 2: // female
        func_0205fd8c(data_021086a4, 11, &s_unknownSoundObject);
        break;
    }
    voicePlaybackState_ = 1;
}

void TextManager::StopVoiceSoundEffect()
{
    if (voicePlaybackState_ == 0 || !voiceSfxEnabled_)
        return;
    func_0205fda8(data_021086a4, &s_unknownSoundObject, 0);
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

void BlitGlyphTo4BitPixelBuffer(short x, short y, unsigned char color,
    const void* argsrc, short srcWidth, short srcHeight,
    void* argdst, short dstWidth, short dstHeight)
{
    if (argsrc == NULL || argdst == NULL)
        return;
    const unsigned char* src = (const unsigned char*)argsrc;
    unsigned char* dst = (unsigned char*)argdst;

    unsigned char colorMaskHigh = color << 4;
    unsigned char colorMaskLow = color;

    // force rounding up
    short dstStride = (dstWidth & 1) + (dstWidth >> 1);
    unsigned char bitShift = 0;

    unsigned char* dstScanline = dst + dstStride * y;
    for (short srcY = 0; srcY < srcHeight; srcY++, dstScanline += dstStride)
    {
        for (short srcX = 0; srcX < srcWidth; srcX++)
        {
            if (*src & (1 << bitShift))
            {
                short dstX = x + srcX;
                if (dstX & 1)
                {
                    dstScanline[dstX >> 1] &= 0x0f;
                    dstScanline[dstX >> 1] |= colorMaskHigh;
                }
                else
                {
                    dstScanline[dstX >> 1] &= 0xf0;
                    dstScanline[dstX >> 1] |= colorMaskLow;
                }
            }
            bitShift++;
            if (bitShift >= 8)
            {
                bitShift = 0;
                src++;
            }
        }
    }
}

static inline bool IsIconCharacter(const char* text)
{
    static const char iconLookup[] =
        "\xea\x40" "\xea\x41" "\xea\x42" "\xea\x43" "\xea\x44"
        "\xea\x45" "\xea\x46" "\xea\x47" "\xea\x48" "\xea\x49";

    for (unsigned char i = 0; i < 10; i++)
    {
        if (memcmp(&iconLookup[i * 2], text, 2) == 0)
            return true;
    }
    return false;
}

int TextManager::AllocateTextGlyph(const char* text, int jpnGlyphIndex, unsigned char fontSize)
{
    MonospaceFont* jpnFont = GetMonospaceFont(fontSize);
    if (jpnFont == NULL)
        return 0;

    unsigned char halfWidth = jpnFont->glyphWidth >> 1;
    unsigned char height = jpnFont->glyphHeight;
    StagingSpace* staging = s_stagingSpace;
    unsigned char* refcounts = glyphRefcounts_;
    RenderGlyph* glyphs = renderGlyphs_;

    int vramSlot = AcquireGlyphVRAM(glyphVRAMAllocationStatus_, sizeof(glyphVRAMAllocationStatus_));
    if (vramSlot < 0)
        return 0;

    for (int i = 0; i < 0x80; i++)
    {
        if (refcounts[i] != 0)
            continue;

        if (textureArena_ != NULL)
        {
            const void* bitmap = GetMonospaceGlyphBitmap(fontSize, jpnGlyphIndex);
            GlyphPixelBuffer* stagingPixelBuffer = &staging->glyphPixelData[vramSlot];
            if (bitmap == NULL)
                return 0;
            RenderGlyph* glyph = &glyphs[i];
            bool shadow = false;
            bool outline = false;
            if (!isUsingBGRenderer_)
            {
                short fullWidth = halfWidth * 2; // why do this
                memset(stagingPixelBuffer, 0, sizeof(GlyphPixelBuffer));
                bool isIconChar = IsIconCharacter(text);
                bool isIconCharSize8 = false;
                if (isIconChar && fontSize == 8)
                    isIconCharSize8 = true;
                
                if ((textEffects_ & 0x80) || isIconCharSize8)
                {
                    if (isIconCharSize8)
                    {
                        static const short outlineXOffsets[] =
                        {
                            -1, -1, 1, 1, -1, 0, 0, 1, 0
                        };
                        static const short outlineYOffsets[] =
                        {
                            -1, 1, -1, 1, 0, -1, 1, 0, 0
                        };
                        static const unsigned char outlineColors[] =
                        {
                            1, 1, 1, 1, 1, 1, 1, 1, 15
                        };

                        for (unsigned char i = 0; i < 9; i++)
                        {
                            BlitGlyphTo4BitPixelBuffer(
                                outlineXOffsets[i], outlineYOffsets[i], outlineColors[i],
                                bitmap, fullWidth, height,
                                stagingPixelBuffer, 16, 16);
                        }
                    }
                    else
                    {
                        outline = true;
                        static const short outlineXOffsets[] =
                        {
                            0, 1, 1, 2, 1
                        };
                        static const short outlineYOffsets[] =
                        {
                            1, 0, 2, 1, 1
                        };
                        static const unsigned char outlineColors[] =
                        {
                            1, 1, 1, 1, 15
                        };

                        for (unsigned char i = 0; i < 5; i++)
                        {
                            BlitGlyphTo4BitPixelBuffer(
                                outlineXOffsets[i], outlineYOffsets[i], outlineColors[i],
                                bitmap, fullWidth, height,
                                stagingPixelBuffer, 16, 16);
                        }
                    }
                }
                else if (textEffects_ & 2)
                {
                    shadow = true;
                    BlitGlyphTo4BitPixelBuffer(
                        1, 1, 1,
                        bitmap, fullWidth, height,
                        stagingPixelBuffer, 16, 16);
                    BlitGlyphTo4BitPixelBuffer(
                        0, 0, 15,
                        bitmap, fullWidth, height,
                        stagingPixelBuffer, 16, 16);
                }
                else
                {
                    BlitGlyphTo4BitPixelBuffer(
                        0, 0, 15,
                        bitmap, fullWidth, height,
                        stagingPixelBuffer, 16, 16);
                }
            }
            glyph->Populate(text, stagingPixelBuffer, vramSlot, i * 0x80 + textureArena_->GetImageVRAMOffset(), fontSize);
            if (outline)
                glyph->hasOutline = true;
            if (shadow)
                glyph->hasShadow = true;
        }
        refcounts[i] = 1;
        return i;
    }

    return 0;
}

int TextManager::GetAllocatedGlyphHandle(const char* text, int fontSize)
{
    int activeGlyphsChecked = 0;
    for (int i = 0; i < 0x80; i++)
    {
        if (glyphRefcounts_[i] == 0)
            continue;
        RenderGlyph* rg = &renderGlyphs_[i];
        if (rg->characterBytes[0] == text[0] && 
            rg->characterBytes[1] == text[1] && 
            fontSize == rg->fontSize)
        {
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
        activeGlyphsChecked++;
        if (activeGlyphsChecked == numAllocatedGlyphs_)
            break;
    }
    return -1;
}

void TextManager::EnterManualTextMode()
{
    isManualTextMode_ = true;
    // jpn version keeps 14 glyphs around all the time, namely
    // ÇOÇPÇQÇRÇSÇTÇUÇVÇWÇXÇfÇÕÇ¢Ç¶ (the last 3 can spell yes and no)
    numAllocatedGlyphs_ = 14;
    for (int i = 14; i < 0x80; i++)
    {
        renderGlyphs_[i].Destroy();
        glyphRefcounts_[i] = 0;
    }
    if (textureArena_ != NULL)
        textureArena_->Reset();
}

unsigned short TextManager::AllocateTextGlyphs(const char *text, unsigned short *outWords, unsigned char fontSize)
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
            outWords[dstIndex] = control;
            srcIndex += 2;
            dstIndex++;
            counter++;

            // bitwise or instead of logical or!
            if (control == ControlWord_X | control == ControlWord_Y | control == ControlWord_W | control == ControlWord_H)
            {
                memcpy(outWords + dstIndex, transformedText + srcIndex, 2);
                srcIndex += 2;
                dstIndex++;
                counter++;
            }
            else if (control == ControlWord_XY | control == ControlWord_WH)
            {
                memcpy(outWords + dstIndex, transformedText + srcIndex, 4);
                srcIndex += 4;
                dstIndex += 2;
                counter += 2;
            }
        }
        else
        {
            int glyphIndex = GetNextFontGlyphIndex(fontSize, transformedText + srcIndex);
            if (glyphIndex != -1)
            {
                int resourceIndex = GetAllocatedGlyphHandle(transformedText + srcIndex, fontSize);
                if (resourceIndex == -1)
                {
                    outWords[dstIndex] = AllocateTextGlyph(transformedText + srcIndex, glyphIndex, fontSize);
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
            }
            else
            {
                outWords[dstIndex] = ControlWord_Unknown_ff19;
            }
            srcIndex += 2;
            dstIndex++;
            counter++;
        }
    }
    if (textureArena_ != NULL)
        textureArena_->Save();
    return counter;
}

void TextManager::DrawAllocatedText(const unsigned short* words, int x, int y,
    unsigned short color, int spacingX, int, bool use2D)
{
    if (words == NULL || !isManualTextMode_ || words[0] == 0xffff)
        return;

    // it gets even sillier in the original!
    if (words[0] == 0 && words[0] == words[1] && words[0] == words[2] &&
        words[0] == words[3] && words[0] == words[4])
        return;

    GXFIFO_MATRIX_PUSH = 0;
    int wordIdx = 0;
    int currentX = x;
    int currentY = y;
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
                y += 17;
                continue;
            }
            if (thisWord == ControlWord_FullSpace)
            {
                currentX += spacingX;
                continue;
            }
            if (thisWord == ControlWord_HalfSpace)
            {
                currentX += spacingX >> 1;
                continue;
            }
            if (thisWord == ControlWord_Unknown_ff19)
            {
                currentX += spacingX;
                continue;
            }
            if (thisWord == ControlWord_X)
            {
                currentX = x + words[wordIdx];
                wordIdx++;
                continue;
            }
            if (thisWord == ControlWord_Y)
            {
                currentY = y + words[wordIdx];
                wordIdx++;
                continue;
            }
            if (thisWord == ControlWord_XY)
            {
                currentX = x + words[wordIdx++];
                currentY = y + words[wordIdx++];
                continue;
            }
            if (thisWord == ControlWord_W)
            {
                currentX += words[wordIdx];
                wordIdx++;
                continue;
            }
            if (thisWord == ControlWord_H)
            {
                currentY += words[wordIdx];
                wordIdx++;
                continue;
            }
            if (thisWord == ControlWord_WH)
            {
                currentX += words[wordIdx++];
                currentY += words[wordIdx++];
                continue;
            }
            break;
        }
        if (thisWord >= 0x80)
            break;
        RenderGlyph* glyph = &renderGlyphs_[thisWord];
        if (glyph->bitAllocationIndex < 0)
            break;
        glyph->drawX = currentX;
        glyph->drawY = currentY;
        glyph->drawZ = 0;
        if (use2D)
        {
            unsigned char paletteIndex = 15;
            if (color != 0x7fff)
                paletteIndex = 5;
            RenderGlyph2D(bgRenderer_, glyph, currentX, currentY, paletteIndex);
        }
        else
            glyph->Draw3D(color, NULL, 31);

        currentX += spacingX;
    }
    GXFIFO_MATRIX_POP = 1;
}

int TextManager::MeasureAllocatedText(int argFontSize, const unsigned short* wordList, int numWords)
{
    if (wordList == NULL)
        return 0;
    if (numWords < 0)
        return 0;
    int fontSize;
    switch (argFontSize)
    {
    case 10: fontSize = 10; break;
    case 12: fontSize = 12; break;
    default: return 0;
    }

    int currentX = 0;
    int otherX = 0;
    for (int i = 0; i < numWords; i++)
    {
        unsigned short word = wordList[i];
        if (word == ControlWord_End)
            break;
        else if (word == ControlWord_LineBreak || word == ControlWord_Add ||
            word == ControlWord_Time || word == ControlWord_PadWait || 
            word == ControlWord_PadT || word == ControlWord_PadWaitNoCursor ||
            word == ControlWord_YesNo || word == ControlWord_NoYes ||
            word == ControlWord_YesNo_NotSe || word == ControlWord_YesNo_NotSe_IIE)
        {
        }
        else if (word == ControlWord_HalfSpace)
        {
            currentX += fontSize >> 1;
        }
        else if (word == ControlWord_X)
        {
            i++;
            if (otherX < wordList[i])
                otherX = wordList[i];

            int tmp = currentX;
            currentX = otherX;
            otherX = tmp;
        }
        else if (word == ControlWord_Y)
        {
            i++;
        }
        else if (word == ControlWord_XY)
        {
            unsigned short nextWord = wordList[i + 1];
            i += 2;
            if (otherX < nextWord)
                otherX = nextWord;
            
            int tmp = currentX;
            currentX = otherX;
            otherX = tmp;
        }
        else if (word == ControlWord_W)
        {
            unsigned short nextWord = wordList[i + 1];
            i += 2;
            currentX += nextWord;
        }
        else if (word == ControlWord_H)
        {
            i++;
        }
        else if (word == ControlWord_WH)
        {
            unsigned short nextWord = wordList[i + 1];
            i += 2;
            currentX += nextWord;
        }
        else
            currentX += fontSize;
    }
    if (currentX < otherX)
        currentX = otherX;
    return currentX;
}

void TextManager::FreeTextGlyphs(int fontSize, unsigned short* wordList, int len)
{
    if (wordList == NULL || len < 0)
        return;

    unsigned char fontSizeU8 = fontSize;

    for (int i = 0; i < len; i++)
    {
        unsigned short word = wordList[i];
        wordList[i] = ControlWord_End;
        if (word == ControlWord_End)
            return;

        if ((word & 0xff00) == 0xff00 || word < 14 || word >= 0x80)
            continue;

        RenderGlyph* rglyph = &renderGlyphs_[word];
        if (rglyph->bitAllocationIndex < 0 || fontSizeU8 != rglyph->fontSize)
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
    partyMemberIndex_ = -1;
    memset(actorString_, 0, sizeof(actorString_));
    memset(selectionString_, 0, sizeof(selectionString_));
    memset(targetString_, 0, sizeof(targetString_));
    memset(actionString_, 0, sizeof(actionString_));
    memset(reflexString_, 0, sizeof(reflexString_));
    memset(customStrings_, 0, sizeof(customStrings_));
    memset(customNumbers_, 0, sizeof(customNumbers_));
    memset(numberAlignments_, 0, sizeof(numberAlignments_));
    memset(numberLengths_, 0, sizeof(numberLengths_));
    combatTextNumber_ = 0;
    unknown_901_ = 0;
    unknown_8f0_ = 0;
    unknown_2e8_ = 0;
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

void TextManager::StoreCombatTextNumber(int number)
{
    combatTextNumber_ = number;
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

void TextManager::ProcessMarkup(int fontSize, const char* input, char* output)
{
    SubstituteJpnVariables(fontSize, input, output);
}

int TextManager::GetNumberLength(int n)
{
    int length = 0;
    if (n < 0)
        length = 1;
    // do-while vs while only matters if n = 0 to start, then
    // length = 1 for n < 0 makes this correct
    do
    {
        n /= 10;
        length++;
    } while (n != 0);
    return length;
}

void TextManager::SetObjRenderer(OBJTextUI* ui)
{
    objRenderer_ = ui;
}

#endif