#pragma once

#include "../Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "../Graphics/Vector.h"
#include "../Graphics/ClipWindow.h"
#include "DialogueOptions.h"
#include "../Util/Grammar.h"
#include "UIElement.h"
#include "../Graphics/Font.h"
#include "../Graphics/TextureArena.h"
#include "../Graphics/TextBoxGraphics.h"
#include "../Graphics/OBJSpriteSet.h"
#include "OBJTextUI.h"
#include <asmhacks.h>

// sizeof == 0x1c.
struct RenderGlyph
{
    const void* textureData;
    unsigned int textureVRAMOffset;
    int bitAllocationIndex;
    int drawX;
    int drawY;
#if defined(usa)
    short drawZ;
#elif defined(jpn)
    int drawZ;
#endif

#ifdef jpn
    union {
        char characterBytes[2];
        unsigned short characterWord;
    };
    unsigned char fontSize;
#endif

    unsigned char vramUploadPending : 1;
    unsigned char hasShadow : 1;
    unsigned char hasOutline : 1;

#if defined(usa)
    unsigned char fontIndex : 1;
    unsigned char indexInFontFile;
    const FontIndexFile::Glyph* indexGlyph;
#endif

    void Reset();
    void Reset2();

    const char* GetGlyphTag() const;

#if defined(usa)
    void Populate(unsigned char glyphIndexInFile, const FontIndexFile::Glyph* glyph, 
        const void* pixels, int bitAllocIndex, int textureVRAMOff, unsigned char fontIndex);
#elif defined(jpn)
    void Populate(const char* text, const void* pixels, int bitAllocIndex,
        int textureVRAMOff, unsigned char fontSize);
#endif

    void UploadToVRAM();

    // uses 3D system
    void Draw(int color, void* unknown, int alpha);

    inline void SetPosition(int x, int y, short z)
    {
        if (ALWAYS_FALSE()) return; // forces emission
        drawX = x;
        drawY = y;
        drawZ = z;
    }
    
};

// 16-bit value to put in a string representing a special functionality
enum ControlWord
{
    ControlWord_End = 0xff01,
    ControlWord_EndRTurn = 0xff02,
    ControlWord_Close = 0xff03, // closes quest? used alongside </QUEST>
    ControlWord_YesNo = 0xff04,
    ControlWord_NoYes = 0xff05,
    ControlWord_YesNo_NotSe = 0xff06, // yes/no but doesn't play a sound effect when you press A
    ControlWord_YesNo_NotSe_IIE = 0xff07, // yes/no but doesn't play a sound effect when you press A on 'No'
    ControlWord_UkeYame = 0xff08,

    ControlWord_Add = 0xff0a,
    ControlWord_Auto = 0xff0b,
    ControlWord_PageT = 0xff0c,
    ControlWord_Page = 0xff0d,

    ControlWord_Shake = 0xff0e,
    ControlWord_QuestSE = 0xff0f, 
    ControlWord_Quest = 0xff10,
    ControlWord_QuestHan = 0xff11,
    ControlWord_SlashQuest = 0xff12, // "/QUEST" tag
    ControlWord_QuestFailed = 0xff13,
    ControlWord_Yes = 0xff14,
    ControlWord_No = 0xff15,
    ControlWord_Uke = 0xff16,
    ControlWord_Yame = 0xff17,
    ControlWord_LineBreak = 0xff18,
#if defined(usa)
    ControlWord_Unknown_ff19 = 0xff19,
    ControlWord_Time = 0xff1a,
    ControlWord_AllRecover = 0xff1b,
    ControlWord_ST = 0xff1c,
    ControlWord_PadWait = 0xff1d,
    ControlWord_PadT = 0xff1e,
    ControlWord_PadWaitNoCursor = 0xff1f,
    ControlWord_Unknown_ff20 = 0xff20,
    ControlWord_Unknown_ff21 = 0xff21,
    ControlWord_Unknown_ff22 = 0xff22,
    ControlWord_Unknown_ff23 = 0xff23,
    ControlWord_Unknown_ff24 = 0xff24,
    ControlWord_Unknown_ff25 = 0xff25,
    ControlWord_WinOn = 0xff26,
    ControlWord_WinOff = 0xff27,
    ControlWord_CenOn = 0xff28,
    ControlWord_CenOff = 0xff29,
    ControlWord_Turn = 0xff2a,
    ControlWord_NTurn = 0xff2b,
    ControlWord_RTurn = 0xff2c,
    ControlWord_TurnP = 0xff2d,
    ControlWord_Exclamation = 0xff2e,
    ControlWord_Question = 0xff2f,

    ControlWord_MEBase = 0xff34,

    ControlWord_SEBase = 0xff4b,

    ControlWord_VoiceVolumeBase = 0xff4d, 
#elif defined(jpn)
    ControlWord_Unknown_ff19 = 0xff19,
    ControlWord_FullSpace = 0xff1a,
    ControlWord_HalfSpace = 0xff1b,
    ControlWord_Time = 0xff1c,
    ControlWord_AllRecover = 0xff1d,
    ControlWord_ST = 0xff1e,
    ControlWord_PadWait = 0xff1f,
    ControlWord_PadT = 0xff20,
    ControlWord_PadWaitNoCursor = 0xff21,
    ControlWord_X = 0xff22,
    ControlWord_Y = 0xff23,
    ControlWord_XY = 0xff24,
    ControlWord_W = 0xff25,
    ControlWord_H = 0xff26,
    ControlWord_WH = 0xff27,
    ControlWord_WinOn = 0xff28,
    ControlWord_WinOff = 0xff29,
    ControlWord_CenOn = 0xff2a,
    ControlWord_CenOff = 0xff2b,
    ControlWord_Turn = 0xff2c,
    ControlWord_NTurn = 0xff2d,
    ControlWord_RTurn = 0xff2e,
    ControlWord_TurnP = 0xff2f,
    ControlWord_Exclamation = 0xff30,
    ControlWord_Question = 0xff31,
    
    ControlWord_OpenFurigana = 0xff36,
    ControlWord_ActivateFurigana = 0xff37,
    ControlWord_CloseFurigana = 0xff38,
    ControlWord_MEBase = 0xff39,

    ControlWord_SEBase = 0xff50,

    ControlWord_VoiceVolumeBase = 0xff52, 

    ControlWord_SelBase = 0xff56,

    // not mapped yet (changed ffxx to fxx to allow new ones)
    ControlWord_Unknown_ff20 = 0xf20,
    ControlWord_Unknown_ff21 = 0xf21,
    ControlWord_Unknown_ff22 = 0xf22,
    ControlWord_Unknown_ff23 = 0xf23,
    ControlWord_Unknown_ff24 = 0xf24,
    ControlWord_Unknown_ff25 = 0xf25,
#endif

    // These are used for control flow: write e.g. <LB_A> to create a label,
    // and use <JP_A> to jump to that label. It appears that A to O are supported.
    // Indeed <JP_[char]> has code JPBase + ([char] - 0x40). I guess technically
    // JP_@ and LB_@ could be used too
    ControlWord_LBBase = 0xffd0,
    ControlWord_JPBase = 0xffe0,
};

// Used in font_lv5.gp2, in international version only contains f8.mes and
// this is the format of that file
struct JPNFont
{
    uint16_t stride;
    unsigned char glyphWidth;
    unsigned char glyphHeight;
    char unk_4[2];
    int16_t numEntries;
    unsigned char* sjisKeys;
    unsigned char* pixelData;
};

namespace StringBuilders
{
    int AddXTag(char* buffer, int x);
    int AddYTag(char* buffer, int y);
    int AddXYTag(char* buffer, int x, int y);
    int AddWidthTag(char* buffer, int w);
    int AddHeightTag(char* buffer, int h);
    int AddWidthHeightTag(char* buffer, int w, int h);
    // missing function? that uses <ENC=%d>
    int AddIndexedTag(char* buffer, int index, const char* value);
    int AddSolidRectTag(char* buffer, int col, int x, int y, int width, int height);
    // missing function? using <SOLID=%d,%d>
    int AddFrameTag(char* buffer, int col, int x, int y, int width, int height);
    int AddWireTag(char* buffer, int col, int x, int y, int width, int height);
    int AddLineTag(char* buffer, int y);
    int AddLineXTag(char* buffer, int col, int left, int right, int y);
    int AddLineYTag(char* buffer, int col, int x, int top, int bottom);
    int AddSizeTag(char* buffer, int size);
    int AddReducedPaletteTag(char* buffer, int reducedEnum);
    int AddPaletteTag(char* buffer, int palette);
    int AddCursorTag(char* buffer, int cursorPos);
    int AddUATag(char* buffer, int arg1, int arg2, int arg3);
    // missing AddUBTag, AddDATag?
    int AddDBTag(char* buffer, int arg1, int arg2, int arg3);
    int AddTenTag(char* buffer, int x, int y);
    int AddTitleTag(char* buffer, const char* text, int index);
    int AddTalkTag(char* buffer, const char* text);
    int AddXRightTag(char* buffer, const char* text, int xright);
    int AddText(char* buffer, const char* text);
    int AddCenteredText(char* buffer, const char* text, int containerWidth, int fontIndex);
}

enum eWindataTile
{
    /* usa: 0x00, jpn: 0x00 */ WindataTile_WindowBorder_TopLeft = 0,
    /* usa: 0x01, jpn: 0x01 */ WindataTile_WindowBorder_Top,
    /* usa: 0x02, jpn: 0x02 */ WindataTile_WindowBorder_TopRight,
    /* usa: 0x03, jpn: 0x03 */ WindataTile_WindowBorder_Left,
    /* usa: 0x04, jpn: 0x04 */ WindataTile_WindowBorder_Right,
    /* usa: 0x05, jpn: 0x05 */ WindataTile_WindowBorder_BottomLeft,
    /* usa: 0x06, jpn: 0x06 */ WindataTile_WindowBorder_Bottom,
    /* usa: 0x07, jpn: 0x07 */ WindataTile_WindowBorder_BottomRight,
    /* usa: 0x08, jpn: 0x08 */ WindataTile_WindowBorder_TopLeft_LeftAligned,
    /* usa: 0x09, jpn: 0x09 */ WindataTile_WindowBorder_TopRight_RightAligned,
    /* usa: 0x0a, jpn: 0x0a */ WindataTile_WindowBorder_BottomLeft_LeftAligned,
    /* usa: 0x0b, jpn: 0x0b */ WindataTile_WindowBorder_BottomRight_RightAligned,
    /* usa: 0x0c, jpn: 0x0c */ WindataTile_WindowBorder_TopLeft_TopAligned,
    /* usa: 0x0d, jpn: 0x0d */ WindataTile_WindowBorder_TopRight_TopAligned,
    /* usa: 0x0e, jpn: 0x0e */ WindataTile_WindowBorder_BottomLeft_BottomAligned,
    /* usa: 0x0f, jpn: 0x0f */ WindataTile_WindowBorder_BottomRight_BottomAligned,
    /* usa: 0x10, jpn: 0x10 */ WindataTile_GrayCursor_TopLeft,
    /* usa: 0x11, jpn: 0x11 */ WindataTile_GrayCursor_TopRight,
    /* usa: 0x12, jpn: 0x12 */ WindataTile_GrayCursor_BottomLeft,
    /* usa: 0x13, jpn: 0x13 */ WindataTile_GrayCursor_BottomRight,
#ifdef jpn
    /* usa: ----, jpn: 0x14 */ WindataTile_Digit_0,
    /* usa: ----, jpn: 0x15 */ WindataTile_Digit_1,
    /* usa: ----, jpn: 0x16 */ WindataTile_Digit_2,
    /* usa: ----, jpn: 0x17 */ WindataTile_Digit_3,
    /* usa: ----, jpn: 0x18 */ WindataTile_Digit_4,
    /* usa: ----, jpn: 0x19 */ WindataTile_Digit_5,
    /* usa: ----, jpn: 0x1a */ WindataTile_Digit_6,
    /* usa: ----, jpn: 0x1b */ WindataTile_Digit_7,
    /* usa: ----, jpn: 0x1c */ WindataTile_Digit_8,
    /* usa: ----, jpn: 0x1d */ WindataTile_Digit_9,
#endif
    /* usa: 0x14, jpn: 0x1e */WindataTile_WindowBackground,
    /* usa: 0x15, jpn: 0x1f */WindataTile_WindowBackground_TopLeft,
    /* usa: 0x16, jpn: 0x20 */WindataTile_WindowBackground_TopRight,
    /* usa: 0x17, jpn: 0x21 */WindataTile_WindowBackground_BottomLeft,
    /* usa: 0x18, jpn: 0x22 */WindataTile_WindowBackground_BottomRight,

    // other background tiles, then in intl version icons (8 x 16) for vocations
};

// usa: func_02041fe8
int MeasureTextWidth(const char* text, int fontType);
// usa: func_02042190
// converts size 12 to 1 (fd_me.bin), all others to 0 (fd_s7.bin)
unsigned char GetFontIDBySize(int size);
// usa: func_020421b0
// use enum values of eWindataTile here!
const unsigned char* GetWindataTile(int tile);
// usa: func_020421c4
void InitializeText(SafeAllocator* alloc);
// usa: func_020424ac
// returns a pointer to the '>' closing all open tags. (i.e. add 1 to go past
// the tag entirely)
char* GetTextTagEnd(char*);
inline const char* GetTextTagEnd(const char* x) { return GetTextTagEnd(const_cast<char*>(x)); }
// usa: func_020424e4
int GetNextFontGlyphIndex(const char* tag, int fontType);
// usa: func_0204254c
// fontType = 0: s7 (small font), 1: me (regular font, size 12)
FontIndexFile::Glyph* GetNextFontGlyph(const char* tag, int fontType);
// usa: func_020425b4
FontIndexFile::Glyph* GetFontGlyphByIndex(int glyph, int fontType);
// usa: func_020425e4
int GetFontGlyphKerning(int leftGlyph, int rightGlyph, int fontType);
// usa: func_02042638
FontDataFile* GetFontDataFile(int fontType);
// usa: func_02042648
int GetFontSpaceSize(int fontType);
// usa: func_02042658
int MeasureNumberTextWidth(int fontType, int num);
// usa: func_020426a4
int MeasureNumberTextWidthGivenSize(int fontSize, int num);
// Converts a normal string with glyph tags into the DQ9 encoding (e.g.
// with A = 0x12, <66> = 0x50)
int EncodeDQ9Text(char* decoded, unsigned char* output, int fontType);
// Converts from the DQ9 encoding (where e.g. A = 0x12) to the glyphs for
// that font type.
void DecodeDQ9Text(const unsigned char* encoded, char* output, int fontType);
// usa: func_02042804
// loads a font fron the data in data/pack_lv5/fi_%s.bin and
// data/pack_lv5/fd_%s.bin
void LoadCustomFont(SafeAllocator* alloc, const char* name, FontIndexFile** ppIndex, FontDataFile** ppData);
// usa: func_02042944
// loads both the s7 and me font from data/pack_lv5
void LoadCustomFonts(SafeAllocator* alloc);
// usa: func_020429d4
void* GetFontStagingSpace();
JPNFont* GetJPNFont(int size);
#if defined(jpn)
int GetJPNFontGlyphIndex(int fontSize, const char* text);
#endif

// usa: func_02042a50
const void* GetJPNCharacterBitmap(int size, const char* sjis);

// sizeof == 0x1e2c == 7724.
// jpn: sizeof == 0x1c50 == 7248.
// Dynamically allocated by func_020421c4 (usa) / func_02042964 (jpn). 
// Initialized by func_02042c68 / 02043340, get member types from here
class TextManager
{
public:
    static inline bool IsControlWordJump(unsigned short ctrl)
    {
        return (ctrl & 0xffe0) == 0xffe0;
    }

    static inline bool IsControlWordLabel(unsigned short ctrl)
    {
        return (ctrl & 0xffd0) == 0xffd0;
    }

    static inline unsigned short GetJumpControlIndex(unsigned short ctrl)
    {
        return ctrl ^ 0xffe0;
    }

public:
#if defined(usa)
    Noun* actors_0_[2];
    Noun* actions_8_[2];
    Noun* targets_10_[2];
    Noun* items_18_[2];
    Noun* monsters_20_[2];
    Noun* vocation_28_;
    Noun* reflex_2c_;
    char maybePartySize_30_;
    char maybeNumAlive_31_;
    char pad_32[2];
    UIElement* mainUIElement_34_;
    OBJTextUI* objUI_38_;
    int unknown_3c_;
    int unknown_40_;
    int unknown_44_;
    char* fullMessage_48_;
    // up to 0x80 different glyphs can be displayed at once (see the
    // RenderGlyph array below), this stores indices into that array
    // for each character of the message. Shared between speaker and
    // main message
    unsigned short* glyphIndexList_4c_;
    char* currentPageMessage_50_;
    char* unknown_54_;
    char* unknown_58_; // accessed as unsigned in 0206b224
    // unknown pointer (copied from 02107824) of size 0x960
    void* ptr_5c;
    // holds pointer at 02107818, size 0x960
    char* pageScratchBuffer_60_;
    // holds pointer at 0210780c, size 0x960
    char* scratchBuffer_64_;
    unsigned int length_68_;
    unsigned int glyphIndexListLength_6c_;
    unsigned int unknown_70_;
    unsigned int unknown_74_;
    unsigned int unknown_78_;
    int unknown_7c_;
    int unknown_80_;
    int mainMessageStartOffset_84_;
    unsigned int glyphIndexListMainMessageStart_88_;
    void* unknown_8c_;
    DialogueOptionManager dialogueOptions_90_; // func_0205c790
    int unknown_2c8_;
    unsigned char substruct_2cc_[4];
    int cursorObjectsLoadHandle_2d0_;
    // has 0x400 bytes allocated to it
    SafeAllocator* cursorObjectsAllocator_2d4_;
    OBJSpriteSet* cursorObjects_2d8_; // pointer to object of size 0x54, func_0205a444
    OBJSpriteSet::Metatile* cursorMetatiles_2dc_; // array of size 6
    OBJSpriteSet::List* cursorSpriteList_2e0_; // pointer to object of size 8, func_0205a234
    short unknown_2e4_;
    unsigned char unknown_2e6_;
    unsigned char cursorObjectLoadStatus_2e7_;
    int unknown_2e8_;
    char tmapSecStrings_2ec_[3][0x40];
    char actorBuffer_3ac_[0x40];
    // not entirely sure what these 3 buffers are for in international version,
    // but in jpn they get filled upon seeing things like [sel], [target] or [action]
    // and the getter functions appear consistent between versions. would need to look 
    // at func_ov025_021edb38 (jpn) / func_ov025_021ed634 (usa) to know for sure
    char selBuffer_3ec_[0x40];
    char targetBuffer_42c_[0x40];
    char actionBuffer_46c_[0x40];
    char customStrings_4ac_[16][0x40];
    int unknown_8ac_;
    // not sure about size. Text can have markers <val_1>, <val_2> or similar
    // which get replaced by game quantities e.g. amount of gold, this array
    // stores the replacement values
    int valueLookup_8b0_[16]; // @ 0x8b0
    char unknown_8f0_;
    unsigned char valueAlignments_8f1_[16];
    char unknown_901_;
    unsigned char valueWidths_902_[16];
    char voiceSoundEffectTimer_912_; // counts up, when >= 4 subtract 4 and play the sound effect
    char unk_913[1];
    TextBox mainTextBox_914_; // func_02042fcc 
    TextBox speakerTextBox_930_;
    int unknown_94c_;
    int unknown_950_;
    int chosenAnswer_954_;
    int unknown_958_;
    char substructOrArray_95c_[0x20];
    char substructOrArray_97c_[0x10];
    int questionType_98c_;
    int centerX_990_;
    int unknown_994_;
    int unknown_998_;
    int speakerVoiceType_99c_; // 0 = neutral, 1 = male, 2 = female
    // should be an enum.
    // 0 = waiting for A (no cursor),
    // 1 = waiting for A (with cursor),
    // 2 = pad wait (this seems identical in practice though?) used by e.g. zoom
    // 3 = continuation of message from <ADD> tag (used in cutscenes where the)
    //     textbox normally disappears in between messages
    // 4 = auto-advance (<AUTO=...>),
    // 5 = not waiting (written when you respond to a question or when text advances)
    // 6 = awaiting yes/no or uke/yame choice
    int pauseType_9a0_;
    int gyouParameter_9a4_;
    int fadeFullVisibilityLength_9a8_;
    int fadeFullVisibilityTimer_9ac_;
    int fadeRescaledAlpha_9b0_;
    int numGlyphsInUse_9b4_;
    // holds data about glyphs that are used in the current message
    RenderGlyph glyphs_[0x80];
    // number of times a glyph is used within message
    unsigned char glyphRefcounts_17b8_[0x80];
    int npcID_1838_;
    fix32_t npcPriorRotation_183c_;
    fix32_t turnAngle_1840_;
    fix32_t npcAngleToUse_1844_;
    int unknown_1848_[4]; // probably viewport, and probably a struct
    int unknown_1858_;
    int unknown_185c_;
    int mojiArg1_1860_;
    int mojiArg2_1864_;
    int unknown_1868_;
    int waitTimeLengths_186c_[4]; // func_02045824, used by <TIME=..> tag
    unsigned short color_187c_;
    unsigned short recoveryAmount_187e_; // amount of HP and MP to restore (usually 999)
    char partyMemberIndex_1880_;
    char unk_1881[1];
    unsigned short indexBuffer_1882_[0x40];
    char buffer_1902_[0x40];
    unsigned short unknown_1942_;
    short speakerNameWidth_1944_;
    short unknown_1946_;
    short questIndex_1948_;
    char voiceVolumeLookup_194a_[4];
    char tagSTArray1_194e_[4];
    char tagSTArray2_1952_[4];
    char tagSTArrayIndex_1956_;
    char unknown_1957_;
    char unknown_1958_;
    unsigned char npcReactionSoundTimer_1959_;
    char unknown_195a_;
    // 0x2: shadow (used e.g. by pickup text)
    // 0x4: text will fade in & out
    // --> 0x8: text currently fading in
    // --> 0x10: text currently fully visible
    // --> 0x20: text currently fading out
    // 0x40: vertically centered text
    // 0x80: outline
    unsigned char effects_195b_;
    unsigned char unknown_195c_;
    // low 2 bits determine which offset among (-2, 0), (0, 0), (0, -3), (0, 0) to apply to speaker name
    unsigned char boxShakeTimer_195d_;
    unsigned char autoValue_195e_;
    unsigned char autoRemainingTime_195f_;
    unsigned char pageTValue_1960_; // seems to be time until dialogue advances automatically?
    unsigned char pageTRemainingTime_1961_;
    unsigned char unknown_1962_;
    char unk_1963[1];
    ClipWindow clipWindows_[2];
    char unknown_19ac_;
    char waitTimeQueueIndex_19ad_;
    char cursorBlinkTimer_19ae_;
    bool cursorVisibleThisFrame_19af_;
    unsigned char unknown_19b0_;
    unsigned char showWindow_19b1_; // probably bool
    unsigned char unknown_19b2_; // if 0, voice sound effects don't activate
    unsigned char voicePlaybackState_19b3_; // 1 while voice sound effect is playing
    unsigned char unknown_19b4_;
    char unknown_19b5_;
    bool npcTurnInProgress_19b6_;
    unsigned char npcReactionSoundPlaying_19b7_;
    unsigned char cenTag_19b8_;
    unsigned char unknown_19b9_;
    unsigned char unknown_19ba_;
    char skipTag_19bb_;
    unsigned char unknown_19bc_;
    char unknown_19bd_;
    unsigned char unknown_19be_;
    unsigned char unknown_19bf_;
    bool boxShakeActive_19c0_;
    bool boxShakePending_19c1_;
    unsigned char speakerDifference_19c2_;
    unsigned char unknown_19c3_;
    unsigned char unknown_19c4_;
    unsigned char unknown_19c5_;
    bool recoveryParam_19c6_;
    bool recoveryParam_19c7_; 
    unsigned char unknown_19c8_;
    unsigned char unknown_19c9_;
    bool cursorPresent_19ca_;
    unsigned char unknown_19cb_;
    unsigned char unknown_19cc_;
    unsigned char unknown_19cd_;
    bool unknown_19ce_;
    unsigned char unknown_19cf_;
    unsigned char unknown_19d0_;
    unsigned char unknown_19d1_;
    unsigned char unknown_19d2_;
    unsigned char unknown_19d3_;
    char unknown_19d4_;
    // Q: does this count for a group of enemies too?
    // I couldn't find any uses of the <IF_TARGET_PARTY> tag anywhere...
    bool targetIsParty_19d5_;
    bool actorIsParty_19d6_;
    bool multipleTargets_19d7_;
    // used by <IF_TARGET_MIXED> but I see no usage of this tag
    bool maybeTargetingMultipleGroups_19d8_;
    char unk_19d9[1];
    short unknown_19da_;
    unsigned char fontIndex_19dc_;
    char unk_19dd[3];
    TextBoxGraphics textBoxGraphics_19e0_;
    TextureArena* textureArena_1e28_;
#elif defined(jpn)
    UIElement* mainUIElement_34_; // jpn: 0x0
    OBJTextUI* objUI_38_; // jpn: 0x4
    int unknown_3c_; // jpn: 0x8, I don't know if this is the same one
    int unknown_40_; // jpn: 0xc
    int unknown_44_; // jpn: 0x10
    unsigned short* fullMessage_48_; // jpn: 0x14
    unsigned short* glyphIndexList_4c_; // jpn: 0x18
    unsigned short* currentPageMessage_50_; // jpn: 0x1c
    unsigned short* unknown_54_; // jpn: 0x20
    unsigned short* unknown_58_; // jpn: 0x24
    char unk_jp_28[4];
    char* pageScratchBuffer_60_; // jpn: 0x2c
    char* scratchBuffer_64_; // jpn: 0x30
    unsigned int length_68_; // jpn: 0x34
    unsigned int glyphIndexListLength_6c_; // jpn: 0x38
    unsigned int unknown_70_; // jpn: 0x3c
    unsigned int unknown_74_; // jpn: 0x40
    unsigned int unknown_78_; // jpn: 0x44
    char unk_jp_48[4];
    void* unknown_8c_; // jpn: 0x4c
    DialogueOptionManager dialogueOptions_90_; // jpn: 0x50
    int unknown_2c8_; // jpn: 0x218
    unsigned char substruct_2cc_[4]; // jpn: 0x21c
    char unk_jp_220[8];
    OBJSpriteSet* cursorObjects_2d8_; // jpn: 0x228
    OBJSpriteSet::Metatile* cursorMetatiles_2dc_; // jpn: 0x22c, haven't placed this one yet
    OBJSpriteSet::List* cursorSpriteList_2e0_; // jpn: 0x230
    short unknown_2e4_; // jpn: 0x234
    unsigned char unknown_2e6_; // jpn: 0x236
    char unk_jp_237[0xc - 0x7];
    char actorBuffer_3ac_[0x40]; // jpn: 0x23c
    char selBuffer_3ec_[0x40]; // jpn: 0x27c
    char targetBuffer_42c_[0x40]; // jpn: 0x2bc
    char actionBuffer_46c_[0x40]; // jpn: 0x2fc
    char jpReflexBuffer_jp_33c_[0x40]; // jpn: 0x33c
    char customStrings_4ac_[16][0x40]; // jpn: 0x37c
    int jpValue_77c_; // jpn: 0x77c
    int valueLookup_8b0_[16]; // jpn: 0x780
    char unk_jp_7c0[1];
    unsigned char valueAlignments_8f1_[16]; // jpn: 0x7c1
    char unk_jp_7d1[1];
    unsigned char valueWidths_902_[16]; // jpn: 0x7d2
    char voiceSoundEffectTimer_912_; // jpn: 0x7e2
    char unk_jp_7e3[1];
    TextBox mainTextBox_914_; // jpn: 0x7e4
    TextBox speakerTextBox_930_; // jpn: 0x800
    int unknown_94c_; // jpn: 0x81c
    int unknown_950_; // jpn: 0x820
    int chosenAnswer_954_; // jpn: 0x824
    int unknown_958_; // jpn: 0x828
    char unk_jp_828[0x5c - 0x2c];
    int questionType_98c_; // jpn: 0x85c
    int centerX_990_; // jpn: 0x860
    int unknown_994_; // jpn: 0x864
    int unknown_998_; // jpn: 0x868
    int speakerVoiceType_99c_; // jpn: 0x86c
    int pauseType_9a0_; // jpn: 0x870
    int gyouParameter_9a4_; // jpn: 0x874
    int fadeFullVisibilityLength_9a8_; // jpn: 0x878
    int fadeFullVisibilityTimer_9ac_; // jpn: 0x87c
    int fadeRescaledAlpha_9b0_; // jpn: 0x880
    int numGlyphsInUse_9b4_; // jpn: 0x884
    // holds data about glyphs that are used in the current message
    RenderGlyph glyphs_[0x80]; // jpn: 0x888
    // number of times a glyph is used within message
    unsigned char glyphRefcounts_17b8_[0x80]; // jpn: 0x1688
    int npcID_1838_; // jpn: 0x1708
    fix32_t npcPriorRotation_183c_; // jpn: 0x170c
    fix32_t turnAngle_1840_; // jpn: 0x1710
    fix32_t npcAngleToUse_1844_; // jpn: 0x1714
    int unknown_1848_[4]; // jpn: 0x1718
    int unknown_1858_; // jpn: 0x1728
    int unknown_185c_; // jpn: 0x172c
    int mojiArg1_1860_; // jpn: 0x1730
    int mojiArg2_1864_; // jpn: 0x1734
    int unknown_1868_; // jpn: 0x1738
    int waitTimeLengths_186c_[4]; // jpn: 0x173c
    unsigned short color_187c_; // jpn: 0x174c
    unsigned short recoveryAmount_187e_; // jpn: 0x174e
    char partyMemberIndex_1880_; // jpn: 0x1750
    char unk_jp_1751[1];
    unsigned short indexBuffer_1882_[0x10]; // (size 0x10 instead of 0x40!) jpn: 0x1752
    unsigned short unknown_1942_; // jpn: 0x1772
    short unknown_1946_; // jpn: 0x1774
    short questIndex_1948_; // jpn: 0x1776
    char voiceVolumeLookup_194a_[4]; // jpn: 0x1778
    char tagSTArray1_194e_[4]; // jpn: 0x177c
    char tagSTArray2_1952_[4]; // jpn: 0x1780
    char tagSTArrayIndex_1956_; // jpn: 0x1784
    char unknown_1957_; // jpn: 0x1785
    char unknown_1958_; // jpn: 0x1786
    unsigned char npcReactionSoundTimer_1959_;
    unsigned char unknown_195a_; // jpn: 0x1788
    // 0x2: shadow (used e.g. by pickup text)
    // 0x4: text will fade in & out
    // --> 0x8: text currently fading in
    // --> 0x10: text currently fully visible
    // --> 0x20: text currently fading out
    // 0x40: vertically centered text
    // 0x80: outline
    unsigned char effects_195b_; // jpn: 0x1789
    unsigned char unknown_195c_; // jpn: 0x178a
    unsigned char boxShakeTimer_195d_; // jpn: 0x178b
    unsigned char autoValue_195e_; // jpn: 0x178c
    unsigned char autoRemainingTime_195f_; // ???, jpn: 0x178d ?
    unsigned char pageTValue_1960_; // jpn: 0x178e
    unsigned char pageTRemainingTime_1961_; // ???, jpn: 0x178f ?
    unsigned char unknown_1962_; // jpn: 0x1790
    char unk_jp_1791[3];
    ClipWindow clipWindows_[2]; // jpn: 0x1794
    char unknown_19ac_; // jpn: 0x17dc
    char waitTimeQueueIndex_19ad_; // jpn: 0x17dd
    char cursorBlinkTimer_19ae_; // jpn: 0x17de
    bool cursorVisibleThisFrame_19af_; // jpn: 0x17df
    unsigned char unknown_19b0_; // jpn: 0x17e0
    unsigned char showWindow_19b1_; // jpn: 0x17e1
    unsigned char unknown_19b2_; // jpn: 0x17e2
    unsigned char voicePlaybackState_19b3_; // jpn: 0x17e3
    unsigned char unknown_19b4_; // jpn: 0x17e4
    char unknown_19b5_; // jpn: 0x17e5
    bool npcTurnInProgress_19b6_; // jpn: 0x17e6
    unsigned char npcReactionSoundPlaying_19b7_; // jpn: 0x17e7
    unsigned char cenTag_19b8_; // jpn: 0x17e8
    unsigned char unknown_19b9_; // jpn: 0x17e9
    unsigned char unknown_19ba_; // jpn: 0x17ea
    char skipTag_19bb_; // jpn: 0x17eb
    unsigned char unknown_19bc_; // jpn: 0x17ec
    char unknown_19bd_; // jpn: 0x17ed
    unsigned char unknown_19be_; // jpn: 0x17ee
    unsigned char unknown_19bf_; // jpn: 0x17ef
    bool boxShakeActive_19c0_; // jpn: 0x17f0
    bool boxShakePending_19c1_; // jpn: 0x17f1
    unsigned char unknown_jp_17f2_; // jpn: 0x17f2
    unsigned char speakerDifference_19c2_; // jpn: 0x17f3
    unsigned char unknown_19c3_; // jpn: 0x17f4
    unsigned char unknown_19c4_; // jpn: 0x17f5
    unsigned char unknown_19c5_; // jpn: 0x17f6
    bool recoveryParam_19c6_; // jpn: 0x17f7
    bool recoveryParam_19c7_; // jpn: 0x17f8
    unsigned char unknown_19c8_; // jpn: 0x17f9
    unsigned char unknown_19c9_; // jpn: 0x17fa
    bool cursorPresent_19ca_; // jpn: 0x17fb
    unsigned char unknown_19cb_; // jpn: 0x17fc
    unsigned char unknown_19cc_; // jpn: 0x17fd
    unsigned char unknown_19cd_; // jpn: 0x17fe
    unsigned char unknown_19ce_ : 1; // jpn: 0x17ff.0
    unsigned char unknown_19cf_ : 1; // jpn: 0x17ff.1
    unsigned char unknown_19d0_ : 1; // jpn: 0x17ff.2
    unsigned char unknown_19d1_ : 1; // jpn: 0x17ff.3
    unsigned char unknown_19d2_ : 1; // jpn: 0x17ff.4
    unsigned char unknown_19d3_ : 1; // jpn: 0x17ff.5
    unsigned char unk_jp_17ff_6 : 2;
    short unknown_19da_;
    char unk_jp_1802[2];
    TextBoxGraphics textBoxGraphics_19e0_; // jpn: 0x1804
    TextureArena* textureArena_1e28_; // jpn: 0x1c4c
    
    // objects after this aren't placed yet / known to be present, delete and
    // place above as we go
    Noun* actors_0_[2];
    Noun* actions_8_[2];
    Noun* targets_10_[2];
    Noun* items_18_[2];
    Noun* monsters_20_[2];
    Noun* vocation_28_;
    Noun* reflex_2c_;
    char maybePartySize_30_;
    char maybeNumAlive_31_;
    char pad_32[2];
    void* ptr_5c;
    int unknown_7c_;
    int unknown_80_;
    int mainMessageStartOffset_84_;
    unsigned int glyphIndexListMainMessageStart_88_;
    int cursorObjectsLoadHandle_2d0_;
    // has 0x400 bytes allocated to it
    SafeAllocator* cursorObjectsAllocator_2d4_;
    unsigned char cursorObjectLoadStatus_2e7_;
    int unknown_2e8_;
    char tmapSecStrings_2ec_[3][0x40];
    int unknown_8ac_;
    char unknown_8f0_;
    char unknown_901_;
    char unk_913[1];
    char substructOrArray_95c_[0x20];
    char substructOrArray_97c_[0x10];
    char unk_1881[1];
    char buffer_1902_[0x40];
    short speakerNameWidth_1944_;
    char unk_1963[1];
    char unknown_19d4_;
    // Q: does this count for a group of enemies too?
    // I couldn't find any uses of the <IF_TARGET_PARTY> tag anywhere...
    bool targetIsParty_19d5_;
    bool actorIsParty_19d6_;
    bool multipleTargets_19d7_;
    // used by <IF_TARGET_MIXED> but I see no usage of this tag
    bool maybeTargetingMultipleGroups_19d8_;
    char unk_19d9[1];
    unsigned char fontIndex_19dc_;
    char unk_19dd[3];
#endif

    static TextManager* GetInstance();

    // usa: func_02042a90
    int MaybeAcquireGlyphVRAM(unsigned char* bitfield, unsigned int numBytes);
    // usa: func_02042af4
    void MaybeReleaseGlyphVRAM(unsigned char* bitfield, int idx);

    // usa: func_02042b10
    // sets the pointer in substruct_19e0 at offset 0x440
    void SetActiveTextBox(TextBox*);
    // usa: func_02042b1c
    void SetMainTextBoxActive();

    // usa: func_02042b30
    void SetTextureArena(TextureArena*);

    // usa: func_02042b3c
    // configure text to display like when acquiring an item in overworld /
    // using whistle/vanish etc
    void SetModeOverworldMessage();

    // usa: func_02042b98
    void ConfigureMainTextBox(int x, int y, int width, int height);

    // usa: func_02042c68
    // seems to be called once at startup, once at title screen and
    // once after loading a save
    void Initialize();

    // usa: func_02043000
    // called when resetting after a quicksave, getting past the splash screens
    // and after completing initial character creation
    void Destroy();

    // usa: func_02043040
    void DestroyRenderGlyphs();
    // usa: func_020430b0
    // also clears some bools and NPC data
    void ResetBoxes();

    // usa: func_02043124
    // clears BG layers 1,2,3 and hides layers 2 & 3
    void ResetTextBGLayers();

    // usa: func_02043204
    void Cleanup();

    // usa: func_02043224
    void Close();

    // usa: func_020432c4
    void InitializeRenderGlyphs();

    // usa: func_02043368
    void LoadCursorGraphics();

    // usa: func_0204359c
    void UpdatePendingMessages(unsigned int minTicks);

    // usa: func_020439b0
    void RefreshGraphics(bool arg);

    // usa: func_020440a4
    void CreateTextBoxGraphics();
    // usa: func_020440b8
    // the data isn't used, it's reached from GetFileFromNARCInMemory
    void LoadTextBoxGraphics(SafeAllocator* alloc, const void* data);

    // usa: func_020440cc
    // checks input etc to determine whether to advance, then does so accordingly.
    // returns true on message advance
    bool TryAdvanceMessage();

    // usa: func_02044420
    int GetControlWordNumExtraWords(const void* text) const;

    // usa: func_02044494
    // identical to func_0206ac6c, might take unsigned short* instead?
    bool IsNextCharacterControlAlt(const void* text) const;

    // usa: func_020444bc
    void ResumeTextScroll();

    // usa: func_020444d4
    void Update(unsigned int numTicks);

    // usa: func_020444e0
    void Draw();

    // usa: func_02044530
    void DrawDialogueOptions(bool use2D);
    // usa: func_0204459c
    void DrawBlinkingCursor(bool use2D);
    // usa: func_02044830
    void GetLineCenteringOffsets(int* outXs, int* outYs) const;

    // usa: func_0204483c
    // replaces TIME, RECT, WIN, CEN, MOJI and SKIP tags as well as newlines
    // with control characters
    void ConvertBoxModifierTags(const char* in, char* out);

    // usa: func_020449a4
    // process modifiers like <CEN> at the start of some text and return
    // a pointer past these
    const char* HandleImmediateBoxTags(const char* in);

    // usa: func_02044c74
    void ClearUIElement(UIElement* element);

    // usa: func_02044f3c
    void AddMessage(const char* msg, int graphicsMode);

    // usa: func_0204500c
    // graphicsMode = 0 to use the 3D rendering engine, = 1 to use
    // the 2D engine
    void ShowMessage(const char* msg, int graphicsMode, int width);

    // usa: func_020455f8
    void PlayVoiceSoundEffect();
    // usa: func_02045688
    void StopVoiceSoundEffect();
    // usa: func_020456d0
    void UpdateCursorBlink();

    // usa: func_02045740
    void HandleUnknownInput_02045740();

    // usa: func_020457e0
    int GetChosenAnswer() const;
    // usa: func_020457e8
    void RecordWaitTimeValue(int value);
    // usa: func_02045824
    // slot == -1 to save to all 4 slots
    void RecordWaitTimeValue(int value, int slot);

    
#if defined(usa)
    // usa: func_020459b8
    int LoadNewGlyph(unsigned char glyphIndex, const FontIndexFile::Glyph* glyph, unsigned char fontIndex);
    // usa: func_02045c00
    int GetGlyphIndex(const FontIndexFile::Glyph* glyph);
#elif defined(jpn)
    int LoadNewGlyph(const char* text, int jpnGlyphIndex, unsigned char fontSize);
    int GetGlyphIndex(const char* text, int fontSize);
#endif
    // usa: func_02045cac
    void ReleaseAllGlyphs();

    
#if defined(usa)
    // usa: func_02045d14
    // converts the text into the 16-bit index encoding (written into outWords)
    // and returns the number of words written
    unsigned short AcquireText16Bit(const char* text, unsigned short* outWords, unsigned char fontIndex);
    int MeasureText16Bit(const unsigned short* words, int numWords, unsigned char fontIndex);
    // usa: func_02045f3c
    // args 5 and 6 are unused and probably remnants from jpn version.
    // In 2D mode only white and green text is supported, and if you repeat
    // the first character 10 times the function will return early. wtf?
    void DrawPreprocessedText(const unsigned short* words, int x, int y, unsigned short color,
        int, int, bool use2D, unsigned char fontIndex, int lineSpacing);
#elif defined(jpn)
    unsigned short AcquireText16Bit(const char* text, unsigned short* outWords, unsigned char fontSize);
    int MeasureText16Bit(int fontSize, const unsigned short* words, int numWords);
    void DrawPreprocessedText(const unsigned short* words, int x, int y, unsigned short color,
        int spacingX, int, bool use2D);
#endif

   
    
#if defined(usa)
    // usa: func_020462d0
    void ReleaseText16Bit(unsigned short* words, int len);
#else
    // jpn: func_020471d0
    void ReleaseText16Bit(int fontSize, unsigned short* words, int len);
#endif
    // usa: func_02046380
    void ClearCachedData();

    // usa: func_020464dc
    void StorePartyMemberIndex(char idx);
    // usa: func_020464e8
    void StoreMapSectionString(int section, const char* str);
    // usa: func_02046404
    void StoreActorString(const char* str);
    // usa: func_02046520
    void StoreSelString(const char* str);
    // usa: func_0204653c
    void StoreTargetString(const char* str);
    // usa: func_02046558
    void StoreActionString(const char* str);
    // usa: func_02046574
    void StoreCustomString(int index, const char* str);
    // usa: func_020465c0
    void StoreValue(int index, int value);
    // usa: func_020465d8
    void SetValueAlignment(int index, int alignment);
    // usa: func_020465f0
    void SetValueWidth(int index, int width);
    // usa: func_02046608
    void ProcessMarkup(int unused, const char* input, char* output, int boxWidth, int margin, unsigned char fontIndex);
    // usa: func_020466c8
    void SetObjUI(OBJTextUI* ui);

    // usa: func_020654b8
    void RenderGlyph2D(UIElement* renderer, RenderGlyph* glyph, short x, short y, unsigned char colorIndex);

    // usa: func_020656d0
    unsigned short GetNextWord() const;

    // usa: func_020656e4
    // parameter is num ticks but is unused
    bool UpdateNPCTurn(unsigned int);
    // usa: func_02065758
    // advances the timer for exclamation/question
    bool UpdateNPCReaction(unsigned int numTicks);
    // usa: func_020657c8
    bool UpdateFadingText(unsigned int numTicks);
    // usa: func_020658ac
    void UpdateBoxShake(unsigned int numTicks);

    // usa: func_02065920
    void AdvanceAutoTimer(unsigned int ticks);
    // usa: func_02065990
    void InternalUpdate(unsigned int numTicks);
#ifdef jpn
    // jpn: func_02067ea0
    int DrawFurigana(int x, int y, const unsigned short* mainText,
        const unsigned short* furiganaText, int alpha, bool use2D);
#endif

    // usa: func_02066a6c
    void DrawSpeakerName(bool use2D);

    // usa: func_02066cf0
    void InternalDraw(bool use2D);

    // usa: func_020675fc
    void DrawNPCOverheadIcon();

    // usa: func_020676e0
    void CheckAndHandleDialogueOption(unsigned int numTicks);

    // usa: func_020678bc
    // 0 = yes, 1 = no, -1 = undecided, -2 = cancelled (no)
    void ProcessYesNoInput(int input);
    // usa: func_020679d4
    // 0 = yes, 1 = no, -1 = undecided, 2 = cancelled (no)
    void ProcessUkeYameInput(int input);
#ifdef jpn
    // jpn: 0x0206935c
    void ProcessUnknownSevenWayInput(int input);
#endif

    // usa: func_02067a9c
    bool IsNextCharacterInteractionControl(const void* input) const;
    // usa: func_02067ad8
    bool IsNextCharacterControlOrJump(const void* input) const;

#ifdef jpn
    bool IsWordInteractionControl(unsigned short word) const;
    bool IsWordControlOrJump(unsigned short word) const;
#endif

    // usa: func_02067b28
    void InternalProcessPendingMessage();
    // usa: func_02067e58
    void InternalUpdatePendingMessages(unsigned int minTicks);

    // usa: func_02067e98
    // processes and loads the next message when the previous ended with <ADD>
    void ProcessTextContinuation(const char* message);

    // usa: func_0206831c
    void SubstituteValueTags(const char* input, char* output);
    // substitute any character that is not: 1) within a <tag>; 2) a special character
    // such as ' ', '/' or '\n', or the literal R"\n"; or 3) a recognized tag
    // of the font; with the tag "< >"
    void SubstituteUnsupportedCharacters(char* input, char* output, unsigned char fontType);
    // usa: func_02068f40
    // handle things like <IF_HOST_MALE>he<ELSE_HOST_NOT_MALE>she<ENDIF_HOST_MALE>
    // by evaluating the relevant condition.
    // Accepted conditionals:
    // func_0206852c	<IF_SP><ELSE_NOT_SP><ENDIF_SP>
    // func_02068558	<IF_HOST_MALE><ELSE_HOST_NOT_MALE><ENDIF_HOST_MALE>
    // func_02068580	<IF_ADDRESSEE_MALE><ELSE_ADDRESSEE_NOT_MALE><ENDIF_ADDRESSEE_MALE>
    // func_020685a4	<IF_HERO_MALE><ELSE_HERO_NOT_MALE><ENDIF_HERO_MALE>
    // func_020685cc	<IF_MALE><ELSE_NOT_MALE><ENDIF_MALE>
    // func_020685f0	<IF_FEMALE_PARTY><ELSE_NOT_FEMALE_PARTY><ENDIF_FEMALE_PARTY>
    // func_02068650	<IF_SOLO><ELSE_NOT_SOLO><ENDIF_SOLO>               // this check is simpler than the alone check. Probably this is '1 person in party'. Fires on wipe
    // func_0206867c	<IF_SOLOHOST><ELSE_NOT_SOLOHOST><ENDIF_SOLOHOST>
    // func_020686e0	<IF_ALONE><ELSE_NOT_ALONE><ENDIF_ALONE>            // ..and this is '1 living party member?'
    // func_02068768	<IF_SING VAL_1><ELSE_NOT_SING><ENDIF_SING>
    // func_0206877c	<IF_SING VAL_2><ELSE_NOT_SING><ENDIF_SING>
    // func_02068790	<IF_SING VAL_3><ELSE_NOT_SING><ENDIF_SING>
    // func_020687a4	<IF_SING VAL_4><ELSE_NOT_SING><ENDIF_SING>
    // func_020687b8	<IF_SING VAL_5><ELSE_NOT_SING><ENDIF_SING>
    // func_020687cc	<IF_I_NAME_PLRNOUN><ELSE_NOT_PLRNOUN><ENDIF_PLRNOUN>
    // func_020687cc	<IF_I_NAME1_PLRNOUN><ELSE_NOT_PLRNOUN><ENDIF_PLRNOUN>
    // func_020687f8	<IF_M_NAME_PLRNOUN><ELSE_NOT_PLRNOUN><ENDIF_PLRNOUN>
    // func_02068824	<IF_I_NAME_M><IF_I_NAME_F><IF_I_NAME_N><ENDIF_I_NAME_MFN>
    // func_02068840	<IF_M_NAME_M><IF_M_NAME_F><IF_M_NAME_N><ENDIF_M_NAME_MFN>
    // func_0206885c	<IF_ACTION_M><IF_ACTION_F><IF_ACTION_N><ENDIF_ACTION>
    // func_02068878	<IF_ACTOR_MALE><ELSE_ACTOR_NOT_MALE><ENDIF_ACTOR_MALE>
    // func_02068894	<IF_ACTOR_M><IF_ACTOR_F><IF_ACTOR_N><ENDIF_ACTOR_MFN>
    // func_020688b0	<IF_TARGET_M><IF_TARGET_F><IF_TARGET_N><ENDIF_TARGET_MFN>
    // func_020688cc	<IF_TARGET_PARTY><ELSE_TARGET_NOT_PARTY><ENDIF_TARGET_PARTY>
    // func_020688e4	<IF_ACTOR_PARTY><ELSE_ACTOR_NOT_PARTY><ENDIF_ACTOR_PARTY>
    // func_020688fc	<IF_ACTOR_TARGET><ELSE_ACTOR_NOT_TARGET><ENDIF_ACTOR_TARGET>
    // func_02068928	<IF_ACTOR_PR><ELSE_ACTOR_NOT_PR><ENDIF_ACTOR_PR>
    // func_02068954	<IF_TARGET_PR><ELSE_TARGET_NOT_PR><ENDIF_TARGET_PR>
    // func_02068980	<IF_TARGET_SING><ELSE_TARGET_PLR><ENDIF_TARGET>
    // func_0206898c	<IF_TARGET_MIXED><ELSE_TARGET_NOT_MIXED><ENDIF_TARGET_MIXED>
    // func_020689a4	<IF_VOWEL_FR_HERO><ELSE_CONSONANT_FR_HERO><ENDIF_VOWEL_FR_HERO>
    // func_020689e4	<IF_VOWEL_FR_ADDRESSEE><ELSE_CONSONANT_FR_ADDRESSEE><ENDIF_VOWEL_FR_ADDRESSEE>
    // func_02068a20	<IF_VOWEL_FR_LEADER><ELSE_CONSONANT_FR_LEADER><ENDIF_VOWEL_FR_LEADER>
    // func_02068a5c	<IF_VOWEL_FR_I><ELSE_CONSONANT_FR_I><ENDIF_VOWEL_FR_I>
    // func_02068a5c	<IF_VOWEL_FR_I1><ELSE_CONSONANT_FR_I><ENDIF_VOWEL_FR_I>
    // func_02068a8c	<IF_VOWEL_FR_I2><ELSE_CONSONANT_FR_I><ENDIF_VOWEL_FR_I>
    // func_02068abc	<IF_VOWEL_FR_M><ELSE_CONSONANT_FR_M><ENDIF_VOWEL_FR_M>
    // func_02068aec	<IF_VOWEL_FR_VOCATION><ELSE_CONSONANT_FR_VOCATION><ENDIF_VOWEL_FR_VOCATION>
    // func_02068b1c	<IF_VOWEL_FR_ACTOR><ELSE_CONSONANT_FR_ACTOR><ENDIF_VOWEL_FR_ACTOR>
    // func_02068b4c	<IF_VOWEL_FR_TARGET><ELSE_CONSONANT_FR_TARGET><ENDIF_VOWEL_FR_TARGET>
    // func_02068b7c	<IF_SING_FR VAL_1><ELSE_NOT_SING_FR><ENDIF_SING_FR>
    // func_02068b94	<IF_SING_FR VAL_2><ELSE_NOT_SING_FR><ENDIF_SING_FR>
    // func_02068bac	<IF_SING_FR VAL_3><ELSE_NOT_SING_FR><ENDIF_SING_FR>
    // func_02068bc4	<IF_SING_FR VAL_4><ELSE_NOT_SING_FR><ENDIF_SING_FR>
    // func_02068bdc	<IF_SING_FR VAL_5><ELSE_NOT_SING_FR><ENDIF_SING_FR>
    // func_02068bf4	<IF_VOWEL_HERO><ELSE_CONSONANT_HERO><ENDIF_VOWEL_HERO>
    // func_02068c30	<IF_VOWEL_LEADER><ELSE_CONSONANT_LEADER><ENDIF_VOWEL_LEADER>
    // func_02068c6c	<IF_VOWEL_I><ELSE_CONSONANT_I><ENDIF_VOWEL_I>
    // func_02068c9c	<IF_VOWEL_M><ELSE_CONSONANT_M><ENDIF_VOWEL_M>
    // func_02068ccc	<IF_VOWEL_VOCATION><ELSE_CONSONANT_VOCATION><ENDIF_VOWEL_VOCATION>
    // func_02068cfc	<IF_VOWEL_ACTOR><ELSE_CONSONANT_ACTOR><ENDIF_VOWEL_ACTOR>
    // func_02068d2c	<IF_VOWEL_TARGET><ELSE_CONSONANT_TARGET><ENDIF_VOWEL_TARGET>
    // func_02068d5c	<IF_LAST_LETTER_S_I><ELSE_NOT_LAST_LETTER_S_I><ENDIF_LAST_LETTER_S_I>
    // func_02068d8c	<IF_LAST_LETTER_S_M><ELSE_NOT_LAST_LETTER_S_M><ENDIF_LAST_LETTER_S_M>
    // func_02068dbc	<IF_LAST_LETTER_S_DE_ACTOR><ELSE_NOT_LAST_LETTER_S_DE_ACTOR><ENDIF_LAST_LETTER_S_DE_ACTOR>
    // func_02068dec	<IF_LAST_LETTER_S_DE_TARGET><ELSE_NOT_LAST_LETTER_S_DE_TARGET><ENDIF_LAST_LETTER_S_DE_TARGET>
    void SubstituteConditionals(char* input, char* output, unsigned char fontType);

    // missing processing step 02069234 that handles tags like <LEADER>
    // or <TMAP_SEC_1>, as well as some unknown stuff involving articles?
    void SubstituteNamesAndArticles(char* input, char* output, unsigned char fontType);

    // Replaces e.g. "<CAP>hello" with "Hello"
    void SubstituteCaps(char* input, char* output, unsigned char fontType);

    // func_0206973c: "PAGE_T=" // declare page end, auto-advance after given time
    // func_02069790: "PAGE>" // declare page end
    // func_020697b8: "AUTO=" // also auto-advances, used with 'but the enemy are too stunned to move'
    // func_0206980c: "ADD>" // maybe prevents box disappearing during cutscene? see e.g. Grand Lizzier
    // func_02069834: "TIME=" // used to add a delay/block input for a time (used for quest completion)
    // func_02069884: "PAD_WAIT>" // await input?
    // func_020698ac: "PAD_T=" // ???
    // func_020698fc: "PAD_WAIT_NOCUR>" // await input, don't show cursor/down arrow
    // func_02069924: "WIN_ON>"
    // func_0206994c: "WIN_OFF>"
    // func_02069974: "CEN_ON>"
    // func_0206999c: "CEN_OFF>"
    // func_020699c4: "ALL_RECOVER="
    // func_02069a4c: "ST="
    // func_02069ae4: "YESNO>"
    // func_02069b0c: "NOYES>"
    // func_02069b34: "YESNO_NOTSE>"
    // func_02069b5c: "YESNO_NOTSE_IIE>"
    // func_02069b84: "UKEYAME>" // seems to be a variant of yes/no? used in quests
    // func_02069bac: "LB_"
    // func_02069be4: "JP_"
    // func_02069c1c: "TURN="
    // func_02069ce0: "QUEST_SE>" // accepting a quest?
    // func_02069d08: "QUEST=" // makes quest appear on top screen?
    // func_02069d6c: "QUEST_HAN>" // complete quest?
    // func_02069d94: "QUEST_FAILED>"
    // func_02069dbc: "/QUEST>"
    // func_02069de4: "N_TURN>" // might mean 'don't turn'? (normally character turns toward player and stays that way)
    // func_02069e0c: "END_R_TURN>"
    // func_02069e34: "R_TURN>"
    // func_02069e5c: "TURN_P>" // probably turn to player?
    // func_02069e84: "EXC>" // exclamation/alert
    // func_02069eac: "QES>" // question/confused
    // func_02069ed4: "YES>"
    // func_02069efc: "NO>"
    // func_02069f24: "UKE>"
    // func_02069f4c: "YAME>"
    // func_02069f74: "END>"
    // func_02069f9c: "CLOSE>"
    // func_02069fc4: "SHAKE>" // shakes the text box (see e.g. heavy hatchet quest, aquila gets kafrizzled)
    void SubstituteControlTags(char* input, char* output);
    
#ifdef jpn
    bool IsWordControl(unsigned short word) const;
    int GetControlWordNumExtraWords(unsigned short word) const;
    void SubstituteJpnVariables(int fontSize, const char* input, char* output);
    void SubstituteJpnTags(char* input, char* output);
    void AdvanceTextCursorTo(char** cursor, const char* target, unsigned int targetLength) const;
#endif

    // Handles tags like <EXC> (play exclamation/alert), <COLOR=r,g,b> (presumably
    // sets text color but I've never seen it) that can be processed immediately, and
    // returns a pointer past the processed tags. (Stops as soon as it sees a tag
    // that can't be processed here)
    char* HandleImmediateTags(char* input);

#if defined(usa)
    // usa: func_0206a974
    void LoadFirstPage(const char* fullMessage, int boxWidth);
#elif defined(jpn)
    void LoadFirstPage(const char* fullMessage);
#endif

    // usa: func_0206aa28
    void CopyPage();
#ifdef usa
    // usa: func_0206abf8
    int GetControlWordNumExtraWords(const char* input) const;
#endif
    // usa: func_0206ac6c
    bool IsNextCharacterControl(const char* input) const;
#if defined(usa)
    // usa: func_0206ac94
    // might be supposed to take unsigned char* input
    char* FindControlCharacter(unsigned short control, char* input) const;
#elif defined(jpn)
    unsigned short* FindControlCharacter(unsigned short control, unsigned short* input) const;
#endif

    // usa: func_0206ad74
    void ComputeSpeaker();

    // usa: func_0206b104
    void ReleaseMainMessageGlyphs();
#if defined(usa)
    // usa: func_0206b198
    // decreases the refcount for a character (glyph allocation index or control)
    void ReleaseGlyphByIndex(unsigned short ch);
#elif defined(jpn)
    void ReleaseGlyphByIndex(unsigned char fontSize, unsigned short ch);
#endif
    // usa: func_0206b224
    void LoadNextPage();
#if defined(usa)
    // usa: func_0206b2c8
    // Specify the response as a control word (e.g. 0xff14 for yes)
    void SubmitQuestionResponse(unsigned short response, char* searchStart);
    // usa: func_0206b37c
    int MeasureLine(const char* text) const;
#elif defined(jpn)
    void SubmitQuestionResponse(unsigned short response, unsigned short* searchStart);
    int MeasureLine(const unsigned short* text) const;
#endif

    
    // usa: func_0206b528
    void InternalGetLineCenteringOffsets(int* outXs, int* outYs) const;
    // usa: func_0206b61c
    // bit speculative as I haven't seen this called anywhere
    void AdvanceLine();

    // usa: func_0206b6b8
    // text in middle of screen e.g. Celestria in finale
    void CenterTextVertical();

    // usa: func_0206b7b0
    void PositionOptionDialogue();

    // usa: func_0206b804
    void GetBoxShakeOffset(int* outX, int* outY);

    // usa: func_0206b974
    void CalculateNewlines(bool arg2, char* input, char* output, int boxWidth,
        int margin, bool useNewlineControl, unsigned char fontType);
};

void CapitalizeFirstGlyph(const char* input, char* output, int fontIndex);

#if defined(usa)
// these need to go somewhere else I think
void BlitGlyphTo4BitPixelBuffer(int x, int y, const FontIndexFile::Glyph* glyph, unsigned char* dstBuffer,
    int bufferW, int bufferH, unsigned char color, unsigned char fontIndex);
#elif defined(jpn)
void Blit1BitBitmapTo4BitPixelBuffer(short x, short y, unsigned char color,
    const void* argsrc, short srcWidth, short srcHeight,
    void* argdst, short dstWidth, short dstHeight);
#endif

#if defined(usa)
extern unsigned int data_021077fc;
#elif defined(jpn)
extern unsigned int data_0210773c;
#endif