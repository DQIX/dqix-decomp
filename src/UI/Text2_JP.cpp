#ifdef jpn

#include "UI/Text.h"
#include "std_library_functions.h"
#include "Util/StringTests.h"
#include "GameState/GameState.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/HWRegisters.h"
#include "NitroSDK/ColorEffects.h"
#include "NitroSDK/Overlays.h"
#include "Graphics/VRAMStaging.h"
#include "Resource/GameStrings.h"
#include <globaldefs.h>
#include <asmhacks.h>

extern "C"
{
    // probably atoi
    int func_020059b0(const char*);
    // probably atof
    double func_020054f0(const char*);

    // get language
    int func_0200fb08(GameState*);
    GameResources* func_0200f9e8(GameState*);
    void* func_0200ff18(GameState*);
    void* func_0200ff54(GameState*);
    // get party data struct?
    unsigned char* func_02010684(GameState*);
    // get total number of player characters, including companions
    // and wifi players. (Q: Does this count Ivor?)
    unsigned char func_02011538(GameState*);

    void func_0202e7f4(void*, Vector3fix*, int*, int*);

    void* func_0203e1e0(void*, int);
    void* func_0203d484();
    Vector3fix func_02040bf4(void*);
    void func_02040fec(void*, fix32_t);
    fix32_t func_02040edc(void*);
    fix32_t func_02040f1c(void*);

    int func_02042764(const char*);

    int func_02047944(void*);
    int func_02047980(void*, int);

    int func_020546a8(PartyMember*);
    void func_0205c840(void*);

    void func_0205fc30(void*, int);
    // play sound effect?
    void func_0205fd8c(void*, int effect, int);

    void func_0208c76c(void*);
    void func_0208c78c(void*);
    void func_0208c800(void*, int, int);


    // probably get quest manager instance or something?
    void* func_020969bc();
    int func_020981fc(void*, unsigned char);
    // maybe convert quest ID to real quest ID?
    unsigned char func_02098210(void*, unsigned char);
    void func_0209e5a8(void*, int);
    int func_0209e7a4(void*);

    // is overlay loaded
    CBool func_020a366c(unsigned int);

    int func_020a453c(void*);

    // based on usage with quests, probably get day/time data
    void func_020d0bc8(int*);
    void func_020d0c74(int*);

    // alternative strlen implementation
    int func_020d2ff0(const char*);

    void func_ov017_0218c1e0(int, char);
    void func_ov017_0218c218(char);
    // heal the party?
    void func_ov017_0218e390(GameResources*, void*);
    int func_ov017_021a58e4(GameResources*);
    void func_ov017_021a64e8(void*);

    /* jpn */
    int func_0200ff04(GameState*);
    int func_0200ff0c(GameState*); // get party leader index
    void func_02010690(GameState*, int, int*, unsigned int*);
    void func_020106ec(GameState*, PartyMember**, unsigned int*);

    struct MaybeCustomizationData
    {
        char unk[0x14];
        unsigned char gender : 1;
    };
    MaybeCustomizationData* func_020541fc(void*);
}

/* usa */

template<class FuncPtr>
struct TextProcessingCallback
{
    const char* tag;
    FuncPtr callback;
};

extern const unsigned char data_020e87e0[];

extern char data_EN_020f08dc[]; // "//"
extern char data_EN_020f08df[]; // "%d<W=%d>"
extern char data_EN_020f08e8[]; // "<W=%d>%d"
extern char data_EN_020f08f1[]; // "%d"
extern char data_EN_020f08f4[]; // "< >"
extern char data_EN_020f08fa[]; // "<%s>"
extern char data_EN_020f08ff[]; // "<IF_"
extern char data_EN_020f0904[]; // "[WPN"
extern char data_EN_020f0909[]; // "[ACTER" (typo?)
extern char data_EN_020f0910[]; // "error"
extern char data_EN_020f0979[]; // "*:"
extern char data_EN_020f097c[]; // "*<:>"
 /* jpn */

struct Rodata_020e87dc
{
    char unk_0[0x6];
    char seText[3];
    char nwText[3];
    char swText[3];
    char neText[3];
    char unk_12[0xa];
    short seIndices[2];
} extern const data_020e87dc;
extern const char data_020e87f4[4];
extern const char data_020e8818[4];
extern const short data_020e881c[4];
extern const short data_020e8824[4];
extern const short data_020e882c[4];
extern const short data_020e8834[4];
extern const char data_020e883c[14];
extern const unsigned short data_020e884a[10];
extern const char data_020e885e[21];
extern const char* data_020e8874[6];
extern const char data_020e888c[25];

typedef char JPNColorName[3];
extern const JPNColorName data_020e88a5[10];

extern void (TextManager::*data_020f079c[2])(int);

extern char data_020f07b4[]; // "???" (yes)
extern char data_020f07b9[]; // "??????" (no)
extern char data_020f07c0[]; // "??????" (accept?)
extern char data_020f07c7[]; // "????" (decline?)
extern char data_020f07ce[]; // "?u"
extern char data_020f07d1[]; // "??"
extern char data_020f07d4[]; // "[WPN"
extern char data_020f07d9[]; // "[ACTER"
extern char data_020f07e0[]; // "[SEL"
extern char data_020f07e5[]; // "[TARGET"
extern char data_020f07ed[]; // "[ACTION"
extern char data_020f07f5[]; // "[REFLEX"
extern char data_020f07fd[]; // "[VAL"
extern char data_020f0802[]; // "%d"
extern char data_020f0805[]; // "[??????"
extern char data_020f080d[]; // "[?A?C?e??"
extern char data_020f0817[]; // "[NUMBER]"
extern char data_020f0820[]; // "[Number]"
extern char data_020f0829[]; // "[???l"
extern char data_020f082f[]; // "%d<W=%d>"
extern char data_020f0838[]; // "<W=%d>%d"
extern char data_020f0841[]; // "?G???["
extern char data_020f0848[]; // "<SIZE="
extern char data_020f084f[]; // "<SELECT_ITEM>"
extern char data_020f085d[]; // "<PAGE_T="
extern char data_020f0866[]; // "<PAGE>"
extern char data_020f086d[]; // "<AUTO="
extern char data_020f0874[]; // "<ADD>"
extern char data_020f087a[]; // "<TIME="
extern char data_020f0881[]; // "<PAD_WAIT>"
extern char data_020f088c[]; // "<PAD_T="
extern char data_020f0894[]; // "<PAD_WAIT_NOCUR>"
extern char data_020f08a5[]; // "<WIN_ON>"
extern char data_020f08ae[]; // "<WIN_OFF>"
extern char data_020f08b8[]; // "<CEN_ON>"
extern char data_020f08c1[]; // "<CEN_OFF>"
extern char data_020f08cb[]; // "<ALL_RECOVER="
extern char data_020f08d9[]; // "<ST="
extern char data_020f08de[]; // "<X="
extern char data_020f08e2[]; // "<Y="
extern char data_020f08e6[]; // "<XY="
extern char data_020f08eb[]; // "<W="
extern char data_020f08ef[]; // "<H="
extern char data_020f08f3[]; // "<WH="
extern char data_020f08f8[]; // "<YESNO>"
extern char data_020f0900[]; // "<NOYES>"
extern char data_020f0908[]; // "<YESNO_NOTSE>"
extern char data_020f0916[]; // "<YESNO_NOTSE_IIE>"
extern char data_020f0928[]; // "<UKEYAME>"
extern char data_020f0932[]; // "<VOICE_VOLUME="
extern char data_020f0941[]; // "<SEL_"
extern char data_020f0947[]; // "<LB_"
extern char data_020f094c[]; // "<JP_"
extern char data_020f0951[]; // "<IF_SP>"
extern char data_020f0959[]; // "<ELSE_SP>"
extern char data_020f0963[]; // "<END_SP>"
extern char data_020f096c[]; // "<IF_OTOKO>"
extern char data_020f0977[]; // "<ELSE_OTOKO>"
extern char data_020f0984[]; // "<END_OTOKO>"
extern char data_020f0990[]; // "<IF_OTOKO_HOST>"
extern char data_020f09a0[]; // "<ELSE_OTOKO_HOST>"
extern char data_020f09b2[]; // "<END_OTOKO_HOST>"
extern char data_020f09c3[]; // "<IF_SNPC>"
extern char data_020f09cd[]; // "<ELSE_SNPC>"
extern char data_020f09d9[]; // "<END_SNPC>"
extern char data_020f09e4[]; // "<TURN="
extern char data_020f09eb[]; // "<QUEST_SE>"
extern char data_020f09f6[]; // "<ME_"
extern char data_020f09fb[]; // "<SE_"
extern char data_020f0a00[]; // "<QUEST="
extern char data_020f0a08[]; // "<QUEST_HAN>"
extern char data_020f0a14[]; // "<QUEST_FAILED>"
extern char data_020f0a23[]; // "</QUEST>"
extern char data_020f0a2c[]; // "<N_TURN>"
extern char data_020f0a35[]; // "<END_R_TURN>"
extern char data_020f0a42[]; // "<R_TURN>"
extern char data_020f0a4b[]; // "<TURN_P>"
extern char data_020f0a54[]; // "<EXC>"
extern char data_020f0a5a[]; // "<QES>"
extern char data_020f0a60[]; // "<YES>"
extern char data_020f0a66[]; // "<NO>"
extern char data_020f0a6b[]; // "<UKE>"
extern char data_020f0a71[]; // "<YAME>"
extern char data_020f0a78[]; // "<END>"
extern char data_020f0a7e[]; // "<CLOSE>"
extern char data_020f0a86[]; // "<SHAKE>"
extern char data_020f0a8e[]; // "<N_WEST>"
extern char data_020f0a97[]; // "<S_WEST>"
extern char data_020f0aa0[]; // "<N_EAST>"
extern char data_020f0aa9[]; // "<S_EAST>"
extern char data_020f0ab2[]; // "?`" (jpn letter)
extern char data_020f0ab5[]; // "??" (jpn letter)
extern char data_020f0ab8[]; // "?O" (jpn letter)
extern char data_020f0abb[]; // "<RECT="
extern char data_020f0ac2[]; // "<WIN>"
extern char data_020f0ac8[]; // "<CEN>"
extern char data_020f0ace[]; // "<GYOU="
extern char data_020f0ad5[]; // "<MOJI="
extern char data_020f0adc[]; // "<COLOR="
extern char data_020f0ae4[]; // "<SKIP>"
extern char data_020f0aeb[]; // "?v"


extern char data_021086a4[]; // sound effect system?

extern char data_021098ac[];

void ShowBinaryOptionDialogue(DialogueOptionManager* dialogue, int defaultOption, const char* optionA, const char* optionB)
{
    dialogue->Reset();
    dialogue->gridMenu_1c_.touchInputEnabled_94_ = dialogue->gridMenu_1c_.keyInputEnabled_95_ = true;
    dialogue->gridMenu_1c_.touchInput_4_.SetSize(1, 2, BasicGridMenu::ElementOrdering_ColumnMajor);
    dialogue->gridMenu_1c_.keyInput_54_.SetSize(1, 2, BasicGridMenu::ElementOrdering_ColumnMajor);
    dialogue->gridMenu_1c_.touchInput_4_.SetElementCount(2);
    dialogue->gridMenu_1c_.keyInput_54_.SetElementCount(2);
    dialogue->AddOption(optionA);
    dialogue->AddOption(optionB);
    dialogue->textBox_b4_.x = 0;
    dialogue->textBox_b4_.y = 0;
    dialogue->ConfigureTouchRegions();
    TextManager::GetInstance()->PositionOptionDialogue();
    dialogue->ConfigureTouchRegions();
    dialogue->gridMenu_1c_.touchInput_4_.SetCurrentElementAndRemoveHighlight(defaultOption);
    dialogue->gridMenu_1c_.keyInput_54_.SetCurrentElementIndex(defaultOption);
    dialogue->unknown_234_ = true;
    dialogue->unknown_4_.SetFields(true);
    dialogue->unknown_233_ = true;
    dialogue->unknown_234_ = true;
    dialogue->unknown_4_.SetFields(true);
    dialogue->Show();
    if (GetCurrentMainScreen() == 1)
        dialogue->gridMenu_1c_.touchInputEnabled_94_ = false;
}

static void WriteTextureCoords(fix32_t x, fix32_t y)
{
    short xFixed4 = x >> 8;
    short yFixed4 = y >> 8;
    GXFIFO_VERTEX_TEXCOORD = (unsigned short)xFixed4 | ((unsigned short)yFixed4 << 16);
}

void Unknown_02065418(int arg)
{
    if (!func_020a366c(OVERLAY_ID(17)))
        return;
    void* ptr = func_0200f9e8(GameState::GetInstance())->unknown_ptr_array_36fc[0];
    if (ptr == NULL)
        return;
    if (func_02047944(ptr) == 45 || func_02047944(ptr) == 42)
        return;
    if (arg != 0)
        return;
    SetMainEnabledLayers(GetMainEnabledLayers() | 0x10);
    ColorEffect_ConfigureAlphaBlend(ADDR_BLDCNT, 1 << 1, 1 << 0, 10, 6);
}

void RenderGlyph2DToBuffer(void* buffer, short bufWidth, short bufHeight,
    RenderGlyph* glyph, short x, short y, unsigned char colorIndex)
{
    char str[3] = {0};
    str[0] = glyph->characterBytes[0];
    str[1] = glyph->characterBytes[1];

    const void* sourceBitmap = GetJPNCharacterBitmap(glyph->fontSize, str);
    if (sourceBitmap == NULL)
        return;
    JPNFont* font = GetJPNFont(glyph->fontSize);
    if (font == NULL)
        return;
    unsigned char sourceWidth = font->glyphWidth;
    unsigned char sourceHeight = font->glyphHeight;

    unsigned char effects = TextManager::GetInstance()->effects_195b_;
    if (effects & 0x80)
    {
        for (unsigned char i = 0; i < 4; i++)
        {
            Blit1BitBitmapTo4BitPixelBuffer(x + data_020e881c[i], y + data_020e8824[i],
                colorIndex, sourceBitmap, sourceWidth, sourceHeight,
                buffer, bufWidth, bufHeight);
        }
        Blit1BitBitmapTo4BitPixelBuffer(x + 1, y + 1,
            colorIndex, sourceBitmap, sourceWidth, sourceHeight,
            buffer, bufWidth, bufHeight);
    }
    else if (effects & 2)
    {
        Blit1BitBitmapTo4BitPixelBuffer(x + 1, y + 1,
            1, sourceBitmap, sourceWidth, sourceHeight,
            buffer, bufWidth, bufHeight);
        Blit1BitBitmapTo4BitPixelBuffer(x, y,
            colorIndex, sourceBitmap, sourceWidth, sourceHeight,
            buffer, bufWidth, bufHeight);
    }
    else
    {
        Blit1BitBitmapTo4BitPixelBuffer(x, y,
            colorIndex, sourceBitmap, sourceWidth, sourceHeight,
            buffer, bufWidth, bufHeight);
    }
}

void TextManager::RenderGlyph2D(UIElement *renderer, RenderGlyph *glyph, short x, short preShiftY, unsigned char colorIndex)
{
    char str[3] = {0};
    str[0] = glyph->characterBytes[0];
    str[1] = glyph->characterBytes[1];

    short y = preShiftY - (short)(mainUIElement_34_->topTile_ae_ * 8);
    unsigned char i;
    unsigned char fontSize = glyph->fontSize;
    unsigned char effects = TextManager::GetInstance()->effects_195b_;

    short outX, outY;

    if (effects & 0x80)
    {
        for (i = 0; i < 4; i++)
        {
            renderer->RenderText(x + data_020e882c[i], y + data_020e8834[i], str,
                fontSize, 1, &outX, &outY);
        }
        renderer->RenderText(x + 1, y + 1, str, fontSize, colorIndex, &outX, &outY);
    } else if (effects & 2)
    {
        int shadowX = x + 1, shadowY = y + 1;
        int mainX = x, mainY = y;
        renderer->RenderText(shadowX, shadowY, str, fontSize, 1, &outX, &outY);
        renderer->RenderText(mainX, mainY, str, fontSize, colorIndex, &outX, &outY);
    } else
    {
        renderer->RenderText(x, y, str, fontSize, colorIndex, &outX, &outY);
    }
}

unsigned short TextManager::GetNextWord() const
{
    return glyphIndexList_4c_[unknown_78_];
}

bool TextManager::UpdateNPCTurn(unsigned int)
{
    if (!npcTurnInProgress_19b6_)
        return false;

    void* npc = func_0203e1e0(func_0203d484(), npcID_1838_);
    if (npc == NULL)
        return false;

    bool stillInProgress = true;

    func_02040fec(npc, npcAngleToUse_1844_);
    fix32_t targetAngle = func_02040edc(npc);
    fix32_t currentAngle = func_02040f1c(npc);
    if (targetAngle == currentAngle)
    {
        npcTurnInProgress_19b6_ = false;
        stillInProgress = false;
    }
    return stillInProgress;
}

bool TextManager::UpdateNPCReaction(unsigned int numTicks)
{
    void* npc = func_0203e1e0(func_0203d484(), npcID_1838_);
    if (npc == NULL)
        return false;

    if (!npcReactionSoundPlaying_19b7_)
        return false;
    
    bool stillPlaying = true;

    unsigned char dt = numTicks;
    if (npcReactionSoundTimer_1959_ < dt)
        npcReactionSoundTimer_1959_ = 0;
    else
        npcReactionSoundTimer_1959_ -= dt;

    if (npcReactionSoundTimer_1959_ == 0)
    {
        stillPlaying = false;
        npcReactionSoundPlaying_19b7_ = false;
    }
    return stillPlaying;
}

bool TextManager::UpdateFadingText(unsigned int numTicks)
{
    bool success = false;
    if ((effects_195b_ & 4) && pauseType_9a0_ == 0)
    {
        if (effects_195b_ & 8)
        {
            fadeRescaledAlpha_9b0_ += ((31 << 16) / 60);
            if (fadeRescaledAlpha_9b0_ >= (31 << 16))
            {
                fadeRescaledAlpha_9b0_ = 31 << 16;
                fadeFullVisibilityTimer_9ac_ = 0;
                effects_195b_ &= ~8;
                effects_195b_ |= 0x10;
            }
        }
        else if (effects_195b_ & 0x10)
        {
            fadeFullVisibilityTimer_9ac_ += numTicks;
            if (fadeFullVisibilityLength_9a8_ <= fadeFullVisibilityTimer_9ac_)
            {
                fadeFullVisibilityTimer_9ac_ = fadeFullVisibilityLength_9a8_;
                effects_195b_ &= ~0x10;
                effects_195b_ |= 0x20;
            }
        }
        else if (effects_195b_ & 0x20)
        {
            fadeRescaledAlpha_9b0_ -= ((31 << 16) / 60);
            if (fadeRescaledAlpha_9b0_ <= 0)
            {
                fadeRescaledAlpha_9b0_ = 0;
                effects_195b_ &= ~0x20;
            }
        }
        success = true;
    }
    return success;
}

void TextManager::UpdateBoxShake(unsigned int numTicks)
{
    if (boxShakePending_19c1_ && !boxShakeActive_19c0_)
    {
        boxShakeActive_19c0_ = true;
        boxShakeTimer_195d_ = 30;
    }
    if (!boxShakeActive_19c0_)
        return;

    if (boxShakeTimer_195d_ <= numTicks)
    {
        if (boxShakePending_19c1_)
            boxShakeTimer_195d_ += (30 - numTicks);
        else
        {
            boxShakeTimer_195d_ = 0;
            boxShakeActive_19c0_ = false;
        }
    }
    else
    {
        boxShakeTimer_195d_ -= numTicks;
    }
}

void TextManager::AdvanceAutoTimer(unsigned int ticks)
{
    if (unknown_19d0_ != 0 || pauseType_9a0_ != 4)
        return;

    voiceSoundEffectTimer_912_ = 0;
    if (ticks < autoRemainingTime_195f_)
    {
        autoRemainingTime_195f_ -= ticks;
        return;
    }

    // timer ran out
    autoRemainingTime_195f_ = 0;
    cursorBlinkTimer_19ae_ = 0;
    cursorVisibleThisFrame_19af_ = 0;
    unknown_19cd_ = 1;
    unknown_40_ = 0;
    unknown_44_ = 0;

    ReleaseMainMessageGlyphs();
    LoadNextPage();
    pauseType_9a0_ = 5;
}

void TextManager::InternalUpdate(unsigned int argNumTicks)
{
    int numTicks = argNumTicks;
    if (numTicks == 0)
        numTicks = 1;
    if (cursorSpriteList_2e0_ != NULL && unknown_2e6_ != 0 && pauseType_9a0_ == 6)
    {
        if (GetCurrentMainScreen() == 1) // main engine on top screen
        {
            cursorSpriteList_2e0_->SetSpriteOBJIndex(0, 30);
        }
        cursorSpriteList_2e0_->UpdateAll(numTicks);
    }

    if (unknown_998_ == 0)
        return;

    if (unknown_19d1_ != 0)
    {
        unknown_1958_ -= numTicks;
        if (unknown_1958_ < 0)
        {
            ReleaseMainMessageGlyphs();
            Cleanup();
        }
        return;
    }

    UpdateNPCTurn(numTicks);
    if (UpdateNPCReaction(numTicks))
        return;
    
    if (showWindow_19b1_)
    {
        textBoxGraphics_19e0_.Update(numTicks);
        if (textBoxGraphics_19e0_.IsBoxHidden())
            textBoxGraphics_19e0_.BeginDisplay();
        if (!textBoxGraphics_19e0_.IsBoxActive())
            return;
    }

    if (unknown_19ce_)
        unknown_44_ = unknown_78_;
    
    if (unknown_19b4_)
    {
        unknown_1868_ += numTicks;
        if (unknown_1868_ >= mojiArg2_1864_)
        {
            unknown_1868_ = 0;
            AdvanceLine();
            unknown_19b4_ = 0;
            pauseType_9a0_ = 5;
            unknown_19b5_ = 0;
        }
        return;
    }

    if (UpdateFadingText(numTicks))
        return;
    UpdateBoxShake(numTicks);

    if (effects_195b_ & 1)
    {
        if (func_0209e7a4(data_021098ac) == 0)
            effects_195b_ &= ~1;
    }
    else
    {
        if (unknown_8c_ != 0 && ((unsigned char*)unknown_8c_)[0xd4] == 2)
            return;

        if (unknown_19c9_)
        {
            if (func_0209e7a4(data_021098ac) == 0)
            {
                unknown_78_++;
                unknown_19c9_ = 0;
            }
            return;
        }

        UpdateCursorBlink();
        if (TryAdvanceMessage())
        {
            unknown_19d1_ = true;
            unknown_1958_ = 5;
            return;
        }

        if (pauseType_9a0_ != 5)
        {
            AdvanceAutoTimer(numTicks);
            if (unknown_19bc_ != 0)
                HandleUnknownInput_02045740();
            CheckAndHandleDialogueOption(numTicks);
            StopVoiceSoundEffect();
            return;
        }
    }

    if (unknown_1946_ < 0 && unknown_19c8_ == 0)
    {
        voiceSoundEffectTimer_912_ = 0;
        StopVoiceSoundEffect();
    }
    else // if (glyphIndexListMainMessageStart_88_ < unknown_78_)
    {
        if (voiceSoundEffectTimer_912_>= 4)
        {
            voiceSoundEffectTimer_912_ -= 4;
            StopVoiceSoundEffect();
            PlayVoiceSoundEffect();
        }
        // why not use the numTicks argument?
        voiceSoundEffectTimer_912_ += GameState::GetInstance()->GetTickCount();
    }

    bool furiganaActive = false;

    // wtf?
    if (unknown_19c5_ != 0)
        numTicks = 16;
    int numLoopIterations = numTicks;

    while (numLoopIterations != 0)
    {
        if (glyphIndexListLength_6c_ <= unknown_78_)
            return;
        unsigned short glyph = glyphIndexList_4c_[unknown_78_];
        if (IsWordControl(glyph))
        {
            int numExtraWords = GetControlWordNumExtraWords(glyph);
            if (numExtraWords != 0)
            {
                unknown_78_ += numExtraWords;
                unknown_78_++;
                continue;
            }
            if (glyph == ControlWord_End)
            {
                if (effects_195b_ & 4)
                {
                    effects_195b_ |= 8;
                }
                pauseType_9a0_ = 0;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_EndRTurn)
            {
                pauseType_9a0_ = 0;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_Close)
            {
                pauseType_9a0_ = 0;
                StopVoiceSoundEffect();
                Cleanup();
                ResetTextBGLayers();
                return;
            }
            else if (glyph == ControlWord_Auto)
            {
                pauseType_9a0_ = 4;
                StopVoiceSoundEffect();
                autoRemainingTime_195f_ = autoValue_195e_;
                voiceSoundEffectTimer_912_ = 0;
                if (unknown_19da_ >= 0)
                {
                    autoRemainingTime_195f_ = unknown_19da_;
                    unknown_19da_ = -1;
                }
                return;
            }
            else if (glyph == ControlWord_PageT)
            {
                pageTRemainingTime_1961_ = pageTValue_1960_;
                pauseType_9a0_ = 1;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_Page)
            {
                pauseType_9a0_ = 1;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_Add)
            {
                pauseType_9a0_ = 3;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_AllRecover)
            {
                struct RecoveryData {
                    bool unknown_0;
                    bool unknown_1;
                    unsigned short recoveryAmount;
                    bool unknown_4;
                    bool unknown_5;
                } recoveryData;
                recoveryData.unknown_0 = false;
                recoveryData.unknown_1 = false;
                recoveryData.recoveryAmount = 0;
                recoveryData.unknown_4 = false;
                recoveryData.unknown_5 = false;
                recoveryData.unknown_0 = recoveryParam_19c6_ == 0;
                recoveryData.unknown_1 = recoveryParam_19c7_ == 0;
                recoveryData.recoveryAmount = recoveryAmount_187e_;
                recoveryData.unknown_4 = true;
                func_ov017_0218e390(GetGameResources(), &recoveryData);
                unknown_78_++;
                return;
            }
            else if (glyph == ControlWord_ST)
            {
                int var16 = unknown_1957_;
                if (var16 >= 0 && var16 < tagSTArrayIndex_1956_)
                {
                    int var17;
                    int var18 = tagSTArray2_1952_[var16];
                    var17 = tagSTArray1_194e_[var16];
                    if (var18 > 0)
                    {
                        func_0205fd8c(data_021086a4, 0x65, 0); // heal sound effect
                        if (var18 == 2) // used for "... returns to life" & "is no longer poisoned"
                        {
                            var17 = -1;
                            func_ov017_0218c1e0(1, -1);
                            func_ov017_0218c218(-1);
                        }
                    }
                    if (var17 >= 10 && var17 <= 50)
                    {
                        int numTens = (var17 / 10) - 1;
                        if ((numTens >= 0 && numTens <= 3) ? 1 : 0)
                        {
                            func_ov017_0218c1e0(1, numTens);
                            func_ov017_0218c218(numTens);
                        }
                        var17 -= (numTens + 1) * 10;
                    }
                    if ((var17 >= 0 && var17 <= 3) ? 1 : 0)
                    {
                        func_ov017_0218c1e0(1, var17);
                        func_ov017_0218c218(var17);
                        GameResources* res = GetGameResources();
                        if (func_02047980(res->unknown_ptr_array_36fc[0], 12) != 0)
                            func_ov017_021a64e8(res->unknown_ptr_array_371c[0]);
                    }
                }
                unknown_1957_++;
                unknown_78_++;
                return;
            }
            else if (glyph == ControlWord_Time)
            {
                if (unknown_19d0_ != 0)
                    return;
                StopVoiceSoundEffect();
                waitTimeLengths_186c_[unknown_19ac_]--;
                if (waitTimeLengths_186c_[unknown_19ac_] <= 0)
                {
                    waitTimeLengths_186c_[unknown_19ac_] = 0;
                    unknown_78_++;
                    unknown_19ac_++;
                    unknown_19ac_ &= 3;
                    voiceSoundEffectTimer_912_ = 0;
                }
                return;
            }
            else if (glyph == ControlWord_PadWait)
            {
                pauseType_9a0_ = 2;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_PadT)
            {
                StopVoiceSoundEffect();
                waitTimeLengths_186c_[unknown_19ac_]--;
                if (waitTimeLengths_186c_[unknown_19ac_] > 0)
                {
                    if (g_keyManager.TestKeysPressed(0xfe3) == 0 && !g_touchInput.pressed_)
                        return;
                }
                waitTimeLengths_186c_[unknown_19ac_] = 0;
                unknown_78_++;
                unknown_19ac_++;
                unknown_19ac_ &= 3;
                voiceSoundEffectTimer_912_ = 0;
                return;
            }
            else if (glyph == ControlWord_PadWaitNoCursor)
            {
                cursorPresent_19ca_ = false;
                pauseType_9a0_ = 2;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_WinOn)
            {
                showWindow_19b1_ = true;
                unknown_19cd_ = true;
            }
            else if (glyph == ControlWord_WinOff)
            {
                showWindow_19b1_ = false;
                unknown_19cd_ = true;
            }
            else if (glyph == ControlWord_CenOn)
            {
                cenTag_19b8_ = true;
            }
            else if (glyph == ControlWord_CenOff)
            {
                cenTag_19b8_ = false;
            }
            else if (glyph == ControlWord_Turn)
            {
                npcAngleToUse_1844_ = turnAngle_1840_;
                npcTurnInProgress_19b6_ = true;
                unknown_78_++;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_RTurn)
            {
                npcAngleToUse_1844_ = npcPriorRotation_183c_;
                npcTurnInProgress_19b6_ = true;
                unknown_78_++;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_TurnP)
            {
                PartyMember* leader = GameState::GetInstance()->GetPartyLeader();
                void* npc = func_0203e1e0(func_0203d484(), npcID_1838_);
                if (leader != NULL && npc != NULL)
                {
                    Vector3fix leaderPos = leader->position_;
                    Vector3fix npcPos = func_02040bf4(npc);
                    npcAngleToUse_1844_ = fix32ReduceAngle0To2Pi(fix32_Atan2(
                        leaderPos.x - npcPos.x, leaderPos.z - npcPos.z
                    ));
                    npcTurnInProgress_19b6_ = true;
                    StopVoiceSoundEffect();
                }
                unknown_78_++;
                return;
            }
            else if (glyph == ControlWord_Exclamation)
            {
                StopVoiceSoundEffect();
                npcReactionSoundTimer_1959_ = 60;
                npcReactionSoundPlaying_19b7_ = true;
                unknown_195c_ = 0;
                unknown_78_++;
                voiceSoundEffectTimer_912_ = 0;
                func_0205fd8c(data_021086a4, 6, 0);
                return;
            }
            else if (glyph == ControlWord_Question)
            {
                StopVoiceSoundEffect();
                npcReactionSoundTimer_1959_ = 60;
                npcReactionSoundPlaying_19b7_ = true;
                unknown_195c_ = 1;
                unknown_78_++;
                voiceSoundEffectTimer_912_ = 0;
                func_0205fd8c(data_021086a4, 28, 0);
                return;
            }
            else if (glyph == ControlWord_YesNo || glyph == ControlWord_NoYes ||
                glyph == ControlWord_YesNo_NotSe || glyph == ControlWord_YesNo_NotSe_IIE)
            {
                Unknown_02065418(unknown_19cc_);
                int initialOption = 0;
                if (unknown_2c8_ == 1 || glyph == ControlWord_NoYes)
                    initialOption = 1;
                unknown_2c8_ = 0;
                // why does the compiler not allow overloading these?
                ::ShowBinaryOptionDialogue(&dialogueOptions_90_, initialOption, data_020f07b4, data_020f07b9);
                chosenAnswer_954_ = initialOption;
                unknown_19ba_ = true;
                questionType_98c_ = 0;
                pauseType_9a0_ = 6;
                StopVoiceSoundEffect();
                func_0205fd8c(data_021086a4, 5, 0);
                bool var28 = true;
                GameState* gs = GameState::GetInstance();
                GameResources* res = func_0200f9e8(gs);
                if (gs->unknown_5cc8_ == 2)
                    var28 = false;
                if (res != NULL && var28)
                    res->unknown_4354 = 10;
                return;
            }
            else if (glyph == ControlWord_UkeYame)
            {
                // enable OBJ layer
                DISPCNT = (DISPCNT & ~0x1f00) | ((GetMainEnabledLayers() | 0x10) << 8);
                Unknown_02065418(unknown_19cc_);
                ::ShowBinaryOptionDialogue(&dialogueOptions_90_, 0, data_020f07c0, data_020f07c7);
                chosenAnswer_954_ = 0;
                unknown_19ba_ = true;
                questionType_98c_ = 1;
                pauseType_9a0_ = 6;
                StopVoiceSoundEffect();
                func_0205fd8c(data_021086a4, 5, 0);
                GameResources* res = func_0200f9e8(GameState::GetInstance());
                if (res != NULL)
                    res->unknown_4354 = 10;
                return;
            }
            else if (glyph == ControlWord_QuestSE)
            {
                unsigned short* var37 = (unsigned short*)unknown_8c_;
                // jpn version doesn't check whether this is null
                var37[0x6d] |= 0x40;
                func_0208c800(unknown_8c_, questIndex_1948_, 0);
                effects_195b_ |= 1;
                void* quests = func_020969bc();
                int var39 = func_020981fc(quests, questIndex_1948_);

                int maybeDayData[4];
                int maybeTimeData[3];
                func_020d0bc8(maybeDayData);
                func_020d0c74(maybeTimeData);

                struct QuestData {
                    unsigned int unknown_0 : 7;
                    unsigned int unknown_7 : 4;
                    unsigned int unknown_b : 5;
                    unsigned int unknown_10 : 5;
                    unsigned int unknown_15 : 6;
                } data;
                data.unknown_0 = maybeDayData[0];
                data.unknown_7 = maybeDayData[1];
                data.unknown_b = maybeDayData[2];
                data.unknown_10 = maybeTimeData[0];
                data.unknown_15 = maybeTimeData[1];
                ((QuestData*)((char*)quests + 0x178))[var39] = data;
                func_0209e5a8(data_021098ac, 50);
            }
            else if (glyph > ControlWord_MEBase && glyph < ControlWord_MEBase + 21)
            {
                StopVoiceSoundEffect();
                func_0209e5a8(data_021098ac, glyph - ControlWord_MEBase + 49);
                unknown_19c9_ = true;
                return;
            }
            else if (glyph >= ControlWord_SEBase - 1 && glyph <= ControlWord_SEBase + 1)
            {
                int effectID = -1;
                if (glyph == ControlWord_SEBase)
                    effectID = 14;
                if (effectID >= 0)
                    func_0205fd8c(data_021086a4, 14, 0);
            }
            else if (glyph == ControlWord_Quest)
            {
                short* questData = (short*)unknown_8c_;
                if (questData != NULL)
                    questData[0x69] = questIndex_1948_;
            }
            else if (glyph == ControlWord_QuestHan)
            {
                unsigned short* questData = (unsigned short*)unknown_8c_;
                if (questData != NULL)
                {
                    questData[0x6d] |= 0x200;
                    func_0208c76c((void*)unknown_8c_);
                    effects_195b_ |= 1;
                    func_0209e5a8(data_021098ac, 51);
                }
            }
            else if (glyph == ControlWord_QuestFailed)
            {
                unsigned short* questData = (unsigned short*)unknown_8c_;
                if (questData != NULL)
                {
                    questData[0x6d] |= 0x300;
                    func_0208c76c((void*)unknown_8c_);
                    effects_195b_ |= 1;
                    func_0209e5a8(data_021098ac, 68);
                }
            }
            else if (glyph == ControlWord_SlashQuest)
            {
                if (unknown_8c_ != NULL)
                    func_0208c78c((void*)unknown_8c_);
            }
            else if (glyph == ControlWord_ActivateFurigana)
            {
                furiganaActive = true;
            }
            else if (glyph == ControlWord_CloseFurigana)
            {
                furiganaActive = false;
            }
            else if (glyph >= ControlWord_VoiceVolumeBase && glyph <= ControlWord_VoiceVolumeBase + 3)
            {
                int volume = voiceVolumeLookup_194a_[glyph - ControlWord_VoiceVolumeBase];
                // approximation to map [0, 15] to [0, 127]
                func_0205fc30(data_021086a4, ((volume * 0x21dd) >> 10) & 0x7f);
            }
            else if (glyph == ControlWord_Shake)
            {
                boxShakeActive_19c0_ = true;
                boxShakeTimer_195d_ = 30;
            }
            else if (glyph == ControlWord_FullSpace || glyph == ControlWord_HalfSpace)
            {
                numLoopIterations++;
            }
        }
        pauseType_9a0_ = 5;
        unknown_78_++;
        if (!furiganaActive)
            numLoopIterations--;
    }
}

int TextManager::DrawFurigana(int x, int y, const unsigned short* mainText,
    const unsigned short* furiganaText, int alpha, bool use2D)
{
    RenderGlyph* dumbGlyph;

    int furiganaWidth = 0;
    int mainLength = 0;
    while (mainText[mainLength] != ControlWord_ActivateFurigana)
        mainLength++;
    
    int furiganaLength = 0;
    while (furiganaText[furiganaLength] != ControlWord_CloseFurigana)
    {
        unsigned short word = furiganaText[furiganaLength];
        if (!IsWordControl(word) && word < 0x80)
        {
            dumbGlyph = &glyphs_[word];
            char glyphString[3] = {0};
            glyphString[0] = dumbGlyph->characterBytes[0];
            glyphString[1] = dumbGlyph->characterBytes[1];
            furiganaWidth += func_02042764(glyphString);
        }
        furiganaLength++;
    }

    int drawX = x + (((mainLength - 2) * mojiArg1_1860_ + 12 - furiganaWidth) >> 1);
    // you can't make any of these implicit, you have to actively go out of your
    // way to pick these types and declare them in this order. very cool
    int drawY = y - 7;
    int objDrawY;
    short bufferedDrawY;
    short use2DDrawY;
    RenderGlyph* glyphs;
    unsigned short color = 0x56b5;
    if (!showWindow_19b1_)
        color = 0x6b5a;
    glyphs = glyphs_;
    objDrawY = drawY - 116;
    bufferedDrawY = drawY - 116;
    use2DDrawY = drawY + 2;

    for (const unsigned short* loopFurigana = furiganaText;
            *loopFurigana != ControlWord_CloseFurigana; loopFurigana++)
    {
        unsigned short word = *loopFurigana;
        if (IsWordControl(word))
            continue;

        RenderGlyph* glyph = &glyphs[word];
        if (use2D)
        {
            RenderGlyph2D(mainUIElement_34_, glyph, drawX, use2DDrawY, 6);
        }
        else if (unknown_19ce_)
        {
            if (unknown_44_ != unknown_78_)
            {
                void* stagingMemory = AllocateVRAMStagingMemory(0x3000);
                if (stagingMemory != NULL)
                {
                    unsigned int offset = textureArena_1e28_->GetImageVRAMOffset();
                    RenderGlyph2DToBuffer(stagingMemory, 256, 96, glyph,
                        drawX, bufferedDrawY, (!showWindow_19b1_ ? 1 : 0) + 6);
                    StageMemoryToVRAM(VRAMSubregion_TextureImage, stagingMemory, offset + 0x700, 
                        0x3000, true, false);
                    FreeVRAMStagingMemory(stagingMemory);
                }
            }
        }
        else if (objUI_38_ != NULL)
        {
            char glyphString[3] = {0};
            glyphString[0] = glyph->characterBytes[0];
            glyphString[1] = glyph->characterBytes[1];
            objUI_38_->DrawText(0, drawX, objDrawY, glyphString, 6, 6);
        }
        else
        {
            glyph->drawX = drawX;
            glyph->drawY = drawY;
            glyph->drawZ = 0;
            glyph->Draw(color, NULL, alpha);
        }

        char glyphString[3] = {0};
        glyphString[0] = glyph->characterBytes[0];
        glyphString[1] = glyph->characterBytes[1];
        drawX += func_02042764(glyphString);
    }

    return furiganaLength - 1;
}

void TextManager::DrawSpeakerName(bool use2D)
{
    if (!unknown_19c4_)
        return;
    TextBoxGraphics* boxHandler = &textBoxGraphics_19e0_;
    unsigned int count;
    unsigned short* indices;
    RenderGlyph* glyph;
    int i;
    count = 0;
    indices = NULL;
    if (unknown_19c3_ != 0)
    {
        indices = indexBuffer_1882_;
        count = unknown_1942_ & 255;
    }
    if (indices != NULL) {
        int shakeX, shakeY;
        GetBoxShakeOffset(&shakeX, &shakeY);
        short x, y;
        boxHandler->GetBoxPosition(&x, &y);
        y -= 19;
        boxHandler->activeBox_ = &speakerTextBox_930_;
        if (boxHandler->activeBox_ != NULL)
        {
            boxHandler->activeBox_->scaleX = 1 << 12;
            boxHandler->activeBox_->scaleY = 1 << 12;
        }
        if (boxHandler->activeBox_ != NULL)
            boxHandler->activeBox_->status = 2;
        if (use2D)
            boxHandler->SetBoxPosition(x, y);
        else
        {
            boxHandler->SetBoxPosition(x + shakeX, y + shakeY);
            boxHandler->Draw(true, 0);
        }
        int speakerNameWidth = count * 10;
        short widthRounding = 8 - (speakerNameWidth & 7);
        x += (widthRounding + 18) >> 1;
        y += 5;
        for (unsigned char i = 0; i < count; i++) {
            unsigned short code = indices[i];
            if ((code & 0xff00) == 0xff00)
            {
                if (code == ControlWord_End)
                    break;
                if (code == ControlWord_Unknown_ff19)
                {
                    x += 10;
                    continue;
                }
                if (code == ControlWord_FullSpace)
                {
                    x += 10;
                    continue;
                }
                if (code == ControlWord_HalfSpace)
                {
                    x += 5;
                    continue;
                }
                code &= 0x7f;
            }
            glyph = &glyphs_[code];
            if (use2D)
                RenderGlyph2D(mainUIElement_34_, glyph, x, y, 15);
            else
            {
                glyph->SetPosition(x, y, 0);
                glyph->Draw(color_187c_, 0, 31);
            }
            x += 10;
        }
    }
    boxHandler->activeBox_ = &mainTextBox_914_;
}

void TextManager::InternalDraw(bool use2D)
{
    if (unknown_19cc_ != 0)
        return;

    int shakeX, shakeY;
    GetBoxShakeOffset(&shakeX, &shakeY);

    if ((unknown_998_ != 0 && showWindow_19b1_) || unknown_19cb_ != 0)
    {
        if (unknown_19cb_ != 0 && textBoxGraphics_19e0_.IsBoxHidden())
        {
            textBoxGraphics_19e0_.BeginDisplay();
            textBoxGraphics_19e0_.Update(1);
        }

        if (unknown_998_ != 0 && showWindow_19b1_)
            DrawSpeakerName(use2D);

        short boxX, boxY;
        textBoxGraphics_19e0_.GetBoxPosition(&boxX, &boxY);
        textBoxGraphics_19e0_.SetBoxPosition(boxX + shakeX, boxY + shakeY);

        if (!use2D)
        {
            if (objUI_38_ != NULL)
                objUI_38_->DrawTextBoxBorder();
            else
                textBoxGraphics_19e0_.Draw(true, 1);
        }

        textBoxGraphics_19e0_.SetBoxPosition(boxX, boxY);
    }

    if (unknown_998_ == 0)
        return;

    DrawNPCOverheadIcon();
    int* pViewport = NULL;
    if (unknown_19b9_ == 1)
        pViewport = unknown_1848_;
    
    if (unknown_54_ == NULL || unknown_58_ == NULL)
        return;
    if (glyphIndexListLength_6c_ == 0)
        return;

    DrawDialogueOptions(use2D);

    int var48 = 0;
    int lineCenteringX[16] = {0};
    int lineCenteringY[16] = {0};

    int alphaSrc = 31, alphaDst = 31;
    if (effects_195b_ & 4)
    {
        alphaDst = fadeRescaledAlpha_9b0_ >> 16;
        if (use2D)
        {
            alphaDst &= 31;
            if (alphaDst != 0)
                alphaSrc = 15 - (alphaDst >> 1);
            ColorEffect_ConfigureAlphaBlend(ADDR_BLDCNT, BLEND_TARGET_BG3, BLEND_TARGET_BG0, alphaDst, alphaSrc);
        }
    }

    unsigned short nextWord;
    if (unknown_19c5_ != 0)
    {
        nextWord = glyphIndexList_4c_[unknown_78_];
        if (!IsNextCharacterInteractionControl(&nextWord))
            return;
    }

    if (effects_195b_ & 0x40)
        CenterTextVertical();

    if (cenTag_19b8_)
    {
        GetLineCenteringOffsets(lineCenteringX, lineCenteringY);
        for (int i = 0; i < 16; i++)
            lineCenteringY[i] = unknown_185c_;
    }
    else
    {
        for (int i = 0; i < 16; i++)
        {
            lineCenteringX[i] = unknown_1858_ + 12;
            lineCenteringY[i] = unknown_185c_;
        }
    }

    RenderGlyph* rglyph;
    
    unsigned char lastGlyphIndex = 0xff;
    unsigned char thisGlyphIndex; // var40
    unsigned int numWords = unknown_78_;
    int offsetX, offsetY;
    unsigned int wordIndex = unknown_74_;
    unsigned int messageStart = glyphIndexListMainMessageStart_88_;
    if (wordIndex < messageStart)
        wordIndex = messageStart;

    unsigned char spaceSize = GetFontSpaceSize(fontIndex_19dc_);
    offsetY = lineCenteringY[0] - unknown_1868_;
    offsetX = lineCenteringX[0];

    for (; wordIndex < numWords; wordIndex++)
    {
        nextWord = glyphIndexList_4c_[wordIndex];
        if (IsNextCharacterControlAlt(&nextWord))
        {
            if (IsNextCharacterInteractionControl(&nextWord))
                break;
            if (nextWord == ControlWord_LineBreak)
            {
                int vSpacing = mojiArg2_1864_;
                offsetX = lineCenteringX[var48 + 1];
                var48++;
                offsetY += vSpacing;
                lastGlyphIndex = 0xff;
            }
            else if (nextWord == ControlWord_Unknown_ff19)
            {
                offsetX += spaceSize + 1;
                lastGlyphIndex = 0xff;
            }
            continue;
        }

        rglyph = &glyphs_[nextWord];
        //thisGlyphIndex = rglyph->indexInFontFile;
        offsetX += GetFontGlyphKerning(lastGlyphIndex, thisGlyphIndex, fontIndex_19dc_);
        lastGlyphIndex = thisGlyphIndex;

        if (use2D)
        {
            if (unknown_40_ <= wordIndex)
                RenderGlyph2D(mainUIElement_34_, rglyph, offsetX, offsetY + 2, 15);
        }
        else if (unknown_19ce_)
        {
            if (unknown_44_ != unknown_78_)
            {
                unsigned char* staging = (unsigned char*)AllocateVRAMStagingMemory(256 * 96 / 2);
                if (staging != NULL)
                {
                    unsigned char i; // cursed
                    unsigned int vramOffset = textureArena_1e28_->GetImageVRAMOffset();
                    unsigned char fontIndex = fontIndex_19dc_;
                    const FontIndexFile::Glyph* glyph = NULL; //rglyph->indexGlyph;
                    if (glyph != NULL)
                    {
                        unsigned char effects = TextManager::GetInstance()->effects_195b_;
                        if (effects & 0x80)
                        {
                            for (i = 0; i < 4; i++)
                            {
                                short baseX = offsetX;
                                short baseY = offsetY - 116;
                                //BlitGlyphTo4BitPixelBuffer(data_EN_020e7e54[i] + baseX, data_EN_020e7e3c[i] + baseY, 
                                //    glyph, staging, 256, 96, 15, fontIndex);
                            }
                            short baseX = offsetX;
                            short baseY = offsetY - 116;
                            //BlitGlyphTo4BitPixelBuffer(baseX + 1, baseY + 1, glyph, staging,
                            //    256, 96, 15, fontIndex);
                        }
                        else if (effects & 2)
                        {
                            short baseY = offsetY - 116;
                            short baseX = offsetX;
                            //BlitGlyphTo4BitPixelBuffer(baseX + 1, baseY + 1, glyph, staging, 256, 96, 15, fontIndex);
                            //BlitGlyphTo4BitPixelBuffer(baseX, baseY, glyph, staging, 256, 96, 15, fontIndex);
                        }
                        else
                        {
                            short baseX = offsetX;
                            short baseY = offsetY - 116;
                            //BlitGlyphTo4BitPixelBuffer(baseX, baseY, glyph, staging, 256, 96, 15, fontIndex);
                        }
                    }
                    StageMemoryToVRAM(VRAMSubregion_TextureImage, staging, vramOffset, 256 * 96 / 2, true, false);
                    FreeVRAMStagingMemory(staging);
                }
            }
        }
        else if (objUI_38_ != NULL)
        {
            const char* tag = rglyph->GetGlyphTag();
            objUI_38_->DrawText(0, offsetX, offsetY - 116, tag, 15, fontIndex_19dc_);
        }
        else
        {
            rglyph->SetPosition(offsetX, offsetY, 0);
            rglyph->Draw(color_187c_, pViewport, alphaDst);
        }

        //if (rglyph->indexGlyph != NULL)
        //    offsetX += rglyph->indexGlyph->width + 1;
    }

    DrawBlinkingCursor(use2D);
    unknown_40_ = numWords;

    if (!unknown_19ce_)
        return;

    if (textureArena_1e28_ == NULL)
        return;
    
    unsigned int imageVRAMOffsetDiv8 = textureArena_1e28_->textureImageHandle_ << 16;
    GXFIFO_MATRIX_PUSH = 0;
    GXFifoWriteTranslate(MAKEFIX32(0), MAKEFIX32(116), MAKEFIX32(1024));
    GXFifoWriteScale(MAKEFIX32(1), MAKEFIX32(1), MAKEFIX32(1));

    GXFIFO_MATRIX_PUSH = 0;
    GXFifoWriteTranslate(MAKEFIX32(0), MAKEFIX32(128), MAKEFIX32(0));
    GXFifoWriteScale(MAKEFIX32(1), MAKEFIX32(-1), MAKEFIX32(1));

    GXFIFO_MATRIX_PUSH = 0;
    GXFIFO_DIFFUSE_AMBIENT = 0x7fffffff; // both colors white
    GXFIFO_SPECULAR_EMISSION = 0x4210; // specular (16,16,16), emission 0, don't use table
    // size 256x128, texture format 3 (4bpp), color 0 transparent, 
    // transformation mode = texcoord source
    GXFIFO_TEXIMAGE_PARAMS = 0x6e500000 | (imageVRAMOffsetDiv8 >> 16);
    GXFIFO_PALETTE_BASE = data_0210773c >> 4;
    // render both front/back, alpha = 31, id = 0x3e = 62
    GXFIFO_POLYGON_ATTRIBUTES = 0x3e1f00c0;

    GXFifoWriteScale(MAKEFIX32(256), MAKEFIX32(128), MAKEFIX32(1));

    GXFIFO_POLYGON_BEGIN = 1;
    GXFIFO_VERTEX_COLOR = 0x7fff;

    int topYTexcoord = 128;
    float zero = 0.0f;
    topYTexcoord *= zero;
    float topYVertexCoord = 1.0f - zero;

    // top left
    WriteTextureCoords(MAKEFIX32(0), MAKEFIX32(topYTexcoord));
    GXFifoWriteVertex16(MAKEFIX32(0), 4096.0f * topYVertexCoord, MAKEFIX32(0));

    // top right
    WriteTextureCoords(MAKEFIX32(256), MAKEFIX32(topYTexcoord));
    GXFifoWriteVertex16(MAKEFIX32(1), 4096.0f * topYVertexCoord, MAKEFIX32(0));

    // bottom right
    WriteTextureCoords(MAKEFIX32(256), MAKEFIX32(128));
    GXFifoWriteVertex16(MAKEFIX32(1), MAKEFIX32(0), MAKEFIX32(0));

    // bottom left
    WriteTextureCoords(MAKEFIX32(0), MAKEFIX32(128));
    GXFifoWriteVertex16(MAKEFIX32(0), MAKEFIX32(0), MAKEFIX32(0));

    GXFIFO_POLYGON_END = 0;
    GXFIFO_MATRIX_POP = 1;
    GXFIFO_MATRIX_POP = 1;
    GXFIFO_MATRIX_POP = 1;
}

void TextManager::DrawNPCOverheadIcon()
{
    if (unknown_998_ == 0)
        return;
    void* npc = func_0203e1e0(func_0203d484(), npcID_1838_);
    if (npc == NULL || !npcReactionSoundPlaying_19b7_)
        return;
    GameResources* res = GetGameResources();
    void* maybeCamera = func_0200ff18(GameState::GetInstance());
    Vector3fix worldPos = func_02040bf4(npc);
    
    int pixelX, pixelY;
    func_0202e7f4(maybeCamera, &worldPos, &pixelX, &pixelY);
    pixelX -= 12;
    pixelY -= 62;
    SPRSprite* sprite = &res->overheadIcons_2b90_[data_020e87e0[unknown_195c_]];
    fix32_t fixX = MAKEFIX32(pixelX);
    fix32_t fixY = MAKEFIX32(pixelY);
    sprite->position_.x = fixX;
    sprite->position_.y = fixY;
    sprite->position_.z = 0;
    sprite->DrawAnimatedNoRotation(true);
}

void TextManager::CheckAndHandleDialogueOption(unsigned int numTicks)
{
    if (pauseType_9a0_ != 6)
        return;
    if (unknown_19ba_ == 0)
        return;
    dialogueOptions_90_.Update(numTicks);
    if (!dialogueOptions_90_.IsActive())
    {
        dialogueOptions_90_.ShowInstant();
        return;
    }
    bool acceptTouchInput = true;
    bool confirmPressed = (CBool)g_keyManager.TestKeysPressed(KEY_A | KEY_X);
    bool cancelPressed = (CBool)g_keyManager.TestKeysPressed(KEY_B);

    GameState* gs;
    unsigned char* unknownPtr;
    GameResources* res;
    int questionType = questionType_98c_;
    gs = GameState::GetInstance();
    unknownPtr = (unsigned char*)func_0200ff54(gs);
    res = func_0200f9e8(gs);
    if (questionType != 1 && unknown_19d2_)
    {
        if (unknownPtr != NULL)
        {
            if ((unknownPtr[0x244] & 2) || !func_020a453c(unknownPtr))
                confirmPressed |= g_keyManager.TestKeysPressed(KEY_L);
        }
        else
            confirmPressed |= g_keyManager.TestKeysPressed(KEY_L);
    }

    bool unknownCondition = false;
    if (gs->unknown_5cc8_ == 2)
        unknownCondition = true;
    if (!unknownCondition && res != NULL && !func_ov017_021a58e4(res))
    {
        confirmPressed = false;
        cancelPressed = false;
        acceptTouchInput = false;
    }
    if (!unknownCondition && unknown_8c_ != NULL && (((unsigned short*)unknown_8c_)[0x6d] & 0x20))
    {
        confirmPressed = false;
        cancelPressed = false;
        acceptTouchInput = false;
    }

    int selection = -1;
    if (acceptTouchInput)
        selection = dialogueOptions_90_.GetTouchInputSelection();
    if (confirmPressed)
        selection = dialogueOptions_90_.GetSelection();
    else if (cancelPressed)
        selection = -2;
    chosenAnswer_954_ = selection;
    (this->*data_020f079c[questionType])(selection);
}

void TextManager::ProcessYesNoInput(int input)
{
    unsigned short control = glyphIndexList_4c_[unknown_78_];
    bool silentYesNo = (control == ControlWord_YesNo_NotSe);
    bool silentNo = (control == ControlWord_YesNo_NotSe_IIE);

    switch (input)
    {
    case 0: // yes
        ReleaseMainMessageGlyphs();
        if (!silentYesNo)
            func_0205fd8c(data_021086a4, 1, 0);
        SubmitQuestionResponse(ControlWord_Yes, unknown_58_);
        dialogueOptions_90_.Destroy();
        unknown_19cd_ = 1;
        unknown_40_ = 0;
        break;
    case 1: // no
        if (!silentYesNo && !silentNo)
            func_0205fd8c(data_021086a4, 1, 0);
        // fallthrough
    case -2: // cancel (no)
        chosenAnswer_954_ = 1;
        ReleaseMainMessageGlyphs();
        SubmitQuestionResponse(ControlWord_No, unknown_58_);
        dialogueOptions_90_.Destroy();
        unknown_19cd_ = 1;
        unknown_40_ = 0;
        break;
    default:
        break;
    }
}

void TextManager::ProcessUkeYameInput(int input)
{
    switch (input)
    {
    case 0: // accept (uke)
        ReleaseMainMessageGlyphs();
        func_0205fd8c(data_021086a4, 1, 0);
        SubmitQuestionResponse(ControlWord_Uke, unknown_58_);
        dialogueOptions_90_.Destroy();
        unknown_19cd_ = 1;
        unknown_40_ = 0;
        break;
    case 1: // decline (yame)
        func_0205fd8c(data_021086a4, 1, 0);
        // fallthrough
    case -2: // cancel (no/yame)
        chosenAnswer_954_ = 1;
        ReleaseMainMessageGlyphs();
        SubmitQuestionResponse(ControlWord_Yame, unknown_58_);
        dialogueOptions_90_.Destroy();
        unknown_19cd_ = 1;
        unknown_40_ = 0;
        break;
    default:
        break;
    }
}

bool TextManager::IsNextCharacterInteractionControl(const void *input) const
{
    unsigned short word;
    memcpy(&word, input, 2);
    if (word >= 0xff01 && word <= 0xff0d)
        return true;
    return false;
}

void TextManager::InternalProcessPendingMessage()
{
    if (unknown_54_ == NULL || unknown_58_ == NULL || unknown_70_ <= glyphIndexListLength_6c_)
        return;

    while (glyphIndexListLength_6c_ < unknown_70_)
    {
        char* srcCursor = 0;//currentPageMessage_50_ + unknown_7c_;
        unsigned short* dstCursor = glyphIndexList_4c_ + glyphIndexListLength_6c_;

        unsigned short control;
        memcpy(&control, srcCursor, 2);
        if (IsNextCharacterControlAlt(&control))
        {
            *dstCursor = control;
            unknown_7c_ += 2;
            glyphIndexListLength_6c_++;
            int numExtraWords = GetControlWordNumExtraWords(&control);
            memcpy(dstCursor + 1, srcCursor + 2, numExtraWords * 2);
            unknown_7c_ += numExtraWords * 2;
            glyphIndexListLength_6c_ += numExtraWords;
            continue;
        }

        if (speakerDifference_19c2_ == 0)
        {
            unknown_19c4_ = true;
            if (unknown_1946_ <= 0)
                unknown_19c4_ = false;
            if (memcmp(srcCursor, data_EN_020f08dc, 2) == 0)
            {
                if (unknown_1942_ == 0)
                    unknown_19c4_ = false;
                else
                {
                    short widthAlignPadding = 8 - (speakerNameWidth_1944_ & 7);
                    speakerTextBox_930_.width = speakerNameWidth_1944_ + 18 + widthAlignPadding;
                    speakerTextBox_930_.height = 22;
                    speakerDifference_19c2_ = true;
                }
                unknown_19c3_ = true;
            }
        }

        FontIndexFile::Glyph* glyph = GetNextFontGlyph(srcCursor, fontIndex_19dc_);
        int glyphIdx = GetNextFontGlyphIndex(srcCursor, fontIndex_19dc_);
        if (glyph != NULL && glyphIdx >= 0)
        {
            int glyphAllocIdx = 0; //GetGlyphIndex(glyph);
            unknown_7c_ += glyph->tagLength;
            if (glyphAllocIdx < 0)
            {
                unsigned short newAllocIdx = 0;// = LoadNewGlyph(glyphIdx, glyph, fontIndex_19dc_);
                if (speakerDifference_19c2_ == 0)
                    indexBuffer_1882_[unknown_1942_] = newAllocIdx;
                *dstCursor = newAllocIdx;
                glyphIndexListLength_6c_++;
                numGlyphsInUse_9b4_++;
                numGlyphsInUse_9b4_ &= 0x7f;
                break;
            }
            unsigned short allocIdx16 = (unsigned short)glyphAllocIdx;
            if (speakerDifference_19c2_ == 0)
            {
                indexBuffer_1882_[unknown_1942_] = allocIdx16;
                unknown_1942_++;
                unknown_1942_ &= 0x3f;
            }
            *dstCursor = allocIdx16;
            if (glyphRefcounts_17b8_[allocIdx16] < 255)
                glyphRefcounts_17b8_[allocIdx16]++;
        }
        else
        {
            char nextCh = *srcCursor;
            if (speakerDifference_19c2_ == 0 && nextCh == ' ')
            {
                indexBuffer_1882_[unknown_1942_] = ControlWord_Unknown_ff19;
                unknown_1942_++;
                unknown_1942_ &= 0x3f;
            }
            *dstCursor = ControlWord_Unknown_ff19;
            unknown_7c_++;
        }
        glyphIndexListLength_6c_++;
    }

    if (speakerDifference_19c2_ == 0)
    {
        unknown_1942_++;
        unknown_1942_ &= 0x3f;
    }
}

void TextManager::InternalUpdatePendingMessages(unsigned int minTicks)
{
    if (minTicks == 0)
        return;
    unsigned int dt = GameState::GetInstance()->GetTickCount();
    int loopCounter = minTicks;
    if (loopCounter < dt)
        loopCounter = dt;
    while (loopCounter > 0)
    {
        InternalProcessPendingMessage();
        if (loopCounter != 0)
            loopCounter--;
    }
}

void TextManager::ProcessTextContinuation(const char* message)
{
    ReleaseMainMessageGlyphs();
    memset(fullMessage_48_, 0, 0x960);
    char* bufferA = pageScratchBuffer_60_;
    char* bufferB = scratchBuffer_64_;
    SubstituteValueTags(message, bufferA);
    SubstituteUnsupportedCharacters(bufferA, bufferB, fontIndex_19dc_);
    SubstituteConditionals(bufferB, bufferA, fontIndex_19dc_);
    SubstituteNamesAndArticles(bufferA, bufferB, fontIndex_19dc_);
    SubstituteCaps(bufferB, bufferA, fontIndex_19dc_);
    SubstituteControlTags(bufferA, bufferB);
    LoadFirstPage(bufferB, 227);
    pauseType_9a0_ = 5;
}

void CapitalizeSection(char* str, int numChars)
{
    if (str == NULL)
        return;
    for (int i = 0; i < numChars; i++)
    {
        if (*str == 0)
            break;

        int c = *str;
        if (c >= 'a' && c <= 'z')
            c -= ('a' - 'A');
        *str = c;
        str++;
    }
}

CBool DoesTextStartWithVowel(const Noun* noun, const char* text, int fontType)
{
    if (noun != NULL && noun->startsWithVowel_)
        return true;

    if (text == NULL)
        return false;

    FontIndexFile::Glyph* glyph = GetNextFontGlyph(text, fontType);
    if (glyph != NULL)
        return glyph->isVowel;
    else
        return false;
}

CBool DoesTextStartWithFrenchVowel(const Noun* noun, const char* text, int fontType)
{
    if (noun != NULL && !noun->specialVowelBehavior_)
        return noun->startsWithVowel_;

    FontIndexFile::Glyph* glyph = GetNextFontGlyph(text, fontType);
    if (glyph != NULL)
    {
        if (glyph->isVowel)
            return true;
        char ch = *text;
        const char* nextText = text + glyph->tagLength;
        if (ch == 'h')
        {
            FontIndexFile::Glyph* nextGlyph = GetNextFontGlyph(nextText, fontType);
            if (nextGlyph != NULL && nextGlyph->isVowel)
            {
                return !DoesTextStartWithVowel(noun, nextText + nextGlyph->tagLength, fontType);
            }
        }
        else if (ch == 'y')
        {
            return !DoesTextStartWithVowel(noun, nextText, fontType);
        }
    }
    return false;
}

void CapitalizeFirstGlyph(const char *input, char *output, int fontIndex)
{
    if (input == NULL)
        return;

    sprintf(output, input);
    if (*input == 0)
        return;
    FontIndexFile::Glyph* glyph = GetNextFontGlyph(input, fontIndex);
    if (glyph == NULL || !glyph->unk_5_bit_7)
        return;
    CapitalizeSection(output, glyph->tagLength);
}

int GetNextNumberInString(const char* str)
{
    while (*str != 0)
    {
        if (*str >= '0' && *str <= '9')
            return func_020059b0(str);
        str++;
    }
    return 0;
}

void ProcessVALTag(const char* input, char** ppOutput, TextManager* manager, int index)
{
    int lookupIndex = GetNextNumberInString(input);
    
    int value = manager->valueLookup_8b0_[lookupIndex - 1];
    int totalWidth = manager->valueWidths_902_[lookupIndex - 1];
    int alignment = manager->valueAlignments_8f1_[lookupIndex - 1];

    if (totalWidth != 0)
    {
        int padding = totalWidth * 8 - MeasureNumberTextWidth(0, value);
        switch (alignment)
        {
        case 0: // pad on the right?
            *ppOutput += sprintf(*ppOutput, data_EN_020f08df, value, padding);
            break;
        case 1: // pad on the left?
            *ppOutput += sprintf(*ppOutput, data_EN_020f08e8, padding, value);
            break;
        default:
            *ppOutput += sprintf(*ppOutput, data_EN_020f08f1, value);
            break;
        }
    }
    else
    {
        *ppOutput += sprintf(*ppOutput, data_EN_020f08f1, value);
    }
}

typedef void(*PFNProcessVALTag)(const char*, char**, TextManager*, int);
extern const TextProcessingCallback<PFNProcessVALTag> data_020e7e5c[];

void TextManager::SubstituteValueTags(const char *input, char *argOutput)
{
    if (input == NULL || argOutput == NULL)
        return;
    char* output = argOutput;

    while (true)
    {
        if (*input == 0)
            break;
        
        if (*input == '<')
        {
            const char* tagEnd = GetTextTagEnd((char*)input); // don't remove this cast
            if (tagEnd != NULL)
            {
                bool processedTag = false;
                const TextProcessingCallback<PFNProcessVALTag>* candidate;
                const char* tagInterior = input + 1;
                for (candidate = data_020e7e5c; candidate->tag != NULL; candidate++)
                {
                    if (!DoesStringBeginWith(tagInterior, candidate->tag))
                        continue;
                    if (candidate->callback != NULL)
                    {
                        int valueIndex = 0;
                        int tagPrefixLength = func_020d2ff0(candidate->tag);
                        char digit = tagInterior[tagPrefixLength];
                        if (digit >= '1' && digit <= '9')
                            valueIndex = func_020059b0(tagInterior + tagPrefixLength) - 1;
                        candidate->callback(tagInterior, &output, this, valueIndex);
                    }
                    input = tagEnd + 1;
                    processedTag = true;
                    break;
                }

                if (processedTag)
                    continue;
            }
        }

        *output = *input++;
        output++;
    }

    *output = *input;
}

void TextManager::SubstituteUnsupportedCharacters(char* input, char* output, unsigned char fontType)
{
    if (input == NULL || output == NULL)
        return;

    while (true)
    {
        char nextInputChar = *input;
        if (nextInputChar == 0)
            break;

        if (input[0] == '\\' && input[1] == 'n')
        {
            output[0] = input[0];
            output[1] = input[1];
            output += 2;
            input += 2;
            continue;
        }

        FontIndexFile::Glyph* glyph = GetNextFontGlyph(input, fontType);
        if (glyph != NULL)
        {
            int tagLength = glyph->tagLength;
            memcpy(output, input, tagLength);
            input += tagLength;
            output += tagLength;
            continue;
        }

        if (nextInputChar == '<')
        {
            const char* tagEnd = GetTextTagEnd(input);
            if (tagEnd != NULL)
            {
                memcpy(output, input, tagEnd - input + 1);
                CapitalizeSection(output, tagEnd - input + 1);
                int copyLength = tagEnd - input;
                input += copyLength + 1;
                output += copyLength + 1;
                continue;
            }
        }

        if (nextInputChar == ' ' || nextInputChar == '/' || nextInputChar == '\n')
        {
            *output++ = *input++;
            continue;
        }

        memcpy(output, data_EN_020f08f4, 3);
        input++;
        output += 3;
    }

    *output = *input;
}

// Takes a string of form
// .....[match]....[open]....[close]
// and cuts out [open]....[close] in place
// (no square brackets in the actual string)
// Returns a pointer past the end of [match].
// if open == close then only [open] will be cut out
char* RemoveTextBetweenTags(char* input, const char* match, const char* open, const char* close)
{
    char* searchStart = strstr(input, match);
    if (searchStart != NULL)
    {
        char* firstOpen = strstr(searchStart, open);
        if (firstOpen != NULL)
        {
            char* firstClose = strstr(firstOpen, close);
            if (firstClose != NULL)
            {
                input = searchStart + func_020d2ff0(match);
                char* afterClose = firstClose + func_020d2ff0(close);

                char* copyDest = input;
                char* copySource = input;
                while (true)
                {
                    if (copySource == firstOpen)
                        copySource = afterClose;
                    char ch = *copySource;
                    *copyDest = ch;
                    if (ch == 0)
                        break;
                    copyDest++;
                    copySource++;
                }
            }
        }
    }
    return input;
}

struct ConditionProcessor
{
    struct TagWordSet
    {
        char indices[4];
    };

    TagWordSet tagWordSets[4];
    int (*callback)(GameState*, TextManager*, int);
};
typedef char TagWord[12];

extern const TagWord data_020e80cc[];
extern const ConditionProcessor data_020e833c[];

void BuildConditionTag(const ConditionProcessor::TagWordSet& words, char* out)
{
    if (words.indices[0] < 0)
        return;

    char stringBuilder[48] = {0};
    const char* indexPtr = words.indices;
    for (int i = 0; i < 4; i++)
    {
        if (*indexPtr < 0)
            break;
        if (i != 0)
            strcat(stringBuilder, data_020f08f8);
        strcat(stringBuilder, data_020e80cc[*indexPtr]);
        indexPtr++;
    }
    sprintf(out, data_EN_020f08fa, stringBuilder);
}

void TextManager::SubstituteConditionals(char *input, char *output, unsigned char fontType)
{
    GameState* gameState = GameState::GetInstance();
    while (true)
    {
        char nextChar = *input;
        if (nextChar == '\0')
            break;
        
        if (nextChar == '<' && CaseInsensitiveDoesStringBeginWith(input, data_EN_020f08ff) && GetTextTagEnd(input) != NULL)
        {
            char* inputNoSkip = input;
            for (const ConditionProcessor* condition = data_020e833c; condition->callback != NULL; condition++)
            {
                char ifTag[48] = {0};
                BuildConditionTag(condition->tagWordSets[0], ifTag);
                if (CaseInsensitiveDoesStringBeginWith(input, ifTag))
                {
                    int evaluation = condition->callback(gameState, this, fontType);
                    char elseOrSecondTag[48] = {0};
                    char thirdTag[48] = {0};
                    char endifTag[48] = {0};
                    BuildConditionTag(condition->tagWordSets[1], elseOrSecondTag);
                    BuildConditionTag(condition->tagWordSets[2], thirdTag);
                    BuildConditionTag(condition->tagWordSets[3], endifTag);     
                    switch (evaluation)
                    {
                    case 0:
                        // turns <if>A<else>B<endif>blah into <if>Ablah within input,
                        // then input skips past the <if>
                        input = RemoveTextBetweenTags(input, ifTag, elseOrSecondTag, endifTag);
                        break;
                    case 1:
                        if (thirdTag[0] != '\0')
                        {
                            // <if>A<if2>B<if3>C<endif> becomes <if>A<if2>B
                            // and pointer skips to B
                            input = RemoveTextBetweenTags(input, elseOrSecondTag, thirdTag, endifTag);
                        }
                        else
                        {
                            // <if>A<else>B<endif> becomes <if>A<else>B
                            // and pointer skips to B
                            input = RemoveTextBetweenTags(input, elseOrSecondTag, endifTag, endifTag);
                        }
                        break;
                    case 2:
                        // <if1>A<if2>B<if3>C<endif> becomes <if1>A<if2>B<if3>C
                        // and pointer skips to C
                        input = RemoveTextBetweenTags(input, thirdTag, endifTag, endifTag);
                        break;
                    default: // assume <if> is the right one
                        input = RemoveTextBetweenTags(input, ifTag, elseOrSecondTag, endifTag);
                        break;
                    }   
                    break; // out of inner for loop
                }
            }
            if (input != inputNoSkip)
                continue;
        }

        *output = nextChar;
        output++;
        input++;
    }

    *output = '\0';
}

void ConvertHeroTag(const char* input, char** output, TextManager* mgr, int num)
{
    PartyMember* hero = GameState::GetInstance()->GetPartyMemberByIndex(0);
    if (hero == NULL)
        return;
    
    // silly matching hack
    BaseCombatStats* stats = *(BaseCombatStats* volatile*)&hero->baseStats_;
    *output += sprintf(*output, stats->name);
}

void ConvertLeaderTag(const char* input, char** output, TextManager* mgr, int num)
{
    PartyMember* leader = GameState::GetInstance()->GetPartyLeader();
    if (leader == NULL)
        return;
    
    // silly matching hack
    BaseCombatStats* stats = *(BaseCombatStats* volatile*)&leader->baseStats_;
    *output += sprintf(*output, stats->name);
}

void ConvertAddresseeTag(const char* input, char** output, TextManager* mgr, int num)
{
    PartyMember* addressee = GameState::GetInstance()->GetCartridgeProtagonist();
    if (addressee == NULL)
        return;
    
    // silly matching hack
    BaseCombatStats* stats = *(BaseCombatStats* volatile*)&addressee->baseStats_;
    *output += sprintf(*output, stats->name);
}

void ConvertTmapSecTag(const char* input, char** output, TextManager* mgr, int)
{
    int index = GetNextNumberInString(input) - 1;
    char* source = mgr->tmapSecStrings_2ec_[index];
    if (source == NULL)
        return;
    *output += sprintf(*output, source);
}

void ConvertStrTag(const char* input, char** output, TextManager* mgr, int)
{
    int index = GetNextNumberInString(input) - 1;
    char* source = mgr->customStrings_4ac_[index];
    if (source == NULL)
        return;
    *output += sprintf(*output, source);
}

struct NameTagProcessor
{
    const char* tag;
    void (*callback)(const char*, char**, TextManager*, int);
};

extern const NameTagProcessor data_020e7e8c[6];

struct GrammarTagProcessingData
{
    const char* tag;
    // 0 = definitiveness, 1 = article?, 2 = plural?, 3 = case, 
    // 4 = use item data, 5 = use monster data, 6 = use actor data
    // 7 = use target data, 8 = use action data, 9 = use reflex(?) data
    char infoType;
    // e.g. if infoType = 3, specifies which case to use
    char infoValue;
};

extern const GrammarTagProcessingData data_020e7f04[16];

void TextManager::SubstituteNamesAndArticles(char *input, char *argOutput, unsigned char /*fontType*/) 
{
    if (input == NULL || argOutput == NULL)
        return;
    char* output = argOutput;
    while (true)
    {
        char ch = *input;
        if (ch == 0)
            break;

        if (ch == '<')
        {
            char* tagEnd = GetTextTagEnd(input);
            if (tagEnd != NULL)
            {
                bool matchedTag = false;
                char* tagInterior = input + 1;
                for (const NameTagProcessor* candidate = data_020e7e8c; candidate->tag != NULL; candidate++)
                {
                    if (!DoesStringBeginWith(tagInterior, candidate->tag))
                        continue;
                    if (candidate->callback != NULL)
                    {
                        int numeric = 0;
                        int numberOffsetInTag = func_020d2ff0(candidate->tag);
                        if (tagInterior[numberOffsetInTag] >= '1' && tagInterior[numberOffsetInTag] <= '9')
                            numeric = func_020059b0(tagInterior + numberOffsetInTag) - 1;
                        candidate->callback(tagInterior, &output, this, numeric);
                    }
                    input = tagEnd + 1;
                    matchedTag = true;
                    break;
                }

                if (matchedTag)
                    continue;

                int indefinite = -1;
                int article = 0;
                int plural = -1;
                int gcase = -1;
                Noun* noun = NULL;

                GrammarTagProcessingData grammarTags[16];
                COPY_ARRAY(grammarTags, data_020e7f04);

                matchedTag = false;
                const GrammarTagProcessingData* grammarPart = grammarTags;
                for (;; grammarPart++)
                {
                    const char* candidateTag = grammarPart->tag;
                    if (candidateTag == NULL)
                        break;
                    int tagLength = func_020d2ff0(candidateTag);
                    if (memcmp(tagInterior, candidateTag, tagLength) != 0)
                        continue;
                    
                    matchedTag = true;
                    tagInterior += tagLength;
                    int nounIndex = 0;
                    
                    if (grammarPart->infoValue < 0 && *tagInterior >= '1' && *tagInterior <= '9')
                        nounIndex = func_020059b0(tagInterior) - 1;
                    switch (grammarPart->infoType)
                    {
                    case 0:
                        indefinite = grammarPart->infoValue;
                        break;
                    case 1:
                        article = grammarPart->infoValue;
                        break;
                    case 2:
                        plural = grammarPart->infoValue;
                        break;
                    case 3:
                        gcase = grammarPart->infoValue;
                        break;
                    case 4:
                        noun = items_18_[nounIndex];
                        break;
                    case 5:
                        noun = monsters_20_[nounIndex];
                        break;
                    case 6:
                        noun = actors_0_[nounIndex];
                        break;
                    case 7:
                        noun = targets_10_[nounIndex];
                        break;
                    case 8:
                        noun = actions_8_[nounIndex];
                        break;
                    case 9:
                        noun = reflex_2c_;
                        break;
                    }
                }

                if (noun != NULL)
                    output = AddArticleAndDeclineNoun(&output, noun, indefinite, article, plural, gcase);

                if (matchedTag)
                {
                    input = tagEnd + 1;
                    continue;
                }
            }
        }
        else if (ch == '[')
        {
            if (memcmp(input, data_EN_020f0904, 4) == 0) // [WPN
            {
                input += 4;
                PartyMember* member = (PartyMember*)GameState::GetInstance()->GetObject100(partyMemberIndex_1880_);
                if (member != NULL)
                {
                    intptr_t intptr_foo = (intptr_t)member->partyMemberStats_ + 0x294;
                    struct Foo { 
                        char unk_0[4];
                        const char* weaponName;
                        unsigned int thing_we_care_about : 4;
                        unsigned int other_shit : 28;
                        char unk_c[0xc];
                        short other_thing_we_care_about;
                    } *pFoo = (Foo*)intptr_foo;
                    if (pFoo != NULL && pFoo->other_thing_we_care_about > 0 && pFoo->thing_we_care_about == 0)
                    {
                        output += sprintf(output, pFoo->weaponName);
                    }
                }
            }
            else if (memcmp(input, data_EN_020f0909, 6) == 0) // [ACTER= [sic]
            {
                input += 6;
                output += sprintf(output, actorBuffer_3ac_);
            }
            else
            {
                input++;
                *output = ch;
                output++;
                continue;
            }
            
            while (*input != ']' && *input != 0)
                input++;

            if (*input == 0)
            {
                output += sprintf(output, data_EN_020f0910);
                break;
            }
            else
            {
                input++;
                continue;
            }

        }

        *output = *input;
        output++;
        input++;
    }
    *output = 0;
}

void TextManager::SubstituteCaps(char *input, char *output, unsigned char fontType)
{
    while (true)
    {
        if (*input == 0)
            break;

        if (*input == '<')
        {
            const char* tagEnd = GetTextTagEnd(input);
            if (tagEnd != NULL && memcmp(input + 1, data_020f0916, 4) == 0)
            {
                input = (char*)tagEnd + 1;
                FontIndexFile::Glyph* glyph = GetNextFontGlyph(input, fontType);
                if (glyph != NULL && glyph->unk_5_bit_7)
                {
                    int tagLength = glyph->tagLength;
                    memcpy(output, input, tagLength);
                    CapitalizeSection(output, tagLength);
                    input += tagLength;
                    output += tagLength;
                }

                continue;
            }
        }

        *output = *input;
        output++;
        input++;
    }

    *output = 0;
}

int ReadNumbersInTag(const char* text, int* output, int readCount)
{
    for (int i = 0; i < readCount; i++)
    {
        // if this sees anything that isn't a number the loop just ends without
        // doing anything else
        if (*text != 0 && ((*text >= '0' && *text <= '9') || *text == '-'))
        {
            output[i] = func_020059b0(text);
            while (true)
            {
                if (*text == 0)
                    break;
                if (*text == ',' || *text == '>')
                {
                    text++;
                    break;
                }
                text++;
            }
        }
    }
    return 0;
}

bool TextManager::IsWordInteractionControl(unsigned short word) const
{
    if (word >= ControlWord_End && word <= ControlWord_Page)
        return true;
    return false;
}

bool TextManager::IsWordControl(unsigned short word) const
{
    if ((word & 0xff00) == 0xff00)
        return true;
    return false;
}

int TextManager::GetControlWordNumExtraWords(unsigned short word) const
{
    int numExtra = 0;
    if (!IsWordControl(word))
        return numExtra;

    switch (word)
    {
    case ControlWord_X:
    case ControlWord_Y:
    case ControlWord_W:
    case ControlWord_H:
        numExtra = 1;
        break;
    case ControlWord_XY:
    case ControlWord_WH:
        numExtra = 2;
        break;
    }
    return numExtra;
}

bool TextManager::IsWordControlOrJump(unsigned short word) const
{
    if (word >= ControlWord_End && word <= ControlWord_LineBreak)
        return true;
    if (IsControlWordJump(word))
        return true;
    return false;
}

static inline void CopyControlWord(char* buffer, unsigned short word)
{
    memcpy(buffer, &word, 2);
}

static inline bool TestShiftJIS(char* buf, int target)
{
    return ((unsigned char)buf[0] == (target & 0xff)) && (buf[1] == ((target >> 8) & 0xff));
}

void TextManager::SubstituteJpnTags(char* input, char* output)
{
    unsigned short indexedControl;
    if (input == NULL || output == NULL)
        return;
    char* readCursor = input;
    readCursor = HandleImmediateTags(readCursor);
    bool isHostMale = true;
    bool isMale = true;
    bool isSinglePlayer = true;
    bool isSupportingNPCPresent = true;
    bool furiganaOpen = false;
    bool furiganaActive = false;
    unsigned short voiceVolumeIndex = 0;
    while (*readCursor != 0)
    {
        char nextCh = *readCursor;
        if ((nextCh == '\\' && readCursor[1] == 'n') || (nextCh == '\r' && readCursor[1] == '\n'))
        {
            CopyControlWord(output, ControlWord_LineBreak);
            readCursor += 2;
            output += 2;
            continue;
        }
        if (nextCh == '\n')
        {
            CopyControlWord(output, ControlWord_LineBreak);
            readCursor++;
            output += 2;
            continue;
        }
        if ((unsigned char)nextCh == 0x81 && readCursor[1] == 0x40)
        {
            CopyControlWord(output, ControlWord_FullSpace);
            readCursor += 2;
            output += 2;
            continue;
        }
        if (nextCh == ' ')
        {
            CopyControlWord(output, ControlWord_HalfSpace);
            readCursor += 1;
            output += 2;
            continue;
        }
        if (nextCh == '[' && !furiganaOpen && !furiganaActive)
        {
            CopyControlWord(output, ControlWord_OpenFurigana);
            readCursor++;
            output += 2;
            furiganaOpen = true;
            continue;
        }
        if (nextCh == '/' && furiganaOpen && !furiganaActive)
        {
            CopyControlWord(output, ControlWord_ActivateFurigana);
            readCursor++;
            output += 2;
            furiganaActive = true;
            continue;
        }
        if (nextCh == ']' && furiganaOpen && furiganaActive)
        {
            CopyControlWord(output, ControlWord_CloseFurigana);
            readCursor++;
            furiganaOpen = false;
            furiganaActive = false;
            output += 2;
            continue;
        }
        if (nextCh == '<')
        {
            const char* skippedTags[6];
            COPY_ARRAY(skippedTags, data_020e8874);
            for (const char** pTag = skippedTags; *pTag != NULL; pTag++)
            {
                if (DoesStringBeginWith(readCursor, *pTag))
                {
                    while (*readCursor != '>')
                        readCursor++;
                    readCursor++;
                    break;
                }
            }

            if (CaseInsensitiveDoesStringBeginWith(readCursor, data_020f085d))
            {
                int skipLength = 8;
                pageTValue_1960_ = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_PageT);
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (CaseInsensitiveDoesStringBeginWith(readCursor, data_020f0866))
            {
                CopyControlWord(output, ControlWord_Page);
                readCursor += 6;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f086d))
            {
                int skipLength = 6;
                autoValue_195e_ = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_Auto);
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0874))
            {
                CopyControlWord(output, ControlWord_Add);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f087a))
            {
                int skipLength = 6;
                int time = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                if (time < 0)
                    time = 0;
                RecordWaitTimeValue(time, waitTimeQueueIndex_19ad_);
                waitTimeQueueIndex_19ad_++;
                CopyControlWord(output, ControlWord_Time);
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0881))
            {
                CopyControlWord(output, ControlWord_PadWait);
                readCursor += 10;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f088c))
            {
                int skipLength = 7;
                int time = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                if (time < 0)
                    time = 0;
                RecordWaitTimeValue(time, waitTimeQueueIndex_19ad_);
                waitTimeQueueIndex_19ad_++;
                CopyControlWord(output, ControlWord_PadT);
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0894))
            {
                CopyControlWord(output, ControlWord_PadWaitNoCursor);
                readCursor += 16;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08a5))
            {
                CopyControlWord(output, ControlWord_WinOn);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08ae))
            {
                CopyControlWord(output, ControlWord_WinOff);
                readCursor += 9;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08b8))
            {
                CopyControlWord(output, ControlWord_CenOn);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08c1))
            {
                CopyControlWord(output, ControlWord_CenOff);
                readCursor += 9;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08cb))
            {
                int skipLength = 13;
                recoveryParam_19c6_ = func_020059b0(readCursor + skipLength) != 0;
                bool earlyEnd = false;
                while (readCursor[skipLength] != ',')
                {
                    if (readCursor[skipLength] == '>')
                    {
                        earlyEnd = true;
                        break;
                    }
                    skipLength++;
                }
                skipLength++;
                if (earlyEnd)
                {
                    readCursor += skipLength + 1;
                    continue;
                }
                recoveryParam_19c7_ = func_020059b0(readCursor + skipLength) != 0;
                while (readCursor[skipLength] != ',')
                {
                    if (readCursor[skipLength] == '>')
                    {
                        earlyEnd = true;
                        break;
                    }
                    skipLength++;
                }
                skipLength++;
                if (earlyEnd)
                {
                    readCursor += skipLength + 1;
                    continue;
                }
                recoveryAmount_187e_ = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_AllRecover);
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08d9))
            {
                int skipLength = 4;
                char param1 = func_020059b0(readCursor + skipLength);
                bool earlyEnd = false;
                while (readCursor[skipLength] != ',')
                {
                    if (readCursor[skipLength] == '>')
                    {
                        earlyEnd = true;
                        break;
                    }
                    skipLength++;
                }
                skipLength++;
                if (earlyEnd)
                {
                    readCursor += skipLength + 1;
                    continue;
                }
                char param2 = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_ST);
                readCursor += skipLength + 1;
                output += 2;
                tagSTArray1_194e_[tagSTArrayIndex_1956_] = param1;
                tagSTArray2_1952_[tagSTArrayIndex_1956_] = param2;
                tagSTArrayIndex_1956_++;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08de))
            {
                int skipLength = 3;
                short xParam = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_X);
                readCursor += skipLength + 1;
                output += 2;
                memcpy(output, &xParam, 2);
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08e2))
            {
                int skipLength = 3;
                short yParam = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_Y);
                readCursor += skipLength + 1;
                output += 2;
                memcpy(output, &yParam, 2);
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08e6))
            {
                short xParam = 0, yParam = 0;
                int skipLength = 4;
                xParam = func_020059b0(readCursor + skipLength);
                bool earlyEnd = false;
                while (readCursor[skipLength] != ',')
                {
                    if (readCursor[skipLength] == '>')
                    {
                        earlyEnd = true;
                        break;
                    }
                    skipLength++;
                }
                skipLength++;
                if (earlyEnd)
                {
                    readCursor += skipLength + 1;
                    continue;
                }
                yParam = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_XY);
                readCursor += skipLength + 1;
                output += 2;
                memcpy(output, &xParam, 2);
                output += 2;
                memcpy(output, &yParam, 2);
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08eb))
            {
                int skipLength = 3;
                short wParam = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_W);
                readCursor += skipLength + 1;
                output += 2;
                memcpy(output, &wParam, 2);
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08ef))
            {
                int skipLength = 3;
                short hParam = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_H);
                readCursor += skipLength + 1;
                output += 2;
                memcpy(output, &hParam, 2);
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08f3))
            {
                short wParam = 0, hParam = 0;
                int skipLength = 4;
                wParam = func_020059b0(readCursor + skipLength);
                bool earlyEnd = false;
                while (readCursor[skipLength] != ',')
                {
                    if (readCursor[skipLength] == '>')
                    {
                        earlyEnd = true;
                        break;
                    }
                    skipLength++;
                }
                skipLength++;
                if (earlyEnd)
                {
                    readCursor += skipLength + 1;
                    continue;
                }
                hParam = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_WH);
                readCursor += skipLength + 1;
                output += 2;
                memcpy(output, &wParam, 2);
                output += 2;
                memcpy(output, &hParam, 2);
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f08f8))
            {
                CopyControlWord(output, ControlWord_YesNo);
                readCursor += 7;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0900))
            {
                CopyControlWord(output, ControlWord_NoYes);
                readCursor += 7;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0908))
            {
                CopyControlWord(output, ControlWord_YesNo_NotSe);
                readCursor += 11;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0916))
            {
                CopyControlWord(output, ControlWord_YesNo_NotSe_IIE);
                readCursor += 15;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0928))
            {
                CopyControlWord(output, ControlWord_UkeYame);
                readCursor += 9;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0932))
            {
                int skipLength = 14;
                int voiceVolumeArg = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                voiceVolumeLookup_194a_[voiceVolumeIndex] = voiceVolumeArg;
                CopyControlWord(output, voiceVolumeIndex + ControlWord_VoiceVolumeBase);
                voiceVolumeIndex++;
                voiceVolumeIndex &= 3;
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0941))
            {
                indexedControl = ControlWord_SelBase;
                char selIndex = readCursor[5] - '0';
                indexedControl += selIndex;
                CopyControlWord(output, indexedControl);
                readCursor += 7;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0947))
            {
                indexedControl = ControlWord_LBBase;
                unsigned short labelIndex = readCursor[4] - 0x40;
                indexedControl += labelIndex;
                CopyControlWord(output, indexedControl);
                readCursor += 6;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f094c))
            {
                indexedControl = ControlWord_JPBase;
                unsigned short labelIndex = readCursor[4] - 0x40;
                indexedControl += labelIndex;
                CopyControlWord(output, indexedControl);
                readCursor += 6;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0951))
            {
                // from lua scripting know this is checking single-player
                // vs multiplayer, not sure what exactly it's calculating to check this
                GameState* gs = GameState::GetInstance();
                int maybeLeaderIndex = func_0200ff04(gs);
                // I guess one of these is all party members, one is party members
                // controlled by the player?
                int maybePartyMemberIDs[4];
                PartyMember* maybePartyMembers[4];
                unsigned int counterA = 0;
                unsigned int counterB = 0;
                func_02010690(gs, maybeLeaderIndex, maybePartyMemberIDs, &counterA);
                func_020106ec(gs, maybePartyMembers, &counterB);
                readCursor += 7;
                if (counterA == counterB)
                {
                    isSinglePlayer = true;
                }
                else
                {
                    isSinglePlayer = false;
                    AdvanceTextCursorTo(&readCursor, data_020f0959, 9);
                }
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0959))
            {
                if (!isSinglePlayer)
                    readCursor += 9;
                else
                    AdvanceTextCursorTo(&readCursor, data_020f0963, 8);
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0963))
            {
                readCursor += 8;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f096c))
            {
                GameState* gs = GameState::GetInstance();
                Object3D* leader = gs->GetObject100(func_0200ff0c(gs));
                readCursor += 10;
                if (leader == NULL)
                    continue;
                
                MaybeCustomizationData* custom = func_020541fc(leader);
                if (custom->gender == 0)
                    isMale = true;
                else
                {
                    isMale = false;
                    AdvanceTextCursorTo(&readCursor, data_020f0977, 12);
                }
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0977))
            {
                if (!isMale)
                    readCursor += 12;
                else
                    AdvanceTextCursorTo(&readCursor, data_020f0984, 11);
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0984))
            {
                readCursor += 11;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0990))
            {
                Object3D* host = GameState::GetInstance()->GetObject100(0);
                readCursor += 15;
                if (host == NULL)
                    continue;
                MaybeCustomizationData* custom = func_020541fc(host);
                if (custom->gender == 0)
                    isHostMale = true;
                else
                {
                    isHostMale = false;
                    AdvanceTextCursorTo(&readCursor, data_020f09a0, 17);
                }
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f09a0))
            {
                if (!isHostMale)
                    readCursor += 17;
                else
                    AdvanceTextCursorTo(&readCursor, data_020f09b2, 16);
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f09b2))
            {
                readCursor += 16;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f09c3))
            {
                // from testing IF_SNPC is something like 'supporting NPC', 
                // it's true when you have an NPC companion (multiplayer companions
                // don't count, not sure about Ivor). So like opposite of international IF_SOLO
                unsigned char* partyInfo = func_02010684(GameState::GetInstance());
                readCursor += 9;
                if (partyInfo[0xf7c] > 1)
                    isSupportingNPCPresent = true;
                else
                {
                    isSupportingNPCPresent = false;
                    AdvanceTextCursorTo(&readCursor, data_020f09cd, 11);
                }
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f09cd))
            {
                if (!isSupportingNPCPresent)
                    readCursor += 11;
                else
                    AdvanceTextCursorTo(&readCursor, data_020f09d9, 10);
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f09d9))
            {
                readCursor += 10;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f09e4))
            {
                int skipLength = 6;
                float angle = func_020054f0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_Turn);
                readCursor += skipLength + 1;
                output += 2;
                turnAngle_1840_ = angle * 4096.0f;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f09eb))
            {
                CopyControlWord(output, ControlWord_QuestSE);
                readCursor += 10;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f09f6))
            {
                int skipLength = 4;
                int meIndex = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, meIndex + ControlWord_MEBase);
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f09fb))
            {
                int skipLength = 4;
                int seLookupIndex = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                unsigned short control = ControlWord_SEBase;
                unsigned short i = 0;
                short lookupTable[2];
                COPY_ARRAY(lookupTable, data_020e87dc.seIndices);
                for (; lookupTable[i] >= 0; i++)
                {
                    if (seLookupIndex == lookupTable[i])
                    {
                        control += i;
                        break;
                    }
                }
                CopyControlWord(output, control);
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a00))
            {
                int skipLength = 7;
                short questID = func_020059b0(readCursor + skipLength);
                questIndex_1948_ = func_02098210(func_020969bc(), questID);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                CopyControlWord(output, ControlWord_Quest);
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a08))
            {
                CopyControlWord(output, ControlWord_QuestHan);
                readCursor += 11;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a14))
            {
                CopyControlWord(output, ControlWord_QuestFailed);
                readCursor += 14;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a23))
            {
                CopyControlWord(output, ControlWord_SlashQuest);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a2c))
            {
                CopyControlWord(output, ControlWord_NTurn);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a35))
            {
                CopyControlWord(output, ControlWord_EndRTurn);
                readCursor += 12;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a42))
            {
                CopyControlWord(output, ControlWord_RTurn);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a4b))
            {
                CopyControlWord(output, ControlWord_TurnP);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a54))
            {
                CopyControlWord(output, ControlWord_Exclamation);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a5a))
            {
                CopyControlWord(output, ControlWord_Question);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a60))
            {
                CopyControlWord(output, ControlWord_Yes);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a66))
            {
                CopyControlWord(output, ControlWord_No);
                readCursor += 4;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a6b))
            {
                CopyControlWord(output, ControlWord_Uke);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a71))
            {
                CopyControlWord(output, ControlWord_Yame);
                readCursor += 6;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a78))
            {
                CopyControlWord(output, ControlWord_End);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a7e))
            {
                CopyControlWord(output, ControlWord_Close);
                readCursor += 7;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a86))
            {
                CopyControlWord(output, ControlWord_Shake);
                readCursor += 7;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a8e))
            {
                // can't match this format just yet, need to use an actual string literal
                char nwString[3];
                COPY_ARRAY(nwString, data_020e87dc.nwText);
                unsigned short nwCharSJIS;
                memcpy(&nwCharSJIS, nwString, 2);
                CopyControlWord(output, nwCharSJIS);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0a97))
            {
                char swString[3];
                COPY_ARRAY(swString, data_020e87dc.swText);
                unsigned short swCharSJIS;
                memcpy(&swCharSJIS, swString, 2);
                CopyControlWord(output, swCharSJIS);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0aa0))
            {
                char neString[3];
                COPY_ARRAY(neString, data_020e87dc.neText);
                unsigned short neCharSJIS;
                memcpy(&neCharSJIS, neString, 2);
                CopyControlWord(output, neCharSJIS);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, data_020f0aa9))
            {
                char seString[3];
                COPY_ARRAY(seString, data_020e87dc.seText);
                unsigned short seCharSJIS;
                memcpy(&seCharSJIS, seString, 2);
                CopyControlWord(output, seCharSJIS);
                readCursor += 8;
                output += 2;
                continue;
            }
        }
        if (*readCursor >= 'A' && *readCursor <= 'Z')
        {
            char letterIndex = *readCursor - 'A';
            memcpy(output, data_020f0ab2, 2);
            output[1] += letterIndex;
            output += 2;
            readCursor++;
            continue;
        }
        if (*readCursor >= 'a' && *readCursor <= 'z')
        {
            char letterIndex = *readCursor - 'a';
            memcpy(output, data_020f0ab5, 2);
            output[1] += letterIndex;
            output += 2;
            readCursor++;
            continue;
        }
        if (*readCursor >= '0' && *readCursor <= '9')
        {
            char number = *readCursor - '0';
            memcpy(output, data_020f0ab8, 2);
            output[1] += number;
            output += 2;
            readCursor++;
            continue;
        }

        bool foundSpecialCharacter = false;
        int specialCharIdx = 0;
        char specialCharLookup[14];
        COPY_ARRAY(specialCharLookup, data_020e883c);
        char replacementLookup[25];
        COPY_ARRAY(replacementLookup, data_020e888c);
        for (; specialCharLookup[specialCharIdx] != 'a'; specialCharIdx++)
        {
            if (*readCursor == specialCharLookup[specialCharIdx])
            {
                memcpy(output, &replacementLookup[specialCharIdx * 2], 2);
                output += 2;
                readCursor++;
                foundSpecialCharacter = true;
                break;
            }
        }
        if (foundSpecialCharacter)
            continue;

        specialCharIdx = 0;
        char skippedCharLookup[21];
        COPY_ARRAY(skippedCharLookup, data_020e885e);
        for (; skippedCharLookup[specialCharIdx] != 'a'; specialCharIdx++)
        {
            if (*readCursor == skippedCharLookup[specialCharIdx])
            {
                readCursor++;
                foundSpecialCharacter = true;
                break;
            }
        }
        if (foundSpecialCharacter)
            continue;

        *output = *readCursor;
        readCursor++;
        output[1] = *readCursor;
        readCursor++;
        output += 2;
    }
    indexedControl = ControlWord_End;
    memcpy(output, &indexedControl, 2);
    output[2] = 0;
}

char* TextManager::HandleImmediateTags(char* input)
{
    bool moreTagsToGo = true;
    npcTurnInProgress_19b6_ = true;
    PartyMember* leader = GameState::GetInstance()->GetPartyLeader();
    void* maybeNPC = func_0203e1e0(func_0203d484(), npcID_1838_);
    if (leader != NULL && maybeNPC != NULL)
    {
        Vector3fix playerPos = leader->position_;
        Vector3fix npcPos = func_02040bf4(maybeNPC);
        
        npcAngleToUse_1844_ = fix32ReduceAngle0To2Pi(
            fix32_Atan2(playerPos.x - npcPos.x, playerPos.z - npcPos.z)
        );
        npcTurnInProgress_19b6_ = true;
    }
    npcReactionSoundTimer_1959_ = 0;
    npcReactionSoundPlaying_19b7_ = false;
    while (moreTagsToGo)
    {
        if (DoesStringBeginWith(input, data_020f0a2c)) // <N_TURN>
        {
            npcAngleToUse_1844_ = npcPriorRotation_183c_;
            npcTurnInProgress_19b6_ = false;
            input += 8;
            continue;
        }

        if (DoesStringBeginWith(input, data_020f0a54)) // <EXC>
        {
            npcReactionSoundTimer_1959_ = 60;
            npcReactionSoundPlaying_19b7_ = true;
            unknown_195c_ = 0;
            input += 5;
            func_0205fd8c(data_021086a4, 6, 0);
            continue;
        }

        if (DoesStringBeginWith(input, data_020f0a5a)) // <QES>
        {
            npcReactionSoundTimer_1959_ = 60;
            npcReactionSoundPlaying_19b7_ = true;
            unknown_195c_ = 1;
            input += 5;
            func_0205fd8c(data_021086a4, 28, 0);
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, data_020f0abb)) // <RECT=
        {
            bool outOfTagParameters = false;
            
            int argReadOffset = 6;
            int totalTagLength = 6;
            
            while (input[totalTagLength] != '>')
            {
                if (input[totalTagLength] == 0)
                    return input + totalTagLength;
                totalTagLength++;
            }

            int rectX = func_020059b0(input + argReadOffset);
            while (input[argReadOffset] != ',')
            {
                if (input[argReadOffset] == '>')
                {
                    input += argReadOffset + 1;
                    outOfTagParameters = true;
                    break;
                }
                argReadOffset++;
            }
            if (outOfTagParameters)
                return input;

            argReadOffset++; // skip over the comma
            int rectY = func_020059b0(input + argReadOffset);
            while (input[argReadOffset] != ',')
            {
                if (input[argReadOffset] == '>')
                {
                    input += argReadOffset + 1;
                    outOfTagParameters = true;
                    break;
                }
                argReadOffset++;
            }
            if (outOfTagParameters)
                return input;

            argReadOffset++; // skip over the comma
            int rectWidth = func_020059b0(input + argReadOffset);
            while (input[argReadOffset] != ',')
            {
                if (input[argReadOffset] == '>')
                {
                    input += argReadOffset + 1;
                    outOfTagParameters = true;
                    break;
                }
                argReadOffset++;
            }
            if (outOfTagParameters)
                return input;

            argReadOffset++; // skip over the comma
            int rectHeight = func_020059b0(input + argReadOffset);

            if (rectX < 0)
                rectX = 0;
            if (rectX > 256)
                rectX = 256;
            if (rectY < 0)
                rectY = 0;
            if (rectY > 192)
                rectY = 192;
            
            if (rectWidth < 0)
                rectWidth = 256 - rectX;
            if (rectWidth > 256)
                rectWidth = 256 - rectX;
            if (rectHeight < 0)
                rectHeight = 192 - rectY;
            if (rectHeight > 192)
                rectHeight = 192 - rectY;

            ConfigureMainTextBox(rectX, rectY, rectWidth, rectHeight);
            input += totalTagLength + 1;
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, data_020f0ac2)) // <WIN>
        {
            showWindow_19b1_ = 0;
            input += 5;
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, data_020f0ac8)) // <CEN>
        {
            cenTag_19b8_ = 1;
            input += 5;
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, data_020f0ace)) // <GYOU=
        {
            int tagLength = 6;
            int argument = func_020059b0(input + 6);
            while (input[tagLength] != '>')
            {
                if (input[tagLength] == 0)
                    return input + tagLength;
                tagLength++;
            }
            if (argument < 1)
                argument = 1;
            gyouParameter_9a4_ = argument;
            input += tagLength + 1;
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, data_020f0ad5)) // <MOJI=
        {
            int argReadOffset = 6;
            int totalTagLength = 6;
            while (input[totalTagLength] != '>')
            {
                if (input[totalTagLength] == 0)
                    return input + totalTagLength;
                totalTagLength++;
            }

            int arg1 = func_020059b0(input + argReadOffset);
            if (arg1 <= 0)
                arg1 = 12;
            while (input[argReadOffset] != ',')
            {
                if (input[argReadOffset] == '>')
                {
                    input += argReadOffset + 1;
                    break;
                }
                argReadOffset++;
            }

            argReadOffset++;
            int arg2 = func_020059b0(input + argReadOffset);
            if (arg2 <= 0)
                arg2 = 16;

            mojiArg1_1860_ = arg1;
            mojiArg2_1864_ = arg2;
            input += totalTagLength + 1;
            continue;
        }
        
        if (CaseInsensitiveDoesStringBeginWith(input, data_020f0adc)) // <COLOR=
        {
            int argReadOffset = 7;
            int totalTagLength = 7;
            while (input[totalTagLength] != '>')
            {
                if (input[totalTagLength] == 0)
                    return input + totalTagLength;
                totalTagLength++;
            }

            bool outOfTagParameters = false;
            char jpnColorName[3] = {0};
            char jpnColorNameIdx = 0;
            memcpy(jpnColorName, input + argReadOffset, 2);

            for (; data_020e88a5[jpnColorNameIdx][0] != 0; jpnColorNameIdx++)
            {
                if (memcmp(jpnColorName, data_020e88a5[jpnColorNameIdx], 2) != 0)
                    continue;
                color_187c_ = data_020e884a[jpnColorNameIdx];
                input += totalTagLength + 1;
                outOfTagParameters = true;
                break;
            }

            if (outOfTagParameters)
                continue;
            
            int argRed = func_020059b0(input + argReadOffset);
            if (argRed < 0)
                argRed = 255;
            if (argRed > 255)
                argRed = 255;

            while (input[argReadOffset] != ',')
            {
                if (input[argReadOffset] == '>')
                {
                    input += argReadOffset + 1;
                    outOfTagParameters = true;
                    break;
                }
                argReadOffset++;
            }

            if (outOfTagParameters)
                continue;
            argReadOffset++;
            int argGreen = func_020059b0(input + argReadOffset);
            if (argGreen < 0)
                argGreen = 255;
            if (argGreen > 255)
                argGreen = 255;

            while (input[argReadOffset] != ',')
            {
                if (input[argReadOffset] == '>')
                {
                    input += argReadOffset + 1;
                    outOfTagParameters = true;
                    break;
                }
                argReadOffset++;
            }

            if (outOfTagParameters)
                continue;
            argReadOffset++;
            int argBlue = func_020059b0(input + argReadOffset);
            if (argBlue < 0)
                argBlue = 255;
            if (argBlue > 255)
                argBlue = 255;
            color_187c_ = (argRed >> 3) | ((argGreen >> 3) << 5) | ((argBlue >> 3) << 10);
            input += totalTagLength + 1;
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, data_020f0ae4)) // <SKIP>
        {
            skipTag_19bb_ = false;
            input += 6;
            continue;
        }

        moreTagsToGo = false;
    }
    return input;
}

void TextManager::LoadFirstPage(const char* inFullMsg, int boxWidth)
{
    if (inFullMsg == NULL)
        return;
    char* copyDest = 0;//fullMessage_48_;
    length_68_ = func_020d2ff0(inFullMsg);
    memcpy(copyDest, inFullMsg, length_68_);
    //unknown_54_ = unknown_58_ = fullMessage_48_;
    memset(glyphIndexList_4c_, 0, 0x280);
    memset(currentPageMessage_50_, 0, 0x280);
    CopyPage();
    //CalculateNewlines(true, currentPageMessage_50_, pageScratchBuffer_60_, boxWidth, 0, true, 1);
    int finalCopyLength = func_020d2ff0(pageScratchBuffer_60_);
    memcpy(currentPageMessage_50_, pageScratchBuffer_60_, finalCopyLength);
}

void TextManager::AdvanceTextCursorTo(char** cursor, const char* target, unsigned int targetLength) const
{
    if (cursor == NULL || target == NULL)
        return;
    char* shifted = *cursor;
    while (*shifted != 0)
    {
        if (memcmp(shifted, target, targetLength) == 0)
            break;
        shifted++;
    }
    *cursor = shifted;
}

void TextManager::CopyPage()
{
    glyphIndexListLength_6c_ = 0;
    unknown_70_ = 0;
    unknown_74_ = 0;
    unknown_78_ = 0;
    unsigned short* source = unknown_54_;
    unsigned short* dest = currentPageMessage_50_;

    bool foundNormalGlyph = false;
    while (source != NULL) // probably was intended to be (*source != 0)
    {
        *dest = *source;
        dest++;
        unknown_70_++;
        if (length_68_ < source - fullMessage_48_)
        {
            unknown_998_ = 0;
            break;
        }

        if (IsWordControl(*source))
        {
            if (*source == ControlWord_FullSpace || *source == ControlWord_HalfSpace)
                foundNormalGlyph = true;

            if (IsWordInteractionControl(*source))
            {
                if (!foundNormalGlyph)
                {
                    unknown_70_--;
                    source++;
                    unknown_54_ = source;
                    dest--;
                    continue;
                }
                unknown_58_ = source;
                break;
            }
            if (IsControlWordJump(*source))
            {
                unsigned short jumpIdx = GetJumpControlIndex(*source) + 0xffd0;
                source = (unsigned short*)FindControlCharacter(jumpIdx, fullMessage_48_);
                if (source == NULL)
                {
                    unsigned char old = unknown_19cc_;
                    Cleanup();
                    ResetTextBGLayers();
                    unknown_19cc_ = old;
                    break;
                }
            }
        }
        else
            foundNormalGlyph = true;
        source++;
    }
    ComputeSpeaker();
}

unsigned short* TextManager::FindControlCharacter(unsigned short control, unsigned short* input) const
{
    if (input == NULL)
        return NULL;
    if (!IsWordControl(control))
        return NULL;
    
    unsigned int bytesSearched = 0;
    while (input != NULL)
    {
        if (*input == control)
            return input;

        bytesSearched++;
        input++;
        if (length_68_ < bytesSearched)
            break;
    }
    return NULL;
}

void TextManager::ComputeSpeaker()
{
    int speakerLength = 0;
    mainMessageStartOffset_84_ = 0;
    glyphIndexListMainMessageStart_88_ = 0;
    speakerNameWidth_1944_ = 0;
    unknown_1942_ = 0;
    unknown_1946_ = 0;

    unsigned char backupNewSpeaker = speakerDifference_19c2_;
    CBool newSpeaker = true;

    int numCharsAtStart = 0;
    char speakerBuffer[64] = {0};

    char* speakerPtr;
    char* textPtr = 0;//currentPageMessage_50_;
    char* speakerStart = strstr(textPtr, data_EN_020f08dc);
    char* noSpeakerStart = strstr(textPtr, data_EN_020f0979);
    char* altNoSpeakerStart = strstr(textPtr, data_EN_020f097c);

    unsigned char spaceSize = GetFontSpaceSize(fontIndex_19dc_);
    if (speakerStart != NULL)
    {
        while (true)
        {
            if (textPtr == speakerStart)
                break;
            unsigned short control;
            memcpy(&control, textPtr, 2);
            numCharsAtStart++;
            if ((control & 0xff00) == 0xff00)
                textPtr++;
            textPtr++;
        }

        char* speaker = speakerStart + 2;
        char* speakerEnd = strstr(speaker, data_EN_020f08dc);
        if (speakerEnd != NULL)
        {
            speakerLength = speakerEnd - speaker;
            memcpy(speakerBuffer, speaker, speakerLength);
            newSpeaker = false;
            speakerDifference_19c2_ = 0;
            speakerPtr = speakerBuffer;
            while (true)
            {
                if (*speakerPtr == 0)
                    break;
                FontIndexFile::Glyph* glyph = GetNextFontGlyph(speakerPtr, fontIndex_19dc_);
                if (glyph != NULL)
                {
                    unknown_1942_++;
                    int thisWidth = glyph->width;
                    int thisLength = glyph->tagLength;
                    speakerNameWidth_1944_ += thisWidth + 1;
                    speakerPtr += thisLength;
                }
                else
                {
                    unknown_1942_++;
                    speakerPtr++;
                    speakerNameWidth_1944_ += spaceSize + 1;
                }
            }
            unknown_1946_ = speakerEnd - speakerStart;
            unknown_1946_ += 3;
            unknown_1946_ += numCharsAtStart - 2;
            voiceSoundEffectTimer_912_ = 4;
            short boxWidthRounding = 8 - (speakerNameWidth_1944_ & 7);
            speakerTextBox_930_.width = speakerNameWidth_1944_ + 18 + boxWidthRounding;
            speakerTextBox_930_.height = 22;
        }
        else
        {
            speakerDifference_19c2_ = backupNewSpeaker;
        }
    }
    else if (noSpeakerStart != NULL || altNoSpeakerStart != NULL)
    {
        voiceSoundEffectTimer_912_ = 3;
    }
    else
    {
        unknown_1946_ = -1;
    }

    if (!speakerDifference_19c2_ && speakerLength != 0)
    {
        newSpeaker = strcmp(buffer_1902_, speakerBuffer);
    }

    if (newSpeaker)
    {
        for (int i = 0; i < unknown_1942_; i++)
            ReleaseGlyphByIndex(12, indexBuffer_1882_[i]);
        // bug/oversight: memset writes bytes so will just fill with 0x01
        memset(indexBuffer_1882_, 0xff01, sizeof(indexBuffer_1882_));
        memset(buffer_1902_, 0, sizeof(buffer_1902_));
        memcpy(buffer_1902_, speakerBuffer, speakerLength);
        unknown_19c3_ = 0;
        if (unknown_1942_ != 0)
        {
            mainMessageStartOffset_84_ = unknown_1946_;
            glyphIndexListMainMessageStart_88_ = unknown_1942_ + numCharsAtStart + 3;
        }
    }
    else if (unknown_1942_ != 0)
    {
        mainMessageStartOffset_84_ = unknown_1946_;
        glyphIndexListMainMessageStart_88_ = unknown_1942_ + numCharsAtStart + 3;
        unknown_74_ = unknown_1942_ + numCharsAtStart + 3;
        unknown_78_ = unknown_1942_ + numCharsAtStart + 3;
        unknown_1942_++;
        return;
    }
    unknown_1942_ = 0;
}

void TextManager::ReleaseMainMessageGlyphs()
{
    if (unknown_54_ == NULL | unknown_58_ == NULL)
        return;
    if (glyphIndexListLength_6c_ == 0)
        return;
    unsigned short* pIndex;
    for (unsigned int i = unknown_74_; i < glyphIndexListLength_6c_; i++)
    {
        pIndex = &glyphIndexList_4c_[i];
        if (IsWordControl(*pIndex))
            i += GetControlWordNumExtraWords(*pIndex);
        else
        {
            ReleaseGlyphByIndex(12, *pIndex);
            ReleaseGlyphByIndex(6, *pIndex);
        }
    }
    glyphIndexListLength_6c_ = 0;
    unknown_70_ = 0;
    unknown_74_ = 0;
    unknown_78_ = 0;
}

void TextManager::ReleaseGlyphByIndex(unsigned char fontSize, unsigned short ch)
{
    if (ch >= 0x80)
        return;
    if (IsWordControl(ch))
        return;
    
    RenderGlyph* glyph = &glyphs_[ch];
    if (glyph->bitAllocationIndex < 0)
        return;
    if (glyphRefcounts_17b8_[ch] == 0)
        return;
    if (fontSize != glyph->fontSize)
        return;
    int newRefcount = glyphRefcounts_17b8_[ch] - 1;
    glyphRefcounts_17b8_[ch] = newRefcount;
    if ((newRefcount & 0xff) == 0)
    {
        glyph->Reset2();
        numGlyphsInUse_9b4_ = (numGlyphsInUse_9b4_ - 1) & 0x7f;
    }
}

void TextManager::LoadNextPage()
{
    ReleaseMainMessageGlyphs();
    memset(glyphIndexList_4c_, 0, 0x140);
    memset(currentPageMessage_50_, 0, 0x140);
    unknown_54_ = 0;//unknown_58_ + 2;
    unknown_58_ = 0;//unknown_54_;
    CopyPage();
}

void TextManager::SubmitQuestionResponse(unsigned short response, unsigned short* searchStart)
{
    unsigned short* newPos = FindControlCharacter(response, searchStart);
    if (newPos == NULL)
    {
        Cleanup();
        ResetTextBGLayers();
        return;
    }

    ReleaseMainMessageGlyphs();
    memset(glyphIndexList_4c_, 0, 0x140);
    memset(currentPageMessage_50_, 0, 0x140);
    unknown_54_ = unknown_58_ = newPos;
    CopyPage();
    pauseType_9a0_ = 5;
}

int TextManager::MeasureLine(const char* text) const
{
    if (text == NULL)
        return 0;
    unsigned char defaultSpacing = GetFontSpaceSize(fontIndex_19dc_);
    int currentGlyphIndex = 0xff;
    
    unsigned char lastGlyphIndex = currentGlyphIndex;
    int tagLength;
    
    int totalWidth = 0;
    while (!IsNextCharacterControlOrJump(text))
    {
        unsigned short control;
        memcpy(&control, text, 2);
        if (IsNextCharacterControlAlt(&control))
        {
            int numExtraWords = GetControlWordNumExtraWords(&control);
            short extraWord;
            switch (control)
            {
            case ControlWord_Unknown_ff19:
                lastGlyphIndex = 0xff;
                totalWidth += GetFontGlyphKerning(lastGlyphIndex, currentGlyphIndex, fontIndex_19dc_);
                break;
            case ControlWord_Unknown_ff20:
                lastGlyphIndex = 0xff;
                memcpy(&extraWord, text + 2, 2);
                if (totalWidth < extraWord)
                    totalWidth = extraWord;
                break;
            case ControlWord_Unknown_ff23:
                lastGlyphIndex = 0xff;
                memcpy(&extraWord, text + 2, 2);
                totalWidth += extraWord;
                break;
            }
            text = text + 2 + (2 * numExtraWords);
        }
        else
        {
            tagLength = 1;
            int glyphWidth = defaultSpacing;
            FontIndexFile::Glyph* glyph = GetNextFontGlyph(text, fontIndex_19dc_);
            if (glyph != NULL)
            {
                currentGlyphIndex = (unsigned char)GetNextFontGlyphIndex(text, fontIndex_19dc_);
                totalWidth += GetFontGlyphKerning(lastGlyphIndex, currentGlyphIndex, fontIndex_19dc_);
                lastGlyphIndex = currentGlyphIndex;
                currentGlyphIndex = 0xff;
                tagLength = glyph->tagLength;
                glyphWidth = glyph->width;
            }
            totalWidth += glyphWidth + 1;
            text += tagLength;
        }
    }
    return totalWidth;
}

void TextManager::InternalGetLineCenteringOffsets(int* outXs, int* outYs) const
{
    int middle = centerX_990_;
    int outIndex;
    const char* textPtr = 0;//currentPageMessage_50_ + mainMessageStartOffset_84_;
    
    outXs[0] = middle - (MeasureLine(textPtr) >> 1);
    outYs[0] = 0;

    outIndex = 1;
    while (true)
    {
        char nextChar = *textPtr;
        if (nextChar == 0)
            return;

        if (IsNextCharacterControl(textPtr))
        {
            if (IsNextCharacterInteractionControl(textPtr))
                return;
            if (IsNextCharacterControlOrJump(textPtr))
            {
                textPtr += 2;
                outXs[outIndex] = middle - (MeasureLine(textPtr) >> 1);
                outYs[outIndex] = 0;
                outIndex++;
            }
            else
                textPtr = textPtr + 2 + GetControlWordNumExtraWords(textPtr) * 2;
        }
        else
        {
            int tagLength = 1;
            FontIndexFile::Glyph* glyph = GetNextFontGlyph(textPtr, fontIndex_19dc_);
            if (glyph != NULL)
                tagLength = glyph->tagLength;
            textPtr += tagLength;
        }
    }
}

void TextManager::AdvanceLine()
{
    bool moreChars = true;
    int wordSkip = 0;
    unsigned short* wordPtr = glyphIndexList_4c_ + unknown_74_;
    while (moreChars)
    {
        if (IsWordControlOrJump(*wordPtr))
            moreChars = false;
        if (IsWordControl(*wordPtr))
        {
            int numExtraWords = GetControlWordNumExtraWords(*wordPtr);
            wordPtr += numExtraWords;
            wordSkip += numExtraWords;
        }
        else
        {
            ReleaseGlyphByIndex(unknown_195a_, *wordPtr);
            ReleaseGlyphByIndex(12, *wordPtr);
            ReleaseGlyphByIndex(6, *wordPtr);
        }
        wordPtr++;
        wordSkip++;
    }

    unknown_74_ += wordSkip;
    unknown_78_++;
}

void TextManager::CenterTextVertical()
{
    char* textCursor = 0;//currentPageMessage_50_;
    int numLineBreaks = 0;

    while (true)
    {
        unsigned char nextCh = *textCursor;
        if (nextCh == 0)
            break;

        unsigned short controlInner, controlOuter;
        memcpy(&controlOuter, textCursor, 2);
        if ((controlOuter & 0xff00) == 0xff00)
        {
            memcpy(&controlInner, textCursor, 2);
            if (controlInner == ControlWord_End || 
                controlInner == ControlWord_PageT ||
                controlInner == ControlWord_Page)
                break;
            if (controlInner == ControlWord_LineBreak)
                numLineBreaks++;
            textCursor += 2;
        }
        else
        {
            int cursorAdvance = 1;
            FontIndexFile::Glyph* glyph = GetNextFontGlyph(textCursor, fontIndex_19dc_);
            if (glyph != NULL)
                cursorAdvance = glyph->tagLength;
            textCursor += cursorAdvance;
        }
    }
    int approxHeight = (numLineBreaks - 1) * mojiArg2_1864_ + 8;
    int top = ((192 - approxHeight) >> 1) - 16;
    ConfigureMainTextBox(2, top, 252, 192 - top);
}

void TextManager::PositionOptionDialogue()
{
    short mainX = mainTextBox_914_.x;
    short mainW = mainTextBox_914_.width;
    short optionW = dialogueOptions_90_.textBox_b4_.width;
    short optionH = dialogueOptions_90_.textBox_b4_.height;
    short mainY = mainTextBox_914_.y;

    short x = mainX + mainW - optionW;
    if (x < 0)
        x = 0;
       
    short y = mainY - optionH;
    if (y < 0)
        y = 0;
    dialogueOptions_90_.textBox_b4_.x = x;
    dialogueOptions_90_.textBox_b4_.y = y;
}

void TextManager::GetBoxShakeOffset(int *outX, int *outY)
{
    *outX = *outY = 0;
    if (!boxShakeActive_19c0_)
        return;
    unknown_19cd_ = 1;
    unknown_40_ = 0;
    int index = boxShakeTimer_195d_ & 3;
    *outX = data_020e8818[index];
    *outY = data_020e87f4[index];
}

#endif