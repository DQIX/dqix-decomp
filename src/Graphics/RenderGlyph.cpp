#include "Graphics/Font.h"
#include "NitroSDK/Graphics.h"
#include "Graphics/VRAMStaging.h"
#include <globaldefs.h>

unsigned int RenderGlyph::s_paletteBase;

void RenderGlyph::Reset()
{
    textureData = NULL;
    textureVRAMOffset = 0;
    bitAllocationIndex = -1;
    drawX = 0;
    drawY = 0;
    drawZ = 0;
#if defined(usa)
    baseGlyph = NULL;
#elif defined(jpn)
    characterBytes[0] = characterBytes[1] = 0;
    fontSize = 12;
#endif
    vramUploadPending = false;
    hasShadow = false;
    hasOutline = false;
#ifdef usa
    fontIndex = 0;
    indexInFontFile = 0;
#endif
}

void RenderGlyph::Destroy()
{
#if defined(usa)
    Reset();
#elif defined(jpn)
    textureData = NULL;
    textureVRAMOffset = 0;
    bitAllocationIndex = -1;
    drawX = 0;
    drawY = 0;
    drawZ = 0;
    characterBytes[0] = characterBytes[1] = 0;
    fontSize = 12;
    vramUploadPending = false;
    hasShadow = false;
    hasOutline = false;
#endif
}

#ifdef usa
const char* RenderGlyph::GetGlyphTag() const
{
    if (baseGlyph != NULL)
        return baseGlyph->tag;
    return NULL;
}
#endif

#if defined(usa)
void RenderGlyph::Populate(unsigned char fontFileIndex, const VarWidthGlyph *glyph,
    const void *pixels, int bitAllocIndex, int textureVRAMOff, unsigned char fontIdx)
{
    if (pixels == NULL)
        return;
    Reset();
    indexInFontFile = fontFileIndex;
    baseGlyph = glyph;
    bitAllocationIndex = bitAllocIndex;
    textureData = pixels;
    textureVRAMOffset = textureVRAMOff;
    vramUploadPending = true;
    hasShadow = false;
    hasOutline = false;
    fontIndex = fontIdx;
}
#elif defined(jpn)
void RenderGlyph::Populate(const char* text, const void *pixels,
    int bitAllocIndex, int textureVRAMOff, unsigned char argFontSize)
{
    if (pixels == NULL)
        return;
    Reset();
    characterBytes[0] = text[0];
    characterBytes[1] = text[1];
    bitAllocationIndex = bitAllocIndex;
    textureData = pixels;
    textureVRAMOffset = textureVRAMOff;
    fontSize = argFontSize;
    vramUploadPending = true;
    hasShadow = false;
    hasOutline = false;
}
#endif

void RenderGlyph::UploadToVRAM()
{
    if (bitAllocationIndex < 0)
        return;
    if (vramUploadPending && textureData != NULL)
    {
        StageMemoryToVRAM(VRAMSubregion_TextureImage, textureData, textureVRAMOffset, 0x80, true, true);
        vramUploadPending = false;
    }
}

static inline void WriteTexCoords(fix32_t x, fix32_t y)
{
    // TEXCOORD expects x and y as fixed points with 4 places after the point instead of 12
    short xFixed4 = x >> 8;
    short yFixed4 = y >> 8;

    GXFIFO_VERTEX_TEXCOORD = (unsigned short)xFixed4 | ((unsigned short)yFixed4 << 16);
}

void RenderGlyph::Draw3D(int color, const Viewport* vp, int alpha)
{
    if (bitAllocationIndex < 0 || vramUploadPending || alpha == 0)
        return;

    GXFIFO_MATRIX_PUSH = 0;

    fix32_t fixPointZ = (drawZ + 1024) << 12;
    fix32_t fixPointX = drawX << 12;
    fix32_t fixPointY = drawY << 12;
    float zero = 0.0f;
    
    GXFifoWriteTranslate(fixPointX, fixPointY, fixPointZ);
    GXFifoWriteScale(MAKEFIX32(1), MAKEFIX32(1), MAKEFIX32(1));

    GXFIFO_MATRIX_PUSH = 0;
    GXFifoWriteTranslate(MAKEFIX32(0), MAKEFIX32(16), MAKEFIX32(0));
    GXFifoWriteScale(MAKEFIX32(1), MAKEFIX32(-1), MAKEFIX32(1));

    GXFIFO_MATRIX_PUSH = 0;

    GXFIFO_DIFFUSE_AMBIENT = 0x7fffffff;
    GXFIFO_SPECULAR_EMISSION = 0x4210;
    GXFIFO_TEXIMAGE_PARAMS = (textureVRAMOffset >> 3) | 0x6c900000;
    GXFIFO_PALETTE_BASE = s_paletteBase >> 4;
    GXFIFO_POLYGON_ATTRIBUTES = (alpha << 16) | 0x3e0000c0;

    GXFifoWriteScaleFloat(16.0f, 16.0f, 1.0f);

    GXFIFO_POLYGON_BEGIN = 1;
    GXFIFO_VERTEX_COLOR = color;
    
    int topYTexcoord = 16;
    topYTexcoord *= zero;
    float topYVertexCoord = 1.0f - zero;

    if (vp != NULL)
    {
        int yAdjust = vp->top;
        if (drawY < yAdjust)
            topYTexcoord += yAdjust - drawY;
        if (topYTexcoord > 16)
            topYTexcoord = 16;
        topYVertexCoord = (16.0f - (float)topYTexcoord) / 16.0f;
    }
    // top left
    WriteTexCoords(0, topYTexcoord << 12);
    GXFifoWriteVertex16Float(0, topYVertexCoord, 0);

    // top right
    WriteTexCoords(16 << 12, topYTexcoord << 12);
    GXFifoWriteVertex16(MAKEFIX32(1), topYVertexCoord * 4096.0f, MAKEFIX32(0));

    // bottom right
    WriteTexCoords(16 << 12, 16 << 12);
    GXFifoWriteVertex16(MAKEFIX32(1), MAKEFIX32(0), MAKEFIX32(0));

    // bottom left
    WriteTexCoords(0, 16 << 12);
    GXFifoWriteVertex16Float(0, 0, 0);

    GXFIFO_POLYGON_END = 0;
    GXFIFO_MATRIX_POP = 1;
    GXFIFO_MATRIX_POP = 1;
    GXFIFO_MATRIX_POP = 1;
}