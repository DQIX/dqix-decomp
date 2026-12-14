#include "UI/Text.h"
#include "UI/BGTextUIControl.h"
#include "Graphics/OBJBlitter.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/BGBases.h"
#include "NitroSDK/LoadToVRAM.h"
#include <asmhacks.h>

#if defined(jpn)
#define func_02005a94 func_020059b0
#define func_020d2ff0 func_020d4a54
#endif

extern "C"
{
    // probably atoi
    int func_02005a94(const char*);

    // alternate strlen
    int func_020d2ff0(const char*);
}

// space size?
extern const unsigned char data_020e7bd6[2]; // { 2, 3 }
extern const unsigned char data_020e7bd8[2]; // { 2, 3 }
extern const char data_020e7bda[2]; // "/"
extern const unsigned char data_020e7bdc[2]; // { 2, 3 }

void BGTextUIControl::GetElementBounds(short elementID, short* outX, short* outY, short* outW, short* outH) const
{
    if (elementID < 0 || elementID >= 18)
        return;
    *outX = elementXValues_[elementID];
    *outY = elementYValues_[elementID];
    *outW = elementWidths_[elementID];
    *outH = elementHeights_[elementID];
}

void BGTextUIControl::SetElementBounds(short elementID, short x, short y, short w, short h)
{
    if (elementID < 0 || elementID >= 18)
        return;
    elementXValues_[elementID] = x;
    elementYValues_[elementID] = y;
    elementWidths_[elementID] = w;
    elementHeights_[elementID] = h;
}

void BGTextUIControl::Reset()
{
    next_ = NULL;
    layer_ = NULL;
    charBuffer_ = NULL;
    ClearElementBounds();
    status_ = 0;
    charVramOffset_ = 0;
    charBufferSize_ = 0;
    leftTile_ = 0;
    topTile_ = 0;
    widthInTiles_ = 0;
    heightInTiles_ = 0;
    textXOffset_ = 4;
    textYOffset_ = 4;
    hSpacing_ = 10;
    vSpacing_ = 11;
    hSpacingOverride_ = 0;
    vSpacingOverride_ = 0;
    cursorX_ = 0;
    cursorY_ = 0;
    visibleHeightInTiles_ = 0;
    paletteIndex_ = 0;
    flags_ = 0;
    unknown_c4_ = 0xff;
    unknown_c6_ = 2;
    fontSize_ = 10;

    sprite_.Reset();

    pageNumbersEnabled_ = false;
    unknown_bits_d8_ = 0;
    currentPageNumber_ = 0;
    pageCount_ = 0;
    pageNumberDirty_ = true;
#ifdef usa
    isCharDataPersistent_ = false;
#endif

    memset(backgroundMargins_, 0, sizeof(backgroundMargins_));
}

void BGTextUIControl::Destroy()
{
    sprite_.MaybeDestroy();
    Reset();
}

void BGTextUIControl::SetMargins(const char* margins)
{
    memset(backgroundMargins_, 0, sizeof(backgroundMargins_));
    if (margins != NULL)
        memcpy(backgroundMargins_, margins, sizeof(backgroundMargins_));
}

void BGTextUIControl::AllocateSprite(SafeAllocator *allocator, void *pixelBuffer, unsigned int indexBufferSize)
{
    sprite_.indexBuffer = (unsigned short*)allocator->Allocate(indexBufferSize);
    charBuffer_ = (unsigned char*)pixelBuffer;
}

bool BGTextUIControl::IsFullyLoaded() const
{
    return status_ == 3;
}

bool BGTextUIControl::IsIndexBufferUsable() const
{
    if (sprite_.indexBuffer == NULL)
        return false;
    if (status_ == 0)
        return false;
    return true;
}

void BGTextUIControl::UseDefaultSettings()
{
    status_ = 0;
    leftTile_ = 0;
    topTile_ = 0;
    widthInTiles_ = 0;
    heightInTiles_ = 0;
    textXOffset_ = 4;
    textYOffset_ = 4;
    hSpacingOverride_ = 0;
    vSpacingOverride_ = 0;
    visibleHeightInTiles_ = 0;
    flags_ &= ~UIControlFlags_HasPageArrows;
    pageNumbersEnabled_ = false;
    pageNumberDirty_ = false;
#ifdef usa
    isCharDataPersistent_ = false;
#endif
    unknown_c4_ = 0xff;
    flags_ = 0;
    memset(backgroundMargins_, 0, sizeof(backgroundMargins_));
}

void BGTextUIControl::Update(int numTicks)
{
    if (!(flags_ & UIControlFlags_Created))
        return;
    switch (status_)
    {
    case 0:
    case 3:
        break;
    case 1:
        visibleHeightInTiles_ = heightInTiles_;
        status_++;
        AssignIndices();
        break;
    case 2:
        AssignIndices();
        break;
    case 4:
        status_ = 3;
        break;
    }
    RefreshPageNumberGraphics(true);
}

void BGTextUIControl::Display()
{
    if (layer_ == NULL)
        return;
    if (!(flags_ & UIControlFlags_Created) || status_ == 0)
        return;
    if (flags_ & UIControlFlags_MaybeHidden)
        return;

    layer_->BlitSprite(&sprite_,
        0, 0, leftTile_, topTile_, sprite_.width, visibleHeightInTiles_, paletteIndex_);
}

void BGTextUIControl::FullUpdate()
{
    Update(1);
    AssignIndices();
}

void BGTextUIControl::Create(const char *markup, int vramOffset, int unused,
    bool vCentering, bool expandToFit, unsigned char fontIndex)
{
    if (layer_ == NULL || charBuffer_ == NULL || markup == NULL)
        return;

    ClearElementBounds();

    int width = widthInTiles_ * 8;
    if (!(flags_ & UIControlFlags_Borderless)) width -= 4;
    if (expandToFit) width = 256;
    char processedMarkup[0x800] = {0};
#if defined(usa)
    TextManager::GetInstance()->ProcessMarkup(fontSize_, markup, processedMarkup, width, textXOffset_, fontIndex);
    // return value is parameter of <ENC=...> tag, why use it as border size?!
    short prepareTextReturnValue = PrepareText(processedMarkup, unused, vCentering, expandToFit, fontIndex);
    PrepareMenu(processedMarkup, prepareTextReturnValue, fontIndex);
#elif defined(jpn)
    TextManager::GetInstance()->ProcessMarkup(fontSize_, markup, processedMarkup);
    // return value is parameter of <ENC=...> tag, why use it as border size?!
    short prepareTextReturnValue = PrepareText(processedMarkup, unused, vCentering, expandToFit);
    PrepareMenu(processedMarkup, prepareTextReturnValue);
#endif
    
    charVramOffset_ = vramOffset;
    VRAMLoadProc loadProc = GetCharVRAMLoadProc(layer_->GetEngine(), layer_->GetBGIndex());
    CleanInvalidateCacheRange(charBuffer_, charBufferSize_);
    loadProc(charBuffer_, charVramOffset_, charBufferSize_);
    if (flags_ & UIControlFlags_Created)
    {
        visibleHeightInTiles_ = 0;
        short tilesY = heightInTiles_;
        short tilesX = widthInTiles_;
        int tileBufferLength = tilesX * tilesY * 2;
        sprite_.width = tilesX;
        sprite_.height = tilesY;
        sprite_.bufferSize = tileBufferLength;
        paletteIndex_ = 0;
        status_ = 1;
    }
    else
    {
        flags_ |= UIControlFlags_Created;
        visibleHeightInTiles_ = 0;
        int tileBufferLength = widthInTiles_ * heightInTiles_ * 2;
        memset(sprite_.indexBuffer, 0, tileBufferLength);
        short tilesY = heightInTiles_;
        short tilesX = widthInTiles_;
        sprite_.width = tilesX;
        sprite_.height = tilesY;
        sprite_.bufferSize = tileBufferLength;
        paletteIndex_ = 0;
        status_ = 1;
    }
}

#if defined(usa)
void BGTextUIControl::LoadMenuPage(const char* markup, bool expandToFit, unsigned char fontIndex)
#elif defined(jpn)
void BGTextUIControl::LoadMenuPage(const char* markup, bool expandToFit)
#endif
{
    if (layer_ == NULL || charBuffer_ == NULL || markup == NULL)
        return;

    short tilesX = widthInTiles_;
    short tilesY = heightInTiles_;
    short textX = textXOffset_;
    short textY = textYOffset_;

    int width = widthInTiles_ * 8 - 4;
    if (expandToFit)
        width = 256;
    short fieldB4 = hSpacing_;
    short lineSpacing = vSpacing_;
    int bufferSize = charBufferSize_;
    char processedMarkup[0x800] = {0};
#if defined(usa)
    TextManager::GetInstance()->ProcessMarkup(fontSize_, markup, processedMarkup, width, textX, fontIndex);
    short prepareTextReturnValue = PrepareText(processedMarkup, 0, false, expandToFit, fontIndex);
#elif defined(jpn)
    TextManager::GetInstance()->ProcessMarkup(fontSize_, markup, processedMarkup);
    short prepareTextReturnValue = PrepareText(processedMarkup, 0, false, expandToFit);
#endif

    // Why are we rewriting these values?
    widthInTiles_ = tilesX;
    heightInTiles_ = tilesY;
    textXOffset_ = textX;
    textYOffset_ = textY;
    hSpacing_ = fieldB4;
    vSpacing_ = lineSpacing;
    charBufferSize_ = bufferSize;

#if defined(usa)
    PrepareMenu(processedMarkup, prepareTextReturnValue, fontIndex);
#elif defined(jpn)
    PrepareMenu(processedMarkup, prepareTextReturnValue);
#endif
    RefreshPageNumberGraphics(false);
    VRAMLoadProc loadProc = GetCharVRAMLoadProc(layer_->GetEngine(), layer_->GetBGIndex());
    CleanInvalidateCacheRange(charBuffer_, charBufferSize_);
    loadProc(charBuffer_, charVramOffset_, charBufferSize_);
}

void BGTextUIControl::FillRectangle(int colorIndex, short left, short top, short right, short bottom)
{
    if (right < 0 || bottom < 0)
        return;

    short pixelHeight = GetHeight();
    short pixelWidth = GetWidth();
    
    if (pixelWidth < right)
        return;
    if (pixelHeight < bottom)
        return;

    if (left == right || top == bottom)
        return;

    unsigned char highMask, lowMask;
    lowMask = colorIndex & 0xf;
    highMask = lowMask << 4;

    for (short y = top; y < bottom; y++)
    {
        short tileY = y >> 3;
        short rowInTile = y & 7;
        short rowInTileOffset = rowInTile << 2;
        
        int tileYBase = tileY * widthInTiles_;
        for (short x = left; x < right; x++)
        {
            short colInTile = x & 7;
            short colInTileOffset = colInTile >> 1;
            short tileX = x >> 3;
            short tileIndex = tileYBase + tileX;
            short byteIndex;
            byteIndex = tileIndex << 5;
            byteIndex += colInTileOffset;
            byteIndex += rowInTileOffset;
            
            unsigned char* pByte = &charBuffer_[byteIndex];
            if (x & 1)
            {
                *pByte &= 0xf;
                *pByte |= highMask;
            }
            else
            {
                *pByte &= 0xf0;
                *pByte |= lowMask;
            }
        }
    }
}

#if defined(usa)
void BGTextUIControl::PrepareMenu(const char* markup, short border, unsigned char font)
{
    if (markup == NULL)
        return;
    const char* readCursor = markup;

    unsigned char lastGlyphIndex;
    unsigned char thisGlyphIndex;
    int sltElement;
    bool titleActive = false;
    lastGlyphIndex = 0xff;
    flags_ &= ~UIControlFlags_ElementHighlighted;
    sltElement = -1;
    short bytesPerRow = (widthInTiles_ * 8) >> 1;
    short bytesPerLine = vSpacing_ * bytesPerRow;
    int currentElement;
    short currentX;
    short currentY = textYOffset_;
    unsigned char* pixelData = charBuffer_;
    unsigned char* pixelWriteCursor = pixelData + currentY * bytesPerRow;
    short dotCount = 0;
    short dotSize = 0;
    bool hasWireBorder = false;
    short wiredObjectWidth = 0;
    short wiredPaddingL = 0, wiredPaddingT = 0, wiredPaddingR = 0, wiredPaddingB = 0;
    int cursorIndex;
    int upAIndex = -1;
    int upBIndex = -1;
    int downAIndex = -1;
    cursorIndex = -1;
    int downBIndex = -1;
    int frameElement = -1;
    short frameMarginL = 0, frameMarginT = 0, frameMarginR = 0, frameMarginB = 0;
    currentElement = -1;
    int fontHeight = fontSize_;
    
    currentX = textXOffset_;
    short previousX;
    
    short lineSpacing = vSpacing_;

    if (isCharDataPersistent_)
        memcpy(charBuffer_, (char*)GetSubBG2CharacterBase() + charVramOffset_, charBufferSize_);
    else
        memset(charBuffer_, 0, charBufferSize_);

    int fillColor;
    if (flags_ & UIControlFlags_TransparentBackground)
        fillColor = 0;
    else
    {
        if (!isCharDataPersistent_)
        {
            short boxX = 0;
            short boxY = 0;
            short boxW = widthInTiles_ * 8;
            short boxH = heightInTiles_ * 8;
            boxY += backgroundMargins_[0];
            boxH -= backgroundMargins_[0] + backgroundMargins_[1];
            boxX += backgroundMargins_[2];
            boxW -= backgroundMargins_[2] + backgroundMargins_[3];
            // bug? this function should take left,top,right,bottom
            // but we treat the arguments like x,y,w,h
            FillRectangle2(0x10 | 0x01, boxX, boxY, boxW, boxH);
            RoundBackgroundCorners();
        }
        fillColor = 0x10 | 0x01;
    }

    if (border > 0)
    {
        short left = 0;
        short top = 0;
        short right = widthInTiles_ * 8;
        short bottom = heightInTiles_ * 8;
        FillRectangle(3, left, top, right, bottom);
        FillRectangle(fillColor, left + border, top + border, right - border, bottom - border);
    }
    else if (!(flags_ & UIControlFlags_Borderless))
    {
        DrawRoundedRectangleBorder(0, 0, widthInTiles_, heightInTiles_, backgroundMargins_);
    }

    unsigned char colorHigh = 0xf0;
    unsigned char colorLow = 0x0f;
    unsigned char prevColorHigh = 0xf0;
    unsigned char prevColorLow = 0xf;

    while (*readCursor != 0)
    {
        char ch0 = readCursor[0];
        char ch1 = readCursor[1];

        if ((ch0 == '\\' && ch1 == 'n') || (ch0 == '\r' && ch1 == '\n'))
        {
            currentY += lineSpacing;
            currentX = textXOffset_;
            readCursor += 2;
            pixelWriteCursor += bytesPerLine;
            continue;
        }

        if (ch0 == '\n')
        {
            currentY += lineSpacing;
            currentX = textXOffset_;
            readCursor += 1;
            pixelWriteCursor += bytesPerLine;
            continue;
        }

        if (ch0 == '<')
        {
            bool tagHandled = true;
            const char* tagCursor = readCursor + 1;
            short tagValues[8];
            if (CheckValueTag(&tagCursor, "SIZE=", tagValues, 1))
            {
                switch (tagValues[0])
                {
                case 8:
                    fontHeight = 8;
                    lineSpacing = 9;
                    break;
                case 12:
                    fontHeight = 12;
                    lineSpacing = 13;
                    break;
                default:
                    fontHeight = 10;
                    lineSpacing = vSpacing_;
                    break;
                }
                if (vSpacingOverride_ != 0)
                    lineSpacing = vSpacingOverride_;
            }
            else if (CheckValueTag(&tagCursor, "X=", tagValues, 1))
            {
                currentX = tagValues[0];
                lastGlyphIndex = 0xff;
            }
            else if (CheckValueTag(&tagCursor, "Y=", tagValues, 1))
            {
                currentY = tagValues[0];
                pixelWriteCursor = pixelData + bytesPerRow * currentY;
                lastGlyphIndex = 0xff;
            }
            else if (CheckValueTag(&tagCursor, "XY=", tagValues, 2))
            {
                currentY = tagValues[1];
                currentX = tagValues[0];
                pixelWriteCursor = pixelData + bytesPerRow * currentY;
                lastGlyphIndex = 0xff;
            }
            else if (CheckValueTag(&tagCursor, "W=", tagValues, 1))
            {
                currentX += tagValues[0];
                lastGlyphIndex = 0xff;
            }
            else if (CheckValueTag(&tagCursor, "H=", tagValues, 1))
            {
                pixelWriteCursor += bytesPerRow * tagValues[0];
                currentY += tagValues[0];
                lastGlyphIndex = 0xff;
            }
            else if (CheckValueTag(&tagCursor, "WH=", tagValues, 2))
            {
                currentX += tagValues[0];
                currentY += tagValues[1];
                pixelWriteCursor += bytesPerRow * tagValues[1];
                lastGlyphIndex = 0xff;
            }
            else if (CheckValueTag(&tagCursor, "LINE=", tagValues, 1))
            {
                // argument is y-coordinate, horizontal line across entire control
                DrawDividingLine(tagValues[0]);
            }
            else if (CheckValueTag(&tagCursor, "LINEX=", tagValues, 4))
            {
                // (color, left, right, y) (note y constant along this line)
                FillRectangle((unsigned char)tagValues[0], tagValues[1], tagValues[3], tagValues[2], tagValues[3] + 1);
            }
            else if (CheckValueTag(&tagCursor, "LINEY=", tagValues, 4))
            {
                // (color, x, top, bottom) (note x constant along this line)
                FillRectangle((unsigned char)tagValues[0], tagValues[1], tagValues[2], tagValues[1] + 1, tagValues[3]);
            }
            else if (CheckValueTag(&tagCursor, "WHITE", tagValues, 0))
            {
                colorHigh = 0xf0;
                colorLow = 0x0f;
            }
            else if (CheckValueTag(&tagCursor, "YELLOW", tagValues, 0))
            {
                colorHigh = 0xd0;
                colorLow = 0xd;
            }
            else if (CheckValueTag(&tagCursor, "PINK", tagValues, 0))
            {
                colorHigh = 0xb0;
                colorLow = 0xb;
            }
            else if (CheckValueTag(&tagCursor, "RED", tagValues, 0))
            {
                colorHigh = 0x90;
                colorLow = 0x9;
            }
            else if (CheckValueTag(&tagCursor, "PLTT=", tagValues, 1))
            {
                tagValues[0] &= 0xf;
                colorHigh = (unsigned char)(tagValues[0] << 4);
                colorLow = (unsigned char)tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "SDRC=", tagValues, 5))
            {
                FillRectangle((unsigned char)tagValues[0], tagValues[1], tagValues[2], tagValues[1] + tagValues[3], tagValues[2] + tagValues[4]);
            }
            else if (CheckValueTag(&tagCursor, "ENC=", tagValues, 1))
            {
            }
            else if (CheckValueTag(&tagCursor, "N=", tagValues, 1))
            {
                currentElement = tagValues[0];
                if (currentElement >= 0 && currentElement < 18)
                {
                    elementXValues_[currentElement] = currentX;
                    elementYValues_[currentElement] = currentY;
                }
                if (currentElement >= 0 && currentElement == sltElement)
                {
                    prevColorHigh = colorHigh;
                    prevColorLow = colorLow;
                    colorHigh = 0xe0; // light gray
                    colorLow = 0xe;
                }
                else if (currentElement >= 0 && currentElement == frameElement)
                {
                    prevColorHigh = colorHigh;
                    prevColorLow = colorLow;
                    colorHigh = 0x50; // green
                    colorLow = 0x5;
                }
            }
            else if (CheckValueTag(&tagCursor, "/N", tagValues, 0))
            {
                if (currentElement >= 0)
                {
                    if (currentElement == sltElement || currentElement == frameElement)
                    {
                        colorHigh = prevColorHigh;
                        colorLow = prevColorLow;
                    }
                }
                if (currentElement >= 0 && currentElement < 18)
                {
                    elementWidths_[currentElement] = currentX - elementXValues_[currentElement];
                    elementHeights_[currentElement] = fontHeight + (currentY - elementYValues_[currentElement]) + 1;
                    if (elementWidths_[currentElement] < 4)
                        elementWidths_[currentElement] = 4;
                }
                if (frameElement >= 0 && currentElement == frameElement)
                {
                    if (!(flags_ & UIControlFlags_Borderless) && (upAIndex >= 0 || upBIndex >= 0 || downAIndex >= 0 || downBIndex >= 0))
                    {
                        elementXValues_[currentElement] -= frameMarginL + unknown_c6_;
                        elementYValues_[currentElement] -= frameMarginT;
                        elementWidths_[currentElement] += frameMarginL + frameMarginR;
                        elementHeights_[currentElement] += frameMarginT + frameMarginB;
                    }
                    flags_ |= UIControlFlags_ElementHighlighted;
                }
                if (!(flags_ & UIControlFlags_Borderless) && hasWireBorder)
                {
                    elementWidths_[currentElement] = wiredObjectWidth;
                    short eltX = elementXValues_[currentElement];
                    short eltW = elementWidths_[currentElement];
                    short eltY = elementYValues_[currentElement];
                    short eltH = elementHeights_[currentElement];
                    short eltLeft = eltX - wiredPaddingL;
                    short eltRight = wiredPaddingR + (eltX + eltW);
                    short eltTop = eltY - wiredPaddingT;
                    short eltBottom = wiredPaddingB + (eltY + eltH);
                    FillRectangle(3, eltLeft + 1, eltTop, eltRight - 1, eltTop + 1);
                    FillRectangle(3, eltLeft + 1, eltBottom - 1, eltRight - 1, eltBottom);
                    FillRectangle(3, eltLeft, eltTop + 1, eltLeft + 1, eltBottom - 1);
                    FillRectangle(3, eltRight - 1, eltTop + 1, eltRight, eltBottom - 1);
                }
                currentElement = -1;
            }
            else if (CheckValueTag(&tagCursor, "SOLID=", tagValues, 2))
            {
            }
            else if (CheckValueTag(&tagCursor, "FRAME=", tagValues, 5))
            {
                frameElement = tagValues[0];
                frameMarginL = tagValues[1];
                frameMarginT = tagValues[2];
                frameMarginR = tagValues[3];
                frameMarginB = tagValues[4];
            }
            else if (CheckValueTag(&tagCursor, "CURSOR=", tagValues, 1))
            {
                cursorIndex = tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "UA=", tagValues, 3))
            {
                upAIndex = (char)tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "UB=", tagValues, 3))
            {
                upBIndex = (char)tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "DA=", tagValues, 3))
            {
                downAIndex = (char)tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "DB=", tagValues, 3))
            {
                downBIndex = (char)tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "WIRE=", tagValues, 5))
            {
                hasWireBorder = true;
                wiredObjectWidth = tagValues[0];
                wiredPaddingL = tagValues[1];
                wiredPaddingT = tagValues[2];
                wiredPaddingR = tagValues[3];
                wiredPaddingB = tagValues[4];
                if (wiredObjectWidth == 0)
                    hasWireBorder = false;
            }
            else if (CheckValueTag(&tagCursor, "TEN=", tagValues, 2))
            {
                dotCount = tagValues[0];
                dotSize = tagValues[1];
            }
            else if (CheckValueTag(&tagCursor, "TITLE=", tagValues, 1))
            {
                titleActive = true;
                DrawDividingLine(tagValues[0]);
                pixelWriteCursor = pixelData + textYOffset_ * bytesPerRow;
                currentY = (tagValues[0] - 10) >> 1;
            }
            else if (CheckValueTag(&tagCursor, "/TITLE", tagValues, 0))
            {
                if (titleActive)
                {
                    currentY = textYOffset_;
                    currentX = textXOffset_;
                    pixelWriteCursor = pixelData + currentY * bytesPerRow;
                    titleActive = false;
                }
            }
            else if (CheckValueTag(&tagCursor, "SLT=", tagValues, 1))
            {
                sltElement = tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "XR=", tagValues, 1))
            {
                currentX = tagValues[0];
                lastGlyphIndex = 0xff;
                previousX = currentX;
                char rightText[256] = {0};
                const char* textStart = tagCursor;
                const char* textEnd = strstr(textStart, "</XR>");
                if (textEnd != NULL)
                {
                    int length = textEnd - textStart;
                    if (length < 256)
                    {
                        memcpy(rightText, textStart, length);
                        currentX -= MeasureTextWidth(rightText, font);
                    }
                }
            }
            else if (CheckValueTag(&tagCursor, "/XR", tagValues, 0))
            {
                currentX = previousX;
                lastGlyphIndex = 0xff;
            }
            else
                tagHandled = false;

            if (tagHandled)
            {
                readCursor = tagCursor;
                continue;
            }
        }

        unsigned char xAdvance = data_020e7bdc[font] + 1;
        int nextGlyph = GetNextFontGlyphIndex(readCursor, font);
        if (nextGlyph >= 0)
        {
            thisGlyphIndex = nextGlyph;
            VarWidthGlyph* glyph = GetFontGlyphByIndex(nextGlyph, font);
            currentX += GetFontGlyphKerning(lastGlyphIndex, thisGlyphIndex, font);
            BlitGlyph(glyph, currentX, currentY, colorLow, font);
            lastGlyphIndex = thisGlyphIndex;
            xAdvance = glyph->width + 1;
            readCursor += glyph->tagLength;
        }
        else
        {
            if (ch0 != ' ')
                BlitGlyph(GetFontGlyphByIndex(0, font), currentX, currentY, colorLow, font);
            readCursor += 1;
        }
        currentX += xAdvance;
    }
    
    if (flags_ & UIControlFlags_HasPageArrows)
        DrawPageArrows();

    if (!(flags_ & UIControlFlags_Borderless))
    {
        if (frameElement >= 0)
            flags_ |= UIControlFlags_ElementHighlighted;
        if (cursorIndex >= 0)
        {
            short cursorX = elementXValues_[cursorIndex] - 8;
            short cursorY = elementYValues_[cursorIndex] - 1;
            cursorX_ = cursorX;
            cursorY_ = cursorY;
            BlitGrayCursor(cursorX, cursorY);
        }
    }
    if (dotCount > 0 && dotSize > 0)
    {
        short bottom = currentY + fontHeight;
        short drawX = (short)(widthInTiles_ * 8) - (dotSize * 2 + 2);
        short drawY = bottom - dotSize;
        for (short i = 0; i < dotCount; i++)
        {
            FillRectangle(15, drawX, drawY, drawX + dotSize, drawY + dotSize);
            drawX -= dotSize * 2;
        }
    }

    // nonsense usage of pixelWriteCursor to prevent it being optimized out
    if (ALWAYS_FALSE())
        *pixelWriteCursor = 0;
}
#elif defined(jpn)
void BGTextUIControl::PrepareMenu(const char* markup, short border)
{
    int currentElement;
    int fontHeight;

    if (markup == NULL)
        return;
    const char* readCursor = markup;

    int sltElement = -1;
    bool titleActive = false;
    flags_ &= ~UIControlFlags_ElementHighlighted;
    short bytesPerRow = (widthInTiles_ * 8) >> 1;
    short bytesPerLine = vSpacing_ * bytesPerRow;
    short currentX, currentY;
    currentY = textYOffset_;
    unsigned char* pixelData = charBuffer_;
    short dotCount = 0;
    short dotSize = 0;
    bool hasWireBorder = false;
    short wiredObjectWidth = 0;
    short wiredPaddingL = 0, wiredPaddingT = 0, wiredPaddingR = 0, wiredPaddingB = 0;

    int cursorIndex;
    int upAIndex, upBIndex, downAIndex, downBIndex;
    upAIndex = -1;
    upBIndex = -1;
    downAIndex = -1;
    cursorIndex = -1;
    downBIndex = -1;
    unsigned char upAShift = 0, upBShift = 0, downAShift = 0, downBShift = 0;
    char upAFaint = 0, upBFaint = 0, downAFaint = 0, downBFaint = 0;   

    int frameElement = -1;
    short frameMarginL = 0, frameMarginT = 0, frameMarginR = 0, frameMarginB = 0;
    currentElement = -1;
    fontHeight = fontSize_;    
    
    unsigned char* pixelWriteCursor = pixelData + currentY * bytesPerRow;
    currentX = textXOffset_;
    
    short hSpacing = hSpacing_;
    short vSpacing = vSpacing_;

    memset(charBuffer_, 0, charBufferSize_);

    int fillColor;
    if (flags_ & UIControlFlags_TransparentBackground)
        fillColor = 0;
    else
    {
        short boxX = 0;
        short boxY = 0;
        short boxW = widthInTiles_ * 8;
        short boxH = heightInTiles_ * 8;
        boxY += backgroundMargins_[0];
        boxH -= backgroundMargins_[0] + backgroundMargins_[1];
        boxX += backgroundMargins_[2];
        boxW -= backgroundMargins_[2] + backgroundMargins_[3];
        // bug? this function should take left,top,right,bottom
        // but we treat the arguments like x,y,w,h
        FillRectangle2(0x10 | 0x01, boxX, boxY, boxW, boxH);
        RoundBackgroundCorners();
        fillColor = 0x10 | 0x01;
    }

    bool foundFuriganaSlash;
    bool foundFuriganaClose;
    unsigned short furiganaMainCharCount;
    unsigned short furiganaWidth;

    short furiganaStartX, furiganaStartY;
    unsigned char prevFontHeight;
    short furiganaEndX, furiganaEndY;
    short prevHSpacing, prevVSpacing;

    if (border > 0)
    {
        short left = 0;
        short top = 0;
        short right = widthInTiles_ * 8;
        short bottom = heightInTiles_ * 8;
        FillRectangle(3, left, top, right, bottom);
        FillRectangle(fillColor, left + border, top + border, right - border, bottom - border);
    }
    else if (!(flags_ & UIControlFlags_Borderless))
    {
        DrawRoundedRectangleBorder(0, 0, widthInTiles_, heightInTiles_, backgroundMargins_);
    }

    foundFuriganaClose = false;
    furiganaMainCharCount = 0;
    furiganaWidth = 0;
    furiganaStartX = 0;
    furiganaStartY = 0;
    prevFontHeight = fontHeight;
    unsigned char colorHigh = 0xf0;
    unsigned char colorLow = 0x0f;
    unsigned char prevColorHigh = 0xf0;
    unsigned char prevColorLow = 0xf;

    while (*readCursor != 0)
    {
        char sjisBuffer[2];
        sjisBuffer[0] = readCursor[0];
        sjisBuffer[1] = readCursor[1];

        if ((sjisBuffer[0] == '\\' && sjisBuffer[1] == 'n') || (sjisBuffer[0] == '\r' && sjisBuffer[1] == '\n'))
        {
            currentY += vSpacing;
            currentX = textXOffset_;
            readCursor += 2;
            pixelWriteCursor += bytesPerLine;
            continue;
        }

        if (sjisBuffer[0] == '\n')
        {
            currentY += vSpacing;
            currentX = textXOffset_;
            readCursor += 1;
            pixelWriteCursor += bytesPerLine;
            continue;
        }

        if (*readCursor == '<')
        {
            const char* tagCursor = readCursor + 1;
            short tagValues[8];
            if (CheckValueTag(&tagCursor, "SIZE=", tagValues, 1))
            {
                switch (tagValues[0])
                {
                case 8:
                    fontHeight = 8;
                    hSpacing = 8;
                    vSpacing = 9;
                    break;
                case 12:
                    fontHeight = 12;
                    hSpacing = 12;
                    vSpacing = 13;
                    break;
                default:
                    fontHeight = 10;
                    hSpacing = hSpacing_;
                    vSpacing = vSpacing_;
                    break;
                }
                if (hSpacingOverride_ != 0)
                    hSpacing = hSpacingOverride_;
                if (vSpacingOverride_ != 0)
                    vSpacing = vSpacingOverride_;
            }
            else if (CheckValueTag(&tagCursor, "X=", tagValues, 1))
            {
                currentX = tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "Y=", tagValues, 1))
            {
                currentY = tagValues[0];
                pixelWriteCursor = pixelData + bytesPerRow * currentY;
            }
            else if (CheckValueTag(&tagCursor, "XY=", tagValues, 2))
            {
                currentY = tagValues[1];
                currentX = tagValues[0];
                pixelWriteCursor = pixelData + bytesPerRow * currentY;
            }
            else if (CheckValueTag(&tagCursor, "W=", tagValues, 1))
            {
                currentX += tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "H=", tagValues, 1))
            {
                currentY += tagValues[0];
                pixelWriteCursor += bytesPerRow * tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "WH=", tagValues, 2))
            {
                currentX += tagValues[0];
                currentY += tagValues[1];
                pixelWriteCursor += bytesPerRow * tagValues[1];
            }
            else if (CheckValueTag(&tagCursor, "LINE=", tagValues, 1))
            {
                DrawDividingLine(tagValues[0]);
            }
            else if (CheckValueTag(&tagCursor, "LINEX=", tagValues, 4))
            {
                FillRectangle((unsigned char)tagValues[0], tagValues[1], tagValues[3], tagValues[2], tagValues[3] + 1);
            }
            else if (CheckValueTag(&tagCursor, "LINEY=", tagValues, 4))
            {
                FillRectangle((unsigned char)tagValues[0], tagValues[1], tagValues[2], tagValues[1] + 1, tagValues[3]);
            }
            else if (CheckValueTag(&tagCursor, "WHITE", tagValues, 0))
            {
                colorHigh = 0xf0;
                colorLow = 0x0f;
            }
            else if (CheckValueTag(&tagCursor, "YELLOW", tagValues, 0))
            {
                colorHigh = 0xd0;
                colorLow = 0xd;
            }
            else if (CheckValueTag(&tagCursor, "PINK", tagValues, 0))
            {
                colorHigh = 0xb0;
                colorLow = 0xb;
            }
            else if (CheckValueTag(&tagCursor, "RED", tagValues, 0))
            {
                colorHigh = 0x90;
                colorLow = 0x9;
            }
            else if (CheckValueTag(&tagCursor, "PLTT=", tagValues, 1))
            {
                tagValues[0] &= 0xf;
                colorHigh = (unsigned char)(tagValues[0] << 4);
                colorLow = (unsigned char)tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "SDRC=", tagValues, 5))
            {
                FillRectangle((unsigned char)tagValues[0], tagValues[1], tagValues[2], tagValues[1] + tagValues[3], tagValues[2] + tagValues[4]);
            }
            else if (CheckValueTag(&tagCursor, "ENC=", tagValues, 1))
            {
            }
            else if (CheckValueTag(&tagCursor, "N=", tagValues, 1))
            {
                currentElement = tagValues[0];
                if (currentElement >= 0 && currentElement < 18)
                {
                    elementXValues_[currentElement] = currentX;
                    elementYValues_[currentElement] = currentY;
                }
                if (currentElement >= 0 && currentElement == sltElement)
                {
                    prevColorHigh = colorHigh;
                    prevColorLow = colorLow;
                    colorHigh = 0xe0; // light gray
                    colorLow = 0xe;
                }
                else if (currentElement >= 0 && currentElement == frameElement)
                {
                    prevColorHigh = colorHigh;
                    prevColorLow = colorLow;
                    colorHigh = 0x50; // green
                    colorLow = 0x5;
                }
            }
            else if (CheckValueTag(&tagCursor, "/N", tagValues, 0))
            {
                if (currentElement >= 0)
                {
                    if (currentElement == sltElement || currentElement == frameElement)
                    {
                        colorHigh = prevColorHigh;
                        colorLow = prevColorLow;
                    }
                }
                if (currentElement >= 0 && currentElement < 18)
                {
                    elementWidths_[currentElement] = currentX - elementXValues_[currentElement];
                    elementHeights_[currentElement] = fontHeight + (currentY - elementYValues_[currentElement]) + 1;
                }
                if (frameElement >= 0 && currentElement == frameElement)
                {
                    if (!(flags_ & UIControlFlags_Borderless) && (upAIndex >= 0 || upBIndex >= 0 || downAIndex >= 0 || downBIndex >= 0))
                    {
                        elementXValues_[currentElement] -= frameMarginL + unknown_c6_;
                        elementYValues_[currentElement] -= frameMarginT;
                        elementWidths_[currentElement] += frameMarginL + frameMarginR;
                        elementHeights_[currentElement] += frameMarginT + frameMarginB;
                    }
                    flags_ |= UIControlFlags_ElementHighlighted;
                }
                if (!(flags_ & UIControlFlags_Borderless) && hasWireBorder)
                {
                    elementWidths_[currentElement] = wiredObjectWidth;
                    short eltX = elementXValues_[currentElement];
                    short eltW = elementWidths_[currentElement];
                    short eltY = elementYValues_[currentElement];
                    short eltH = elementHeights_[currentElement];
                    short eltLeft = eltX - wiredPaddingL;
                    short eltRight = wiredPaddingR + (eltX + eltW);
                    short eltTop = eltY - wiredPaddingT;
                    short eltBottom = wiredPaddingB + (eltY + eltH);
                    FillRectangle(3, eltLeft + 1, eltTop, eltRight - 1, eltTop + 1);
                    FillRectangle(3, eltLeft + 1, eltBottom - 1, eltRight - 1, eltBottom);
                    FillRectangle(3, eltLeft, eltTop + 1, eltLeft + 1, eltBottom - 1);
                    FillRectangle(3, eltRight - 1, eltTop + 1, eltRight, eltBottom - 1);
                }
                currentElement = -1;
            }
            else if (CheckValueTag(&tagCursor, "SOLID=", tagValues, 2))
            {
            }
            else if (CheckValueTag(&tagCursor, "FRAME=", tagValues, 5))
            {
                frameElement = tagValues[0];
                frameMarginL = tagValues[1];
                frameMarginT = tagValues[2];
                frameMarginR = tagValues[3];
                frameMarginB = tagValues[4];
            }
            else if (CheckValueTag(&tagCursor, "CURSOR=", tagValues, 1))
            {
                cursorIndex = tagValues[0];
            }
            else if (CheckValueTag(&tagCursor, "UA=", tagValues, 3))
            {
                upAIndex = (char)tagValues[0];
                upAFaint = (char)tagValues[1];
                upAShift = (unsigned char)tagValues[2];
            }
            else if (CheckValueTag(&tagCursor, "UB=", tagValues, 3))
            {
                upBIndex = (char)tagValues[0];
                upBFaint = (char)tagValues[1];
                upBShift = (unsigned char)tagValues[2];
            }
            else if (CheckValueTag(&tagCursor, "DA=", tagValues, 3))
            {
                downAIndex = (char)tagValues[0];
                downAFaint = (char)tagValues[1];
                downAShift = (unsigned char)tagValues[2];
            }
            else if (CheckValueTag(&tagCursor, "DB=", tagValues, 3))
            {
                downBIndex = (char)tagValues[0];
                downBFaint = (char)tagValues[1];
                downBShift = (unsigned char)tagValues[2];
            }
            else if (CheckValueTag(&tagCursor, "WIRE=", tagValues, 5))
            {
                hasWireBorder = true;
                wiredObjectWidth = tagValues[0];
                wiredPaddingL = tagValues[1];
                wiredPaddingT = tagValues[2];
                wiredPaddingR = tagValues[3];
                wiredPaddingB = tagValues[4];
                if (wiredObjectWidth == 0)
                    hasWireBorder = false;
            }
            else if (CheckValueTag(&tagCursor, "TEN=", tagValues, 2))
            {
                dotCount = tagValues[0];
                dotSize = tagValues[1];
            }
            else if (CheckValueTag(&tagCursor, "TITLE=", tagValues, 1))
            {
                titleActive = true;
                DrawDividingLine(tagValues[0]);
                currentY = (tagValues[0] - 10) >> 1;
                pixelWriteCursor = pixelData + textYOffset_ * bytesPerRow;
            }
            else if (CheckValueTag(&tagCursor, "/TITLE", tagValues, 0))
            {
                if (titleActive)
                {
                    currentX = textXOffset_;
                    currentY = textYOffset_;
                    pixelWriteCursor = pixelData + currentY * bytesPerRow;
                    titleActive = false;
                }
            }
            else if (CheckValueTag(&tagCursor, "SLT=", tagValues, 1))
            {
                sltElement = tagValues[0];
            }
            else
            {
                while (*tagCursor != '>' && *tagCursor != 0)
                    tagCursor++;
                tagCursor++;
            }

            readCursor = tagCursor;
            continue;
        }

        if (sjisBuffer[0] == '[')
        {
            foundFuriganaSlash = false;
            foundFuriganaClose = false;
            furiganaMainCharCount = 0;
            furiganaWidth = 0;
            const char* furiganaIterator = readCursor + 1;
            while (*furiganaIterator != 0)
            {
                if (*furiganaIterator == ']')
                {
                    foundFuriganaClose = true;
                    break;
                }
                else if (*furiganaIterator == '/')
                {
                    foundFuriganaSlash = true;
                    furiganaIterator++;
                }
                else
                {
                    if (foundFuriganaSlash)
                        furiganaWidth += GetFuriganaSpacing(furiganaIterator);
                    unsigned char testCh = *furiganaIterator;
                    if ((testCh >= 0x81 && testCh <= 0x9f) || (testCh >= 0xe0 && testCh <= 0xea))
                        furiganaIterator += 2;
                    else
                        furiganaIterator++;
                    if (!foundFuriganaSlash)
                        furiganaMainCharCount++;
                }
            }
        }

        if (foundFuriganaClose)
        {
            bool atFuriganaControl = true;
            switch (sjisBuffer[0])
            {
            case '[':
                furiganaStartX = currentX;
                furiganaStartY = currentY;
                break;
            case '/':
            {
                furiganaEndX = currentX;
                furiganaEndY = currentY;
                prevHSpacing = hSpacing;
                prevVSpacing = vSpacing;
                prevFontHeight = fontHeight;
                fontHeight = 6;

                short furiganaMainWidth = (furiganaMainCharCount - 1) * hSpacing + prevFontHeight;
                short xAdjust = (furiganaMainWidth - (short)furiganaWidth) >> 1;
                currentX = furiganaStartX + xAdjust;
                currentY = furiganaStartY - 7;
                hSpacing = 7;
                break;
            }
            case ']':
                currentX = furiganaEndX;
                currentY = furiganaEndY;
                hSpacing = prevHSpacing;
                vSpacing = prevVSpacing;
                fontHeight = prevFontHeight;
                foundFuriganaClose = false;
                break;
            default:
                atFuriganaControl = false;
                break;
            }

            if (atFuriganaControl)
            {
                readCursor++;
                continue;
            }
        }

        if (fontHeight != 6 || prevFontHeight == 12)
        {
            const void* bitmap = GetMonospaceGlyphBitmap(fontHeight, sjisBuffer);
            if (bitmap != NULL)
            {
                if (fontHeight == 6)
                    BlitGlyph(bitmap, currentX, currentY, fontHeight, 0x60, 0x06);
                else
                    BlitGlyph(bitmap, currentX, currentY, fontHeight, colorHigh, colorLow);
            }
        }

        if (fontHeight == 6)
            hSpacing = GetFuriganaSpacing(sjisBuffer);
        unsigned char testCh = *readCursor;
        if ((testCh >= 0x81 && testCh <= 0x9f) || (testCh >= 0xe0 && testCh <= 0xea))
            readCursor += 2;
        else
            readCursor++;
                
        currentX += hSpacing;
    }
    
    if (flags_ & UIControlFlags_HasPageArrows)
        DrawPageArrows();

    if (!(flags_ & UIControlFlags_Borderless))
    {
        if (frameElement >= 0)
            flags_ |= UIControlFlags_ElementHighlighted;
        if (cursorIndex >= 0)
        {
            short cursorX = elementXValues_[cursorIndex] - 8;
            short cursorY = elementYValues_[cursorIndex] - 1;
            cursorX_ = cursorX;
            cursorY_ = cursorY;
            BlitGrayCursor(cursorX, cursorY);
        }
    }
    if (upAIndex >= 0)
    {
        short arrowX = elementXValues_[upAIndex] + (elementWidths_[upAIndex] - 10) / 2;
        short arrowY = frameMarginT + elementYValues_[upAIndex] - (upAShift + 5);
        if (upAFaint)
        {
            const void* bitmap = GetMonospaceGlyphBitmap(12, "Ñ®");
            if (bitmap != NULL)
                BlitBitmap1Bit(bitmap, arrowX, arrowY, 12, 12, 0xd0, 0x0d);
        }
        else
        {
            const void* bitmap = GetMonospaceGlyphBitmap(12, "Ñ®");
            if (bitmap != NULL)
                BlitBitmap1Bit(bitmap, arrowX, arrowY, 12, 12, 0xf0, 0x0f);
        }
    }
    if (upBIndex >= 0)
    {
        short arrowX = elementXValues_[upBIndex] + (elementWidths_[upBIndex] - 10) / 2;
        short arrowY = frameMarginT + elementYValues_[upBIndex] + (fontHeight + upBShift);
        if (upBFaint)
        {
            const void* bitmap = GetMonospaceGlyphBitmap(12, "Ñ®");
            if (bitmap != NULL)
                BlitBitmap1Bit(bitmap, arrowX, arrowY, 12, 12, 0xd0, 0x0d);
        }
        else
        {
            const void* bitmap = GetMonospaceGlyphBitmap(12, "Ñ®");
            if (bitmap != NULL)
                BlitBitmap1Bit(bitmap, arrowX, arrowY, 12, 12, 0xf0, 0x0f);
        }
    }
    if (downAIndex >= 0)
    {
        short arrowX = elementXValues_[downAIndex] + (elementWidths_[downAIndex] - 10) / 2;
        short arrowY = frameMarginT + elementYValues_[downAIndex] - (downAShift + 5);
        if (downAFaint)
        {
            const void* bitmap = GetMonospaceGlyphBitmap(12, "Ñ¶");
            if (bitmap != NULL)
                BlitBitmap1Bit(bitmap, arrowX, arrowY, 12, 12, 0xd0, 0x0d);
        }
        else
        {
            const void* bitmap = GetMonospaceGlyphBitmap(12, "Ñ¶");
            if (bitmap != NULL)
                BlitBitmap1Bit(bitmap, arrowX, arrowY, 12, 12, 0xf0, 0x0f);
        }
    }
    if (downBIndex >= 0)
    {
        short arrowX = elementXValues_[downBIndex] + (elementWidths_[downBIndex] - 10) / 2;
        short arrowY = frameMarginT + elementYValues_[downBIndex] + (fontHeight + downBShift);
        if (downBFaint)
        {
            const void* bitmap = GetMonospaceGlyphBitmap(12, "Ñ¶");
            if (bitmap != NULL)
                BlitBitmap1Bit(bitmap, arrowX, arrowY, 12, 12, 0xd0, 0x0d);
        }
        else
        {
            const void* bitmap = GetMonospaceGlyphBitmap(12, "Ñ¶");
            if (bitmap != NULL)
                BlitBitmap1Bit(bitmap, arrowX, arrowY, 12, 12, 0xf0, 0x0f);
        }
    }
    if (dotCount > 0 && dotSize > 0)
    {
        short bottom = currentY + fontHeight;
        short drawX = (short)(widthInTiles_ * 8) - (dotSize * 2 + 2);
        short drawY = bottom - dotSize;
        for (short i = 0; i < dotCount; i++)
        {
            FillRectangle(15, drawX, drawY, drawX + dotSize, drawY + dotSize);
            drawX -= dotSize * 2;
        }
    }

    // nonsense usage of pixelWriteCursor to prevent it being optimized out
    if (ALWAYS_FALSE())
        *pixelWriteCursor = 0;
}
#endif

#if defined(usa)
void BGTextUIControl::BlitGlyph(const VarWidthGlyph* glyph, short x, short y, unsigned char color, unsigned char font)
{
    if (glyph == NULL)
        return;
    OBJBlitter::BlitRegion region;
    region.offset = 0;
    region.originX = 0;
    region.originY = 0;
    region.width = 0;
    region.height = 0;
    region.width = widthInTiles_ * 8;
    region.height = heightInTiles_ * 8;
    OBJBlitter blitter;
    blitter.Reset();
    blitter.SetDestination(charBuffer_);
    blitter.SetRegions(&region, 1);
    blitter.BlitGlyph(glyph, x, y, color, font);
}
#elif defined(jpn)
void BGTextUIControl::BlitGlyph(const void* glyph, short x, short y, int fontSize,
    unsigned char bitmaskHigh, unsigned char bitmaskLow)
{
    if (glyph == NULL)
        return;
    MonospaceFont* font = GetMonospaceFont(fontSize);
    if (font == NULL)
        return;
    unsigned int halfWidth = font->glyphWidth >> 1;
    BlitBitmap1Bit(glyph, x, y, halfWidth * 2, font->glyphHeight, bitmaskHigh, bitmaskLow);
}
#endif

void BGTextUIControl::BlitBitmap1Bit(const void* src, short left, short top,
    short width, short height, unsigned char bitmaskHigh, unsigned char bitmaskLow)
{
    const unsigned char* srcBits = (const unsigned char*)src;
    if (srcBits == NULL)
        return;

    short tileIndexX, tileIndexY;
    unsigned char bitIndex;
    short numTilesX = widthInTiles_;
    short numTilesY = heightInTiles_;
    bitIndex = 0;
    for (short srcY = 0; srcY < height; srcY++)
    {
        short destY = top + srcY;
        short tileInnerY = (destY & 7) << 2;
        tileIndexY = destY >> 3;
        bool tileVisibleY = tileIndexY >= 0 && tileIndexY < numTilesY;
        tileIndexY *= widthInTiles_;
        for (short srcX = 0; srcX < width; srcX++)
        {
            if (tileVisibleY && (*srcBits & (1 << bitIndex)))
            {
                int destX = (short)(left + srcX);
                int dx = destX & 7;
                tileIndexX = destX >> 3;
                bool tileVisibleX = tileIndexX >= 0 && tileIndexX < numTilesX;
                bool tileVisible = tileVisibleX | tileVisibleY;
                if (tileVisible)
                {
                    short writeOffset = tileInnerY + (tileIndexX + tileIndexY) * 32 + (dx >> 1);
                    unsigned char* writeBuffer = charBuffer_;
                    if (destX & 1)
                    {
                        writeBuffer[writeOffset] &= 0x0f;
                        writeBuffer[writeOffset] |= bitmaskHigh;
                    }
                    else
                    {
                        writeBuffer[writeOffset] &= 0xf0;
                        writeBuffer[writeOffset] |= bitmaskLow;
                    }
                }
            }
            bitIndex++;
            if (bitIndex >= 8)
            {
                bitIndex = 0;
                srcBits++;
            }
        }
    }
}

void BGTextUIControl::BlitBitmap4Bit(const void* argsrc, short left, short top, 
    short width, short height, unsigned char bitmaskHigh, unsigned char bitmaskLow)
{
    const unsigned char* src = (const unsigned char*)argsrc;
    int destXbutInt;
    unsigned char byteValue;
    short destX;
    short tileIndexY;
    if (src == NULL)
        return;
    short numTilesX = widthInTiles_, numTilesY = heightInTiles_;
    short destY = top;
    for (short srcY = 0; srcY < height; destY++, srcY++)
    {
        short tileInnerY = destY & 7;
        short tileInnerYOffset = tileInnerY << 2;
        tileIndexY = destY >> 3;
        bool tileVisibleY = tileIndexY >= 0 && tileIndexY < numTilesY;
        tileIndexY *= widthInTiles_;
        destX = left;
        for (short srcX = 0; srcX < width; destX++, srcX++)
        {
            destXbutInt = destX;
            short tileIndexX = destXbutInt >> 3;
            bool tileVisibleX = tileIndexX >= 0 && tileIndexX < numTilesX;
            short tileIndex = tileIndexY + tileIndexX;
            bool tileVisible = tileVisibleX | tileVisibleY;
            short writeOffset = tileIndex * 32;
            short tileInnerX = destXbutInt & 7;
            writeOffset += tileInnerX >> 1;
            writeOffset += tileInnerYOffset;
            byteValue = charBuffer_[writeOffset];
            if (left & 1)
            {
                if (srcX & 1)
                {
                    if (tileVisible)
                    {
                        unsigned char srcNibble = *src & bitmaskHigh;
                        if (srcNibble != 0)
                        {
                            srcNibble >>= 4;
                            byteValue &= 0xf0;
                            byteValue |= srcNibble;
                        }
                        charBuffer_[writeOffset] = byteValue;
                    }
                    src++;
                }
                else
                {
                    if (tileVisible)
                    {
                        unsigned char srcNibble = *src & bitmaskLow;
                        if (srcNibble != 0)
                        {
                            srcNibble <<= 4;
                            byteValue &= 0x0f;
                            byteValue |= srcNibble;
                        }
                        charBuffer_[writeOffset] = byteValue;
                    }
                }
            } 
            else
            {
                if (srcX & 1)
                {
                    if (tileVisible)
                    {
                        unsigned char srcNibble = *src & bitmaskHigh;
                        if (srcNibble)
                        {
                            byteValue &= 0x0f;
                            byteValue |= srcNibble;
                        }
                        charBuffer_[writeOffset] = byteValue;
                    }
                    src++;
                }
                else
                {
                    if (tileVisible)
                    {
                        unsigned char srcNibble = *src & bitmaskLow;
                        if (srcNibble)
                        {
                            byteValue &= 0xf0;
                            byteValue |= srcNibble;
                        }
                        charBuffer_[writeOffset] = byteValue;
                    }
                }
            }
        }
    }
}

#if defined(usa)
short BGTextUIControl::PrepareText(const char *argtext, int unused, bool vCentered,
    bool expandToFit, unsigned char fontIndex)
#elif defined(jpn)
short BGTextUIControl::PrepareText(const char *argtext, int unused, bool vCentered,
    bool expandToFit)
#endif
{
    int titleY;
    int textX, textY, maxX, maxY;
    const char* text = argtext;
    if (text == NULL)
        return 0;

    // used only in international version, but easier to read if declared everywhere
    unsigned char lastGlyph;
    int nextGlyphU8;

    maxX = textXOffset_;
    maxY = textYOffset_;
    bool hasTitle = false;
    
    titleY = 0;
    short encValue = 0;
    int savedTextX;
    int hSpacing, vSpacing;

#ifdef jpn
    const char* pFuriganaOpen = NULL;
    const char* pFuriganaActivate = NULL;
    const char* pFuriganaClose = NULL;
#endif

    vSpacing = vSpacing_;
    hSpacing = hSpacing_;
    textX = textXOffset_;
    textY = textYOffset_;

    lastGlyph = 0xff;

    while (*text != 0)
    {
        char ch0 = *text;
        char ch1 = text[1];
        if ((ch0 == '\\' && ch1 == 'n') || (ch0 == '\r' && ch1 == '\n'))
        {
            if (maxX < textX)
                maxX = textX;
            
            textX = textXOffset_;
            textY += vSpacing_;
            text += 2;            
            lastGlyph = 0xff;
            continue;
        }

        if (ch0 == '\n')
        {
            if (maxX < textX)
                maxX = textX;
            
            textX = textXOffset_;
            textY += vSpacing_;
            text += 1;
            lastGlyph = 0xff;
            continue;
        }

#if defined(usa)
        int nextGlyph = GetNextFontGlyphIndex(text, fontIndex);
        if (*text == '<' && nextGlyph < 0)
#elif defined(jpn)
        if (*text == '<')
#endif
        {
            const char* localTextPtr = text + 1;
            short tagValues[8];

#ifdef usa
            const char* tagEnd = GetTextTagEnd(const_cast<char*>(text));
#endif
            if (CheckValueTag(&localTextPtr, "SIZE=", tagValues, 1))
            {
            #ifdef jpn
                switch (tagValues[0])
                {
                case 8:
                    hSpacing = 8;
                    break;
                default:
                    hSpacing = hSpacing_;
                    break;
                }
                if (hSpacingOverride_ != 0)
                    hSpacing = hSpacingOverride_;
            #endif
            }
            else if (CheckValueTag(&localTextPtr, "X=", tagValues, 1))
            {
                if (maxX < textX)
                    maxX = textX;
                textX = tagValues[0];
                lastGlyph = 0xff;
            }
            else if (CheckValueTag(&localTextPtr, "Y=", tagValues, 1))
            {
                if (maxY < textY)
                    maxY = textY;
                textY = tagValues[0];
                lastGlyph = 0xff;
            }
            else if (CheckValueTag(&localTextPtr, "XY=", tagValues, 2))
            {
                if (maxX < textX)
                    maxX = textX;
                if (maxY < textY)
                    maxY = textY;
                textX = tagValues[0];
                textY = tagValues[1];
                lastGlyph = 0xff;
            }
            else if (CheckValueTag(&localTextPtr, "W=", tagValues, 1))
            {
                textX += tagValues[0];
                lastGlyph = 0xff;
            }
            else if (CheckValueTag(&localTextPtr, "H=", tagValues, 1))
            {
                textY += tagValues[0];
                lastGlyph = 0xff;
            }
            else if (CheckValueTag(&localTextPtr, "WH=", tagValues, 2))
            {
                textX += tagValues[0];
                textY += tagValues[1];
                lastGlyph = 0xff;
            }
            else if (CheckValueTag(&localTextPtr, "ENC=", tagValues, 1))
            {
                encValue = tagValues[0];
            }
            else if (CheckValueTag(&localTextPtr, "TITLE=", tagValues, 1))
            {
                hasTitle = true;
                titleY = tagValues[0];
            }
            else if (CheckValueTag(&localTextPtr, "/TITLE", tagValues, 0))
            {
                if (hasTitle)
                {
                    if (maxX < textX)
                        maxX = textX;
                    if (maxY < textY)
                        maxY = textY;
                    textX = textXOffset_;
                    textY = titleY + textYOffset_;
                }
            }
        #if defined(usa)
            else if (CheckValueTag(&localTextPtr, "XR=", tagValues, 1))
            {
                if (maxX < textX)
                    maxX = textX;
                textX = tagValues[0];
                lastGlyph = 0xff;
                savedTextX = textX;
                char rightBuffer[256] = {0};
                const char* sourceStart = localTextPtr;
                const char* sourceEnd = strstr(sourceStart, "</XR>");
                if (sourceEnd != NULL)
                {
                    int length = sourceEnd - sourceStart;
                    if (length < 256)
                    {
                        memcpy(rightBuffer, sourceStart, length);
                        textX -= MeasureTextWidth(rightBuffer, fontIndex);
                    }
                }
            }
            else if (CheckValueTag(&localTextPtr, "/XR", tagValues, 0))
            {
                if (maxX < textX)
                    maxX = textX;
            
                textX = savedTextX;
                lastGlyph = 0xff;
            }
        #elif defined(jpn)
            else
            {
                // localTextPtr didn't get shifted, adjust manually
                while (*localTextPtr != '>' && *localTextPtr != 0)
                    localTextPtr++;
                localTextPtr++; // go past the '>'
            }
        #endif

        #if defined(usa)
            text = tagEnd + 1;
        #elif defined(jpn)
            text = localTextPtr;
        #endif
            continue;
        }

    #ifdef jpn
        if (*text == '[')
        {
            pFuriganaOpen = text;
            pFuriganaActivate = NULL;
            pFuriganaClose = NULL;
            const char* furiganaIterator = text + 1;
            while (*furiganaIterator != 0)
            {
                unsigned char testCh = *furiganaIterator;
                if (testCh == ']')
                {
                    pFuriganaClose = furiganaIterator;
                    break; // out of furigana loop
                }
                else if (testCh == '/')
                {
                    pFuriganaActivate = furiganaIterator;
                    furiganaIterator++;
                }
                else
                {
                    if ((testCh >= 0x81 && testCh <= 0x9f) || (testCh >= 0xe0 && testCh <= 0xea))
                        furiganaIterator++;
                    furiganaIterator++;
                }
            }
            if (pFuriganaClose != NULL)
            {
                text++; // text hasn't moved at all, so it's just going past the [
                continue;
            }
            else
                pFuriganaOpen = NULL;
        }

        if (pFuriganaOpen != NULL)
        {
            if (pFuriganaActivate != NULL && pFuriganaClose != NULL)
            {
                if (pFuriganaActivate <= text && text <= pFuriganaClose)
                {
                    text++; // ignore furigana characters here
                    continue;
                }
            }
            if (pFuriganaClose != NULL && text == pFuriganaClose)
            {
                pFuriganaOpen = NULL;
                text++;
                continue;
            }
        }
    #endif

 #if defined(usa)
        unsigned char spacing = data_020e7bd6[fontIndex] + 1;
        if (nextGlyph >= 0)
        {
            nextGlyphU8 = nextGlyph & 0xff;
            VarWidthGlyph* glyph = GetFontGlyphByIndex(nextGlyph, fontIndex);
            int kerning = GetFontGlyphKerning(lastGlyph, nextGlyphU8, fontIndex);
            lastGlyph = nextGlyphU8;
            spacing = glyph->width + 1 + kerning;
            text += glyph->tagLength;
        }
        else
            text += 1;
        textX += spacing;
#elif defined(jpn)
        unsigned char testCh = *(unsigned char*)text;
        if ((testCh >= 0x81 && testCh <= 0x9f) || (testCh >= 0xe0 && testCh <= 0xea))
            text += 2;
        else
            text++;

        textX += hSpacing;
#endif
    }

    if (textX < maxX)
        textX = maxX;
    if (textY < maxY)
        textY = maxY;
    textY = textY + vSpacing - (vSpacing_ - 10);
    if (((textX + 3) & 7) <= 3)
        textX += 4;

    int neededTilesX = ((textX + 7) & ~7) >> 3;
    int neededTilesY = ((textY + 7) & ~7) >> 3;

#ifdef usa
    if (neededTilesX > 32)
        neededTilesX = 32;
    if (neededTilesY > 32)
        neededTilesY = 32;
#endif

    if (expandToFit)
    {
        if (widthInTiles_ < neededTilesX)
            widthInTiles_ = neededTilesX;
        if (heightInTiles_ < neededTilesY)
            heightInTiles_ = neededTilesY;
    }

    if (vCentered)
    {
        textY -= textYOffset_;
        if (heightInTiles_ * 8 - textY < 7)
            heightInTiles_ = heightInTiles_ + 1; // can't replace with ++ :skull:
        textYOffset_ = (heightInTiles_ * 8 - textY) >> 1;
    }

    if (hasTitle)
    {
        textYOffset_ += titleY;
        if (vCentered)
            textYOffset_--;
    }

    charBufferSize_ = widthInTiles_ * heightInTiles_ * 32;
    return encValue;
}

void BGTextUIControl::AssignIndices()
{
    if (!(flags_ & UIControlFlags_Created) || sprite_.indexBuffer == NULL)
        return;

    unsigned short index = charVramOffset_ / 32;
    unsigned short* buffer = sprite_.indexBuffer;
    for (short y = 0; y < heightInTiles_; y++)
    {
        for (short x = 0; x < widthInTiles_; x++)
        {
            buffer[x] = index;
            index++;
        }
        buffer += widthInTiles_;
    }
    status_++;
}

static bool TestPointInBox(short x, short y, short left, short top, short right, short bottom)
{
    bool inside = false;
    if (left <= x && x < right && top <= y && y < bottom)
        inside = true;
    return inside;
}

void BGTextUIControl::RoundBackgroundCorners()
{
    if (flags_ & UIControlFlags_Borderless)
        return;

    if (TestCornerOverlapAlignment(1) == 0)
    {
        FillRectangle2(0, 0, 0, 8, 8);
        const unsigned char* tile = GetWindataTile(WindataTile_WindowBackground_TopLeft);
        if (tile != NULL)
            BlitBitmap4Bit(tile, 0, 0, 8, 8, 0xf0, 0xf);
    }
    if (TestCornerOverlapAlignment(2) == 0)
    {
        FillRectangle2(0, (widthInTiles_ - 1) * 8, 0, widthInTiles_ * 8, 8);
        const unsigned char* tile = GetWindataTile(WindataTile_WindowBackground_TopRight);
        if (tile != NULL)
            BlitBitmap4Bit(tile, (widthInTiles_ - 1) * 8, 0, 8, 8, 0xf0, 0xf);
    }
    if (TestCornerOverlapAlignment(4) == 0)
    {
        FillRectangle2(0, 0, (heightInTiles_ - 1) * 8, 8, heightInTiles_ * 8);
        const unsigned char* tile = GetWindataTile(WindataTile_WindowBackground_BottomRight);
        if (tile != NULL)
            BlitBitmap4Bit(tile, 0, (heightInTiles_ - 1) * 8, 8, 8, 0xf0, 0xf);
    }
    if (TestCornerOverlapAlignment(8) == 0)
    {
        FillRectangle2(0, (widthInTiles_ - 1) * 8, (heightInTiles_ - 1) * 8, widthInTiles_ * 8, heightInTiles_ * 8);
        const unsigned char* tile = GetWindataTile(WindataTile_WindowBackground_BottomLeft);
        if (tile != NULL)
            BlitBitmap4Bit(tile, (widthInTiles_ - 1) * 8, (heightInTiles_ - 1) * 8, 8, 8, 0xf0, 0xf);
    }
}

static inline short TileToPixel(short tile) { return tile * 8; }

void BGTextUIControl::DrawRoundedRectangleBorder(short, short, short w, short h, const char* margins)
{
    if (w < 0 || h < 0)
        return;
    
    short edgeInner;
    int top = 0, bottom = 0, left = 0, right = 0;
    if (margins != NULL)
    {
        top = margins[0];
        bottom = margins[1];
        left = margins[2];
        right = margins[3];
    }

    // top left corner
    int alignmentType = TestCornerOverlapAlignment(1);
    eWindataTile cornerTileIndex = WindataTile_WindowBorder_TopLeft;
    if (alignmentType == 1) // top-left corner aligned to left edge
        cornerTileIndex = WindataTile_WindowBorder_TopLeft_LeftAligned;
    else if (alignmentType == 2) // top-left corner aligned to top edge
        cornerTileIndex = WindataTile_WindowBorder_TopLeft_TopAligned;
    const unsigned char* cornerTile = GetWindataTile(cornerTileIndex);
    if (cornerTile != NULL)
        BlitBitmap4Bit(cornerTile, left, top, 8, 8, 0xf0, 0x0f);
    
    // top edge
    const unsigned char* topEdgeTile = GetWindataTile(WindataTile_WindowBorder_Top);
    if (topEdgeTile != NULL)
    {
        for (short i = 1; i < widthInTiles_ - 1; i++)
            BlitBitmap4Bit(topEdgeTile, TileToPixel(i), top, 8, 8, 0xf0, 0x0f);
    }

    // top right corner
    short numTilesX = widthInTiles_;
    alignmentType = TestCornerOverlapAlignment(2);
    cornerTileIndex = WindataTile_WindowBorder_TopRight;
    if (alignmentType == 3) // top-right corner aligned to right edge
        cornerTileIndex = WindataTile_WindowBorder_TopRight_RightAligned;
    else if (alignmentType == 2) // top-right corner aligned to top edge
        cornerTileIndex = WindataTile_WindowBorder_TopRight_TopAligned;
    cornerTile = GetWindataTile(cornerTileIndex);
    if (cornerTile != NULL)
        BlitBitmap4Bit(cornerTile, TileToPixel(numTilesX - 1) - right, top, 8, 8, 0xf0, 0x0f);
    
    // left edge
    cornerTile = GetWindataTile(WindataTile_WindowBorder_Left);
    if (cornerTile != NULL)
    {
        for (short i = 1; i < heightInTiles_ - 1; i++)
            BlitBitmap4Bit(cornerTile, left, TileToPixel(i), 8, 8, 0xf0, 0x0f);
    }

    // right edge
    cornerTile = GetWindataTile(WindataTile_WindowBorder_Right);
    edgeInner = TileToPixel(widthInTiles_ - 1);
    if (cornerTile != NULL)
    {
        for (short i = 1; i < heightInTiles_ - 1; i++)
            BlitBitmap4Bit(cornerTile, edgeInner - right, TileToPixel(i), 8, 8, 0xf0, 0x0f);
    }

    // bottom left corner
    short numTilesY = heightInTiles_;
    alignmentType = TestCornerOverlapAlignment(4);
    cornerTileIndex = WindataTile_WindowBorder_BottomLeft;
    if (alignmentType == 1) // bottom left corner aligned to left edge
        cornerTileIndex = WindataTile_WindowBorder_BottomLeft_LeftAligned;
    else if (alignmentType == 4) // bottom left corner aligned to bottom edge
        cornerTileIndex = WindataTile_WindowBorder_BottomLeft_BottomAligned;
    cornerTile = GetWindataTile(cornerTileIndex);
    if (cornerTile != NULL)
        BlitBitmap4Bit(cornerTile, left, TileToPixel(numTilesY - 1) - bottom, 8, 8, 0xf0, 0x0f);

    // bottom edge
    const unsigned char* bottomEdgeTile = GetWindataTile(WindataTile_WindowBorder_Bottom);
    edgeInner = TileToPixel(heightInTiles_ - 1);
    if (bottomEdgeTile != NULL)
    {
        for (short i = 1; i < widthInTiles_ - 1; i++)
            BlitBitmap4Bit(bottomEdgeTile, i * 8, edgeInner - bottom, 8, 8, 0xf0, 0x0f);
    }

    // bottom right corner
    numTilesX = widthInTiles_;
    numTilesY = heightInTiles_;
    alignmentType = TestCornerOverlapAlignment(8);
    cornerTileIndex = WindataTile_WindowBorder_BottomRight;
    if (alignmentType == 3) // bottom right corner aligned to right edge
        cornerTileIndex = WindataTile_WindowBorder_BottomRight_RightAligned;
    else if (alignmentType == 4) // bottom right corner aligned to bottom edge
        cornerTileIndex = WindataTile_WindowBorder_BottomRight_BottomAligned;
    cornerTile = GetWindataTile(cornerTileIndex);
    if (cornerTile != NULL)
        BlitBitmap4Bit(cornerTile, TileToPixel(numTilesX - 1) - right, TileToPixel(numTilesY - 1) - bottom, 8, 8, 0xf0, 0x0f);
}

void BGTextUIControl::ClearElementBounds()
{
    memset(elementXValues_, 0, sizeof(elementXValues_));
    memset(elementYValues_, 0, sizeof(elementYValues_));
    memset(elementWidths_, 0, sizeof(elementWidths_));
    memset(elementHeights_, 0, sizeof(elementHeights_));
}

void BGTextUIControl::GetElementBoundArrays(short** outXArray, short** outYArray, short** outWArray, short** outHArray)
{
    *outXArray = elementXValues_;
    *outYArray = elementYValues_;
    *outWArray = elementWidths_;
    *outHArray = elementHeights_;
}

void BGTextUIControl::SetVRAMOffset(int offset, unsigned char argc4)
{
    if (flags_ & UIControlFlags_Created)
        return;
    charVramOffset_ = offset;
    unknown_c4_ = argc4;
}

void BGTextUIControl::CreateBasicRectangle(short x, short y, short w, short h,
    unsigned char borderColor, bool noBackground, bool noBorder, const char *margins)
{
    leftTile_ = x;
    topTile_ = y;
    paletteIndex_ = borderColor;

    if (noBackground)
        flags_ |= UIControlFlags_TransparentBackground;
    else
        flags_ &= ~UIControlFlags_TransparentBackground;

    if (noBorder)
        flags_ |= UIControlFlags_Borderless;
    else
        flags_ &= ~UIControlFlags_Borderless;

    int indexBufferLength = w * h * 2;
    if (flags_ & UIControlFlags_Created)
    {
        if (widthInTiles_ < w)
            w = widthInTiles_;
        if (heightInTiles_ < h)
            h = heightInTiles_;
        sprite_.width = w;
        sprite_.height = h;
        sprite_.bufferSize = indexBufferLength;
        memset(charBuffer_, 0, charBufferSize_);
        if (!noBackground)
        {
            short left = 0;
            short top = 0;
            short right = w * 8;
            short bottom = h * 8;
            if (margins != NULL)
            {
                top += margins[0];
                bottom -= margins[0] + margins[1];
                left += margins[2];
                right -= margins[2] + margins[3];
            }
            FillRectangle2(0x10 | 0x01, left, top, right, bottom);
        }
    }
    else
    {
        flags_ |= UIControlFlags_Created;
        widthInTiles_ = w;
        heightInTiles_ = h;
        charBufferSize_ = w * h * 32;
        memset(charBuffer_, 0, charBufferSize_);
        if (!noBackground)
        {
            short left = 0;
            short top = 0;
            short right = w * 8;
            short bottom = h * 8;
            if (margins != NULL)
            {
                top += margins[0];
                bottom -= margins[0] + margins[1];
                left += margins[2];
                right -= margins[2] + margins[3];
            }
            FillRectangle2(0x10 | 0x01, left, top, right, bottom);
        }
        memset(sprite_.indexBuffer, 0, indexBufferLength);
        short numTilesX = widthInTiles_;
        short numTilesY = heightInTiles_;
        sprite_.width = numTilesX;
        sprite_.height = numTilesY;
        sprite_.bufferSize = indexBufferLength;
        status_ = 1;
    }

    if (!noBorder)
    {
        if (!noBackground)
            RoundBackgroundCorners();
        DrawRoundedRectangleBorder(0, 0, w, h, margins);
    }
    else
        flags_ |= UIControlFlags_Unknown_80;
}

void BGTextUIControl::DrawDividingLine(short y) {
    if (y < 0)
        return;
    short width = widthInTiles_ * 8;
    short height = heightInTiles_ * 8;
    if (y >= height)
        return;
    FillRectangle(15, 1, y, width - 1, y + 1);
}

#ifdef usa
void BGTextUIControl::RenderText(short x, short y, const char *argText, unsigned char size,
    unsigned char initialColor, short *outW, short *outH, unsigned char fontIndex)
{
    if (argText == NULL)
        return;

    const char* text = argText;
    unsigned char colorIndex = initialColor;

    if (size == 12)
        fontIndex = 1;

    *outH = 0;
    *outW = 0;

    int yAdvance = size;

    short initialX = x;
    short initialY = y;

    while (*text != 0)
    {
        char ch0 = *text;
        char ch1 = text[1];
        if ((ch0 == '\\' && ch1 == 'n') || (ch0 == '\r' && ch1 == '\n'))
        {
            y += vSpacing_;
            x = initialX;
            text += 2;
            continue;
        }

        if (ch0 == '\n')
        {
            y += vSpacing_;
            x = initialX;
            text++;
            continue;
        }

        if (ch0 == '<')
        {
            text += 1;
            short tagValues[8];

            if (CheckValueTag(&text, "SIZE=", tagValues, 1))
                continue;
            if (CheckValueTag(&text, "W=", tagValues, 1))
            {
                x += tagValues[0];
                continue;
            }
            if (CheckValueTag(&text, "H=", tagValues, 1))
            {
                y += tagValues[0];
                continue;
            }
            if (CheckValueTag(&text, "WH=", tagValues, 2))
            {
                x += tagValues[0];
                y += tagValues[1];
                continue;
            }
            if (CheckValueTag(&text, "X=", tagValues, 1))
            {
                x = tagValues[0];
                continue;
            }
            if (CheckValueTag(&text, "Y=", tagValues, 1))
            {
                y = tagValues[0];
                continue;
            }
            if (CheckValueTag(&text, "XY=", tagValues, 2))
            {
                x = tagValues[0];
                y = tagValues[1];
                continue;
            }
            if (CheckValueTag(&text, "PLTT=", tagValues, 1))
            {
                tagValues[0] &= 0xf;
                colorIndex = tagValues[0];
                continue;
            }
            // treat the '<' as a literal?
            text--;
        }
        
        unsigned char thisCharWidth = 1 + data_020e7bd8[fontIndex];
        VarWidthGlyph* glyph;
        glyph = GetNextFontGlyph(text, fontIndex);
        
        if (glyph != NULL)
        {
            BlitGlyph(glyph, x, y, colorIndex, fontIndex);
            thisCharWidth = glyph->width + 1;
            short candidateH = y + yAdvance;
            short candidateW = x + thisCharWidth;
            if (*outW < candidateW)
                *outW = candidateW;
            if (*outH < candidateH)
                *outH = candidateH;
            text += glyph->tagLength;
        }
        else
        {
            if (*text != ' ')
            {
                glyph = GetFontGlyphByIndex(0, fontIndex);
                BlitGlyph(glyph, x, y, colorIndex, fontIndex);
            }
            text++;
        }
        x += thisCharWidth;
    }
    
    *outW -= initialX;
    *outH -= initialY;
}
#elif defined(jpn)
void BGTextUIControl::RenderText(short x, short y, const char *argText, unsigned char initialSize,
    unsigned char initialColor, short *outW, short *outH)
{
    unsigned char colorMaskLow, colorMaskHigh;
    unsigned char currentSize;
    short initialX;
    short initialY;
    bool foundFuriganaSlash;
    bool foundFuriganaClose;
    unsigned short furiganaMainCharCount;
    unsigned short furiganaWidth;

    if (argText == NULL)
        return;

    const char* text = argText;
    colorMaskLow = initialColor;
    colorMaskHigh = colorMaskLow << 4;

    *outW = *outH = 0;

    currentSize = initialSize;

    initialX = x;
    initialY = y;

    short furiganaStartX, furiganaStartY;
    unsigned char savedSize;
    short furiganaEndX, furiganaEndY;
    short savedHSpacing, savedVSpacing;

    bool furiganaInitiallyActive = false;
    if (initialSize == 6)
        furiganaInitiallyActive = true;
        
    foundFuriganaClose = false;
    furiganaMainCharCount = 0;
    furiganaWidth = 0;
    furiganaStartX = 0;
    furiganaStartY = 0;
    savedSize = initialSize;
    if (initialSize == 6)
        savedSize = 12;

    while (*text != 0)
    {
        char sjisBuffer[2];
        sjisBuffer[0] = text[0];
        sjisBuffer[1] = text[1];
        if ((sjisBuffer[0] == '\\' && sjisBuffer[1] == 'n') || (sjisBuffer[0] == '\r' && sjisBuffer[1] == '\n'))
        {
            y += vSpacing_;
            x = initialX;
            text += 2;
            continue;
        }

        if (sjisBuffer[0] == '\n')
        {
            y += vSpacing_;
            x = initialX;
            text++;
            continue;
        }

        if (*text == '<')
        {
            text += 1;
            short tagValues[8];

            if (CheckValueTag(&text, "W=", tagValues, 1))
            {
                x += tagValues[0];
                continue;
            }
            if (CheckValueTag(&text, "H=", tagValues, 1))
            {
                y += tagValues[0];
                continue;
            }
            if (CheckValueTag(&text, "WH=", tagValues, 2))
            {
                x += tagValues[0];
                y += tagValues[1];
                continue;
            }
            if (CheckValueTag(&text, "X=", tagValues, 1))
            {
                x = tagValues[0];
                continue;
            }
            if (CheckValueTag(&text, "Y=", tagValues, 1))
            {
                y = tagValues[0];
                continue;
            }
            if (CheckValueTag(&text, "XY=", tagValues, 2))
            {
                x = tagValues[0];
                y = tagValues[1];
                continue;
            }
            if (CheckValueTag(&text, "PLTT=", tagValues, 1))
            {
                tagValues[0] &= 0xf;
                colorMaskHigh = tagValues[0] << 4;
                colorMaskLow = tagValues[0];
                continue;
            }
            if (CheckValueTag(&text, "SIZE=", tagValues, 1))
            {
                currentSize = (unsigned char)tagValues[0];
                if (currentSize != 8 && currentSize != 10 && currentSize != 12)
                    currentSize = initialSize;
                continue;
            }
            // treat the '<' as a literal?
            text--;
        }

        if (sjisBuffer[0] == '[')
        {
            foundFuriganaSlash = false;
            foundFuriganaClose = false;
            furiganaMainCharCount = 0;
            furiganaWidth = 0;
            const char* furiganaIterator = text + 1;
            while (*furiganaIterator != 0)
            {
                if (*furiganaIterator == ']')
                {
                    foundFuriganaClose = true;
                    break;
                }
                else if (*furiganaIterator == '/')
                {
                    foundFuriganaSlash = true;
                    furiganaIterator++;
                }
                else
                {
                    if (foundFuriganaSlash)
                        furiganaWidth += GetFuriganaSpacing(furiganaIterator);
                    unsigned char testCh = *furiganaIterator;
                    if ((testCh >= 0x81 && testCh <= 0x9f) || (testCh >= 0xe0 && testCh <= 0xea))
                        furiganaIterator += 2;
                    else
                        furiganaIterator++;
                    if (!foundFuriganaSlash)
                        furiganaMainCharCount++;
                }
            }
        }

        if (foundFuriganaClose)
        {
            bool atFuriganaControl = true;
            switch (sjisBuffer[0])
            {
            case '[':
                furiganaStartX = x;
                furiganaStartY = y;
                break;
            case '/':
            {
                furiganaEndX = x;
                furiganaEndY = y;
                savedHSpacing = hSpacing_;
                savedVSpacing = vSpacing_;
                savedSize = currentSize;
                currentSize = 6;
                
                short furiganaMainWidth = (furiganaMainCharCount - 1) * savedHSpacing + savedSize;
                short xAdjust = (furiganaMainWidth - (short)furiganaWidth) >> 1;
                x = furiganaStartX + xAdjust;
                y = furiganaStartY - 7;

                hSpacing_ = 7;
                break;
            }
            case ']':
                hSpacing_ = savedHSpacing;
                vSpacing_ = savedVSpacing;
                x = furiganaEndX;
                y = furiganaEndY;
                currentSize = savedSize;
                foundFuriganaClose = false;
                break;
            default:
                atFuriganaControl = false;
                break;
            }

            if (atFuriganaControl)
            {
                text++;
                continue;
            }
        }
        
        if (currentSize != 6 || savedSize == 12)
        {
            const void* bitmap = GetMonospaceGlyphBitmap(currentSize, sjisBuffer);
            if (bitmap != NULL)
            {
                if (currentSize == 6)
                {
                    unsigned char furiganaColorHigh = 0x60;
                    unsigned char furiganaColorLow = 0x6;
                    if (furiganaInitiallyActive)
                    {
                        furiganaColorHigh = colorMaskHigh;
                        furiganaColorLow = colorMaskLow;
                    }
                    BlitGlyph(bitmap, x, y, currentSize, furiganaColorHigh, furiganaColorLow);
                }
                else
                    BlitGlyph(bitmap, x, y, currentSize, colorMaskHigh, colorMaskLow);

                short candidateW = x + currentSize;
                short candidateH = y + currentSize;
                if (*outW < candidateW)
                    *outW = candidateW;
                if (*outH < candidateH)
                    *outH = candidateH;
            }
        }
        if (currentSize == 6)
            hSpacing_ = GetFuriganaSpacing(sjisBuffer);
        
        unsigned char testCh = *text;
        if ((testCh >= 0x81 && testCh <= 0x9f) || (testCh >= 0xe0 && testCh <= 0xea))
            text++;
        
        text++;
        x += hSpacing_;
    }
    
    *outW -= initialX;
    *outH -= initialY;
}
#endif

void BGTextUIControl::RenderNumber(short x, short y, int number, unsigned char size,
    unsigned char colorIndex, short *outW, short *outH, bool rightAlign,
    unsigned char numDigits, bool alwaysShowSign, bool fixedNumDigits)
{
    unsigned char neededNumDigits = 0;
    int topDigit = number;
    do
    {
        neededNumDigits++;
        topDigit /= 10;
    } while (topDigit != 0);

#ifdef jpn
    int rightAlignAdjustment = 0;
    if (rightAlign)
    {
        if (neededNumDigits <= numDigits)
            rightAlignAdjustment = size * (numDigits - neededNumDigits);
        else
            rightAlignAdjustment = -(size * (neededNumDigits - numDigits));
    }
#endif

    char textBuffer[64] = {0};
    if (fixedNumDigits)
    {
        char formatBuffer[8] = {0};
        sprintf(formatBuffer, "%%0%dd", numDigits);
        sprintf(textBuffer, formatBuffer, number);
    }
    else if (alwaysShowSign && number > 0)
    {
#if defined(usa)
        sprintf(textBuffer, "+%d", number);
#elif defined(jpn)
        sprintf(textBuffer, "Å{<W=%d>%d", rightAlignAdjustment, number);
#endif
    }
    else
    {
#if defined(usa)
        sprintf(textBuffer, "%d", number);
#elif defined(jpn)
        sprintf(textBuffer, "<W=%d>%d", rightAlignAdjustment, number);
#endif
    }

#if defined(usa)
    unsigned char fontIndex = GetFontIDBySize(size);
    if (rightAlign)
        x -= MeasureTextWidth(textBuffer, fontIndex);
    RenderText(x, y, textBuffer, size, colorIndex, outW, outH, fontIndex);
#elif defined(jpn)
    RenderText(x, y, textBuffer, size, colorIndex, outW, outH);
#endif
}

void BGTextUIControl::FillRectangle2(int colorIndex, short left, short top, short right, short bottom)
{
    if (right < 0 || bottom < 0)
        return;

    short pixelHeight = GetHeight();
    short pixelWidth = GetWidth();
    
    if (pixelWidth < right)
        return;
    if (pixelHeight < bottom)
        return;

    if (left == right || top == bottom)
        return;

    unsigned char highMask, lowMask;
    lowMask = colorIndex & 0xf;
    highMask = lowMask << 4;

    for (short y = top; y < bottom; y++)
    {
        short tileY = y >> 3;
        short rowInTile = y & 7;
        short rowInTileOffset = rowInTile << 2;
        
        int tileYBase = tileY * widthInTiles_;
        for (short x = left; x < right; x++)
        {
            short colInTile = x & 7;
            short colInTileOffset = colInTile >> 1;
            short tileX = x >> 3;
            short tileIndex = tileYBase + tileX;
            short byteIndex;
            byteIndex = tileIndex << 5;
            byteIndex += colInTileOffset;
            byteIndex += rowInTileOffset;
            
            unsigned char* pByte = &charBuffer_[byteIndex];
            if (x & 1)
            {
                *pByte &= 0xf;
                *pByte |= highMask;
            }
            else
            {
                *pByte &= 0xf0;
                *pByte |= lowMask;
            }
        }
    }
}

void BGTextUIControl::BlitGrayCursor(short x, short y)
{
    if (!(flags_ & UIControlFlags_GrayCursorVisible))
        return;
    
    short left = x - 6;
    short top = y - 2;

    short xcoords[4] = { left, left + 8, left, left + 8 };
    short ycoords[4] = { top, top, top + 8, top + 8 };

    unsigned char tileIndex = WindataTile_GrayCursor_TopLeft;
    for (unsigned char i = 0; i < 4; i++)
    {
        const unsigned char* tile = GetWindataTile(tileIndex);
        if (tile != NULL)
            BlitBitmap4Bit(tile, xcoords[i], ycoords[i], 8, 8, 0xf0, 0x0f);
        tileIndex++;
    }
}

void BGTextUIControl::DrawPageArrows()
{
    short x = 0;
    short height = heightInTiles_ * 8;
    short y = height - 11;
    short offset = 0;
    if (flags_ & UIControlFlags_Borderless)
    {
        offset = 3;
        y += offset;
    }
    x += 4;
    x -= offset;
    const void* graphic = GetMonospaceGlyphBitmap(8, "Å©");
    if (graphic != NULL)
        BlitBitmap1Bit(graphic, x, y, 8, 8, 0xf0, 0xf);
    short width = widthInTiles_ * 8;
    x = width - 10;
    x += offset;
    graphic = GetMonospaceGlyphBitmap(8, "Å®");
    if (graphic != NULL)
        BlitBitmap1Bit(graphic, (short)(x - 1), y, 8, 8, 0xf0, 0xf);
}

void BGTextUIControl::UploadCharData()
{
    BGLayer* data = layer_;
    int bgIndex = data->GetBGIndex();
    int screen =  data->GetEngine();
    VRAMLoadProc loadProc = GetCharVRAMLoadProc(screen, bgIndex);
    CleanInvalidateCacheRange(charBuffer_, charBufferSize_);
    loadProc(charBuffer_, charVramOffset_, charBufferSize_);
}

bool BGTextUIControl::CheckValueTag(const char **ppText, const char *candidate, short *outValues, int numValues)
{
    int candidateLength = func_020d2ff0(candidate);
    const char* searchPtr = *ppText;
    if (memcmp(searchPtr, candidate, candidateLength) == 0)
    {
        searchPtr += candidateLength;
        for (short i = 0; i < numValues; i++)
        {
            outValues[i] = func_02005a94(searchPtr);
            if (i == numValues - 1)
                break;
            while (*searchPtr != ',')
                searchPtr++;
            searchPtr++; // skip over the comma too
        }

        while (*searchPtr != '>' && *searchPtr != 0)
            searchPtr++;
        searchPtr++; // skip over the >
        *ppText = searchPtr;
        return true;
    }
    return false;
}

int BGTextUIControl::TestCornerOverlapAlignment(unsigned int mask)
{
    int result;
    short top, left, right, bottom;
    short otherLeft, otherTop, otherRight, otherBottom;

    BGTextUIControl* loopControl = next_;
    if (loopControl == NULL)
        return 0;
    
    left = leftTile_;
    top = topTile_;
    right = left + widthInTiles_;
    bottom = top + heightInTiles_;
    
    unsigned char screen = 0;
    result = 0;
    if (layer_ != NULL)
        screen = layer_->engine_;
    
    while (loopControl != NULL)
    {
        if (loopControl->layer_ != NULL && layer_ != NULL &&
            screen != loopControl->layer_->engine_)
        {
            loopControl = loopControl->next_;
            continue;
        }
        if (loopControl->flags_ & UIControlFlags_MaybeHidden)
        {
            loopControl = loopControl->next_;
            continue;
        }
        if ((loopControl->flags_ & UIControlFlags_TransparentBackground) && (loopControl->flags_ & UIControlFlags_Borderless))
        {
            loopControl = loopControl->next_;
            continue;
        }
        otherLeft = loopControl->leftTile_;
        otherTop = loopControl->topTile_;
        otherRight = otherLeft + loopControl->widthInTiles_;
        otherBottom = otherTop + loopControl->heightInTiles_;
        if ((mask & 1) && TestPointInBox(left, top, otherLeft, otherTop, otherRight, otherBottom)
            && (left != otherLeft || top != otherTop))
        {
            result = 5;
            if (left == otherLeft)
                result = 1;
            else if (top == otherTop)
                result = 2;
            break;
        }
        if ((mask & 2) && TestPointInBox(right - 1, top, otherLeft, otherTop, otherRight, otherBottom)
            && (right != otherRight || top != otherTop))
        {
            result = 5;
            if (right == otherRight)
                result = 3;
            else if (top == otherTop)
                result = 2;
            break;
        }
        if ((mask & 4) && TestPointInBox(left, bottom - 1, otherLeft, otherTop, otherRight, otherBottom)
            && (left != otherLeft || bottom != otherBottom))
        {
            result = 5;
            if (left == otherLeft)
                result = 1;
            else if (bottom == otherBottom)
                result = 4;
            break;
        }
        if ((mask & 8) && TestPointInBox(right - 1, bottom - 1, otherLeft, otherTop, otherRight, otherBottom)
            && (right != otherRight || bottom != otherBottom))
        {
            result = 5;
            if (right == otherRight)
                result = 3;
            else if (bottom == otherBottom)
                result = 4;
            break;
        }
        loopControl = loopControl->next_;
    }
    return result;
}

void BGTextUIControl::DrawGrayCursor()
{
    if (layer_ == NULL || charBuffer_ == NULL)
        return;
    
    int screen = layer_->GetEngine();
    int bg = layer_->GetBGIndex();

    unsigned char* charBase = GetCharacterBase();
    if (charBase == NULL)
        return;
    if (charBase != NULL)
        memcpy(charBuffer_, charBase + charVramOffset_, charBufferSize_);

    flags_ |= UIControlFlags_GrayCursorVisible;
    BlitGrayCursor(cursorX_, cursorY_);

    VRAMLoadProc loadProc = GetCharVRAMLoadProc(screen, bg);
    CleanInvalidateCacheRange(charBuffer_, charBufferSize_);
    loadProc(charBuffer_, charVramOffset_, charBufferSize_);
}

unsigned char* BGTextUIControl::GetCharacterBase() const
{
    int screen = layer_->GetEngine();
    int bgIndex = layer_->GetBGIndex();
    unsigned char* result = NULL;
    if (screen == 0)
    {
        switch (bgIndex)
        {
        case 0: result = (unsigned char*)GetMainBG0CharacterBase(); break;
        case 1: result = (unsigned char*)GetMainBG1CharacterBase(); break;
        case 2: result = (unsigned char*)GetMainBG2CharacterBase(); break;
        case 3: result = (unsigned char*)GetMainBG3CharacterBase(); break;
        }
    }
    else
    {
        switch (bgIndex)
        {
        case 0: result = (unsigned char*)GetSubBG0CharacterBase(); break;
        case 1: result = (unsigned char*)GetSubBG1CharacterBase(); break;
        case 2: result = (unsigned char*)GetSubBG2CharacterBase(); break;
        case 3: result = (unsigned char*)GetSubBG3CharacterBase(); break;
        }
    }
    return result;
}

void BGTextUIControl::RefreshPageNumberGraphics(bool stage)
{
    if (!pageNumbersEnabled_ || (!pageNumberDirty_ && stage))
        return;

    if (layer_ == NULL || charBuffer_ == NULL)
        return;

    int screen =  layer_->GetEngine();
    int bgIndex = layer_->GetBGIndex();

    if (stage)
    {
        unsigned char* characterData = GetCharacterBase();
        if (characterData == NULL)
            return;
        if (characterData != NULL)
            memcpy(charBuffer_, characterData + charVramOffset_, charBufferSize_);
    }

#ifdef usa
    short firstNumberRight;
#endif
    short boxHeight = heightInTiles_ * 8;
    short renderY = boxHeight;
#if defined(usa)
    renderY -= 13;
#elif defined(jpn)
    renderY -= 12;
#endif

    short boxWidth = widthInTiles_ * 8;
    short centerX = boxWidth / 2;
    
    if (flags_ & UIControlFlags_Borderless)
        renderY -= 3;

    short tempOutWidth = 0;
    short tempOutHeight = 0;
#ifdef jpn
    short renderX;
#endif

    int numChars = 2;
    // This was probably supposed to count the number of characters but assign at least
    // 2, but it doesnt (in the end, useless == 0 always)
    char useless = pageCount_;
    while (useless != 0)
    {
        useless++;
        useless /= 10;
    }
    if (useless > 2)
        numChars = useless;

    unsigned char backgroundColorIndex = 1;
    if (flags_ & UIControlFlags_TransparentBackground)
        backgroundColorIndex = 0;

#if defined(usa)
    int slashWidth = 0;
    VarWidthGlyph* slashGlyph = GetNextFontGlyph(data_020e7bda, 0);
    if (slashGlyph != NULL)
        slashWidth = slashGlyph->width;    
    
    RenderText(centerX - (slashWidth >> 1), renderY, data_020e7bda, 8, 15, &tempOutWidth, &tempOutHeight, 0);
    firstNumberRight = centerX - slashWidth; 
    FillRectangle2(backgroundColorIndex, firstNumberRight - 14, renderY, firstNumberRight, renderY + 9);
    unsigned char actualNumChars = numChars;
    RenderNumber(firstNumberRight, renderY, currentPageNumber_ + 1, 8, 15, &tempOutWidth, &tempOutHeight, 
        true, actualNumChars, false, false);
    
    short secondNumberLeft = centerX + slashWidth;
    FillRectangle2(backgroundColorIndex, secondNumberLeft, renderY, secondNumberLeft + 14, renderY + 9);
    RenderNumber(secondNumberLeft + 1, renderY, pageCount_, 8, 15, &tempOutWidth, &tempOutHeight,
        false, actualNumChars, false, false);
#elif defined(jpn)
    renderX = centerX - 8 - numChars * 8;
    int rectBottom = renderY + 8;

    FillRectangle2(backgroundColorIndex, renderX, renderY, renderX + numChars * 8 + 1, rectBottom);
    unsigned char copyOfNumChars = numChars;
    RenderNumber(renderX, renderY, currentPageNumber_ + 1, 8, 15, &tempOutWidth, &tempOutHeight,
            true, copyOfNumChars, false, false);
    renderX = centerX + 8;
    FillRectangle2(backgroundColorIndex, renderX, renderY, renderX + numChars * 8 + 1, rectBottom);
    RenderNumber(renderX, renderY, pageCount_, 8, 15, &tempOutWidth, &tempOutHeight,
        false, copyOfNumChars, false, false);
    RenderText(centerX - 4, renderY, "Å^", 8, 15, &tempOutWidth, &tempOutHeight);
#endif

    if (stage)
    {
        VRAMLoadProc proc = GetCharVRAMLoadProc(screen, bgIndex);
        CleanInvalidateCacheRange(charBuffer_, charBufferSize_);
        proc(charBuffer_, charVramOffset_, charBufferSize_);
    }

    pageNumberDirty_ = false;
}

void BGTextUIControl::ResetPageNumbers(bool enabled)
{
    pageNumbersEnabled_ = enabled;
    pageNumberDirty_ = true;
    currentPageNumber_ = 0;
    pageCount_ = 0;
}

void BGTextUIControl::SetPageNumber(unsigned char to)
{
    currentPageNumber_ = to;
    pageNumberDirty_ = true;
}

void BGTextUIControl::SetPageCount(unsigned char to)
{
    pageCount_ = to;
    pageNumberDirty_ = true;
}