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

// note: as this whole file is jpn-exclusive, these aliases are the jpn versions
// rather than the usa versions combined with a #define
extern "C"
{
    // probably atoi
    int func_020059b0(const char*);
    // probably atof
    double func_020054f0(const char*);

    GameResources* func_0200f9e8(GameState*);
    int func_0200ff04(GameState*);
    int func_0200ff0c(GameState*); // get party leader index
    void* func_0200ff18(GameState*);
    void* func_0200ff54(GameState*);
    // get party data struct?
    unsigned char* func_02010684(GameState*);
    void func_02010690(GameState*, int, int*, unsigned int*);
    void func_020106ec(GameState*, PartyMember**, unsigned int*);

    void func_0202e7f4(void*, Vector3fix*, int*, int*);

    void* func_0203e1e0(void*, int);
    void* func_0203d484();
    Vector3fix func_02040bf4(void*);
    void func_02040fec(void*, fix32_t);
    fix32_t func_02040edc(void*);
    fix32_t func_02040f1c(void*);

    int func_02047944(void*);
    int func_02047980(void*, int);

    struct MaybeCustomizationData
    {
        char unk[0x14];
        unsigned char gender : 1;
    };
    MaybeCustomizationData* func_020541fc(void*);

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
    int func_020d4a54(const char*);

    // get name of item?
    void func_020de968(short itemID, char* outName);

    void func_ov017_0218c1e0(int, char);
    void func_ov017_0218c218(char);
    // heal the party?
    void func_ov017_0218e390(GameResources*, void*);
    int func_ov017_021a58e4(GameResources*);
    void func_ov017_021a64e8(void*);
}

extern char data_021086a4[]; // sound effect system?
extern char data_021098ac[];

// [copied from Text2.cpp, where the problem is way worse]
// this TU has a ton of string literals not in the string pool as well as 
// rodata of the same length that should really be function local (including
// some rodata that's never used), so a few hacks are needed to force the right
// order. You can safely ignore anything that begins with useless_...
// (and accept my sincerest apologies for this mess)

static const char s_shakeXValues[] = { -2, 0, 0, 0 };

static const int useless_020e87fc[] = { 0x3000 };
static const int useless_020e8814[] = { 0x3000 };
static const int useless_020e87f0[] = { 0x74 };

static const short s_yOffsets2[] = { 1, 0, 2, 1 };
static const short s_yOffsets1[] = { 1, 0, 2, 1 };
static const short s_xOffsets1[] = { 0, 1, 1, 2 };

static const int useless_020e8808[] = { 0x8444 };
static const unsigned char useless_020e87dc[] = { 3 };
static const char* const useless_stringOrderingHack[] =
{
    "<SHOP", "RENKIN", "<CHURCH=", "<INN=", "○自主○○", "○先頭○○", 
};
static const int useless_020e8810[] = { 0x1f0000 };

static const char s_shakeYValues[] = { 0, 0, -3, 0 };

static const unsigned char useless_020e87dd[] = { 15 };

static const short s_xOffsets2[] = { 0, 1, 1, 2 };

static void ShowBinaryOptionDialogue(DialogueOptionManager* dialogue, int defaultOption, const char* optionA, const char* optionB)
{
    dialogue->Reset();
    dialogue->gridMenu_.touchInputEnabled_ = dialogue->gridMenu_.keyInputEnabled_ = true;
    dialogue->gridMenu_.touchInput_.SetSize(1, 2, BasicGridMenu::ElementOrdering_ColumnMajor);
    dialogue->gridMenu_.keyInput_.SetSize(1, 2, BasicGridMenu::ElementOrdering_ColumnMajor);
    dialogue->gridMenu_.touchInput_.SetElementCount(2);
    dialogue->gridMenu_.keyInput_.SetElementCount(2);
    dialogue->AddOption(optionA);
    dialogue->AddOption(optionB);
    dialogue->textBox_.x = 0;
    dialogue->textBox_.y = 0;
    dialogue->ConfigureTouchRegions();
    TextManager::GetInstance()->PositionOptionDialogue();
    dialogue->ConfigureTouchRegions();
    dialogue->gridMenu_.touchInput_.SetCurrentElementAndRemoveHighlight(defaultOption);
    dialogue->gridMenu_.keyInput_.SetCurrentElementIndex(defaultOption);
    dialogue->acceptingInput_ = true;
    dialogue->unknown_4_.SetFields(true);
    dialogue->visible_ = true;
    dialogue->acceptingInput_ = true;
    dialogue->unknown_4_.SetFields(true);
    dialogue->Show();
    if (GetCurrentMainScreen() == 1)
        dialogue->gridMenu_.touchInputEnabled_ = false;
}

static void WriteTextureCoords(fix32_t x, fix32_t y)
{
    short xFixed4 = x >> 8;
    short yFixed4 = y >> 8;
    GXFIFO_VERTEX_TEXCOORD = (unsigned short)xFixed4 | ((unsigned short)yFixed4 << 16);
}

// I can't tell what this does, but in practice it gets called & reaches the end
// for the yes/no dialogue on the starflight and the ship. It looks to be blending
// BG0 with BG1 but BG1 is completely unused in both scenarios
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

    const void* sourceBitmap = GetMonospaceGlyphBitmap(glyph->fontSize, str);
    if (sourceBitmap == NULL)
        return;
    MonospaceFont* font = GetMonospaceFont(glyph->fontSize);
    if (font == NULL)
        return;
    unsigned char sourceWidth = font->glyphWidth;
    unsigned char sourceHeight = font->glyphHeight;

    unsigned char effects = TextManager::GetInstance()->textEffects_;
    if (effects & 0x80)
    {
        for (unsigned char i = 0; i < 4; i++)
        {
            // x: 0, 1, 1, 2
            // y: 1, 0, 2, 1
            BlitGlyphTo4BitPixelBuffer(x + s_xOffsets2[i], y + s_yOffsets2[i],
                colorIndex, sourceBitmap, sourceWidth, sourceHeight,
                buffer, bufWidth, bufHeight);
        }
        BlitGlyphTo4BitPixelBuffer(x + 1, y + 1,
            colorIndex, sourceBitmap, sourceWidth, sourceHeight,
            buffer, bufWidth, bufHeight);
    }
    else if (effects & 2)
    {
        BlitGlyphTo4BitPixelBuffer(x + 1, y + 1,
            1, sourceBitmap, sourceWidth, sourceHeight,
            buffer, bufWidth, bufHeight);
        BlitGlyphTo4BitPixelBuffer(x, y,
            colorIndex, sourceBitmap, sourceWidth, sourceHeight,
            buffer, bufWidth, bufHeight);
    }
    else
    {
        BlitGlyphTo4BitPixelBuffer(x, y,
            colorIndex, sourceBitmap, sourceWidth, sourceHeight,
            buffer, bufWidth, bufHeight);
    }
}

void TextManager::RenderGlyph2D(BGTextUIControl *renderer, RenderGlyph *glyph, short x, short preShiftY, unsigned char colorIndex)
{
    char str[3] = {0};
    str[0] = glyph->characterBytes[0];
    str[1] = glyph->characterBytes[1];

    short y = preShiftY - (short)(bgRenderer_->topTile_ * 8);
    unsigned char i;
    unsigned char fontSize = glyph->fontSize;
    unsigned char effects = TextManager::GetInstance()->textEffects_;

    short outX, outY;

    if (effects & 0x80)
    {
        for (i = 0; i < 4; i++)
        {
            // x: 0, 1, 1, 2
            // y: 1, 0, 2, 1
            renderer->RenderText(x + s_xOffsets1[i], y + s_yOffsets1[i], str,
                fontSize, 1, &outX, &outY);
        }
        renderer->RenderText(x + 1, y + 1, str, fontSize, colorIndex, &outX, &outY);
    }
    else if (effects & 2)
    {
        int shadowX = x + 1, shadowY = y + 1;
        int mainX = x, mainY = y;
        renderer->RenderText(shadowX, shadowY, str, fontSize, 1, &outX, &outY);
        renderer->RenderText(mainX, mainY, str, fontSize, colorIndex, &outX, &outY);
    }
    else
    {
        renderer->RenderText(x, y, str, fontSize, colorIndex, &outX, &outY);
    }
}

unsigned short TextManager::GetNextWord() const
{
    return messageGlyphHandles_[currentTextPosition_];
}

bool TextManager::UpdateNPCTurn(unsigned int)
{
    if (!isNPCTurning_)
        return false;

    void* npc = func_0203e1e0(func_0203d484(), npcID_);
    if (npc == NULL)
        return false;

    bool stillInProgress = true;

    func_02040fec(npc, currentNPCRotation_);
    fix32_t targetAngle = func_02040edc(npc);
    fix32_t currentAngle = func_02040f1c(npc);
    if (targetAngle == currentAngle)
    {
        isNPCTurning_ = false;
        stillInProgress = false;
    }
    return stillInProgress;
}

bool TextManager::UpdateNPCReaction(unsigned int numTicks)
{
    void* npc = func_0203e1e0(func_0203d484(), npcID_);
    if (npc == NULL)
        return false;

    if (!npcReactionInProgress_)
        return false;
    
    bool stillPlaying = true;

    unsigned char dt = numTicks;
    if (npcReactionTimer_ < dt)
        npcReactionTimer_ = 0;
    else
        npcReactionTimer_ -= dt;

    if (npcReactionTimer_ == 0)
    {
        stillPlaying = false;
        npcReactionInProgress_ = false;
    }
    return stillPlaying;
}

bool TextManager::UpdateFadingText(unsigned int numTicks)
{
    bool success = false;
    if ((textEffects_ & 4) && pauseType_ == 0)
    {
        if (textEffects_ & 8)
        {
            fadeRescaledAlpha_ += ((31 << 16) / 60);
            if (fadeRescaledAlpha_ >= (31 << 16))
            {
                fadeRescaledAlpha_ = 31 << 16;
                fadeFullVisibilityTimer_ = 0;
                textEffects_ &= ~8;
                textEffects_ |= 0x10;
            }
        }
        else if (textEffects_ & 0x10)
        {
            fadeFullVisibilityTimer_ += numTicks;
            if (fadeFullVisibilityLength_ <= fadeFullVisibilityTimer_)
            {
                fadeFullVisibilityTimer_ = fadeFullVisibilityLength_;
                textEffects_ &= ~0x10;
                textEffects_ |= 0x20;
            }
        }
        else if (textEffects_ & 0x20)
        {
            fadeRescaledAlpha_ -= ((31 << 16) / 60);
            if (fadeRescaledAlpha_ <= 0)
            {
                fadeRescaledAlpha_ = 0;
                textEffects_ &= ~0x20;
            }
        }
        success = true;
    }
    return success;
}

void TextManager::UpdateBoxShake(unsigned int numTicks)
{
    if (isBoxShakePending_ && !isBoxShakeInProgress_)
    {
        isBoxShakeInProgress_ = true;
        boxShakeTimer_ = 30;
    }
    if (!isBoxShakeInProgress_)
        return;

    if (boxShakeTimer_ <= numTicks)
    {
        if (isBoxShakePending_)
            boxShakeTimer_ += (30 - numTicks);
        else
        {
            boxShakeTimer_ = 0;
            isBoxShakeInProgress_ = false;
        }
    }
    else
    {
        boxShakeTimer_ -= numTicks;
    }
}

void TextManager::AdvanceAutoTimer(unsigned int ticks)
{
    if (autoTimerPaused_ != 0 || pauseType_ != 4)
        return;

    voiceSoundEffectTimer_ = 0;
    if (ticks < autoTimer_)
    {
        autoTimer_ -= ticks;
        return;
    }

    // if we get here, the timer ran out
    autoTimer_ = 0;
    nextPageCursorBlinkTimer_ = 0;
    isNextPageCursorVisibleThisFrame_ = false;
    bgVRAMClearNeeded_ = true;
    maybeFirstGlyphToDraw_ = 0;
    lastFrameTextPosition_ = 0;

    ReleaseMainMessageGlyphs();
    LoadNextPage();
    pauseType_ = 5;
}

void TextManager::InternalUpdate(unsigned int argNumTicks)
{
    int numTicks = argNumTicks;
    if (numTicks == 0)
        numTicks = 1;
    if (cursorSpriteList_ != NULL && isCursorAnimationPlaying_ && pauseType_ == 6)
    {
        if (GetCurrentMainScreen() == 1) // main engine on top screen
            cursorSpriteList_->SetSpriteOBJIndex(0, 30);
        
        cursorSpriteList_->UpdateAll(numTicks);
    }

    if (!maybeMasterEnable_)
        return;

    if (isClosing_)
    {
        closeTimer_ -= numTicks;
        if (closeTimer_ < 0)
        {
            ReleaseMainMessageGlyphs();
            Cleanup();
        }
        return;
    }

    UpdateNPCTurn(numTicks);
    if (UpdateNPCReaction(numTicks))
        return;
    
    if (isBoxVisible_)
    {
        boxGraphics_.Update(numTicks);
        if (boxGraphics_.IsBoxHidden())
            boxGraphics_.BeginDisplay();
        if (!boxGraphics_.IsBoxActive())
            return;
    }

    if (unknown_19ce_)
        lastFrameTextPosition_ = currentTextPosition_;
    
    if (isVerticalScrollInProgress_)
    {
        verticalScrollAmount_ += numTicks;
        if (verticalScrollAmount_ >= textVSpacing_)
        {
            verticalScrollAmount_ = 0;
            AdvanceLine();
            isVerticalScrollInProgress_ = false;
            pauseType_ = 5;
            unknown_19b5_ = 0;
        }
        return;
    }

    if (UpdateFadingText(numTicks))
        return;
    UpdateBoxShake(numTicks);

    if (textEffects_ & 1)
    {
        if (func_0209e7a4(data_021098ac) == 0)
            textEffects_ &= ~1;
    }
    else
    {
        if (unknownQuestData_ != 0 && ((unsigned char*)unknownQuestData_)[0xd4] == 2)
            return;

        if (isJinglePlaying_)
        {
            if (func_0209e7a4(data_021098ac) == 0)
            {
                currentTextPosition_++;
                isJinglePlaying_ = false;
            }
            return;
        }

        UpdateNextPageCursorBlink();
        if (TryAdvanceMessage())
        {
            isClosing_ = true;
            closeTimer_ = 5;
            return;
        }

        if (pauseType_ != 5)
        {
            AdvanceAutoTimer(numTicks);
            if (unknown_19bc_)
                HandleUnknownInput_02045740();
            CheckAndHandleDialogueOption(numTicks);
            StopVoiceSoundEffect();
            return;
        }
    }

    if (offsetPastSpeakerEnd_ < 0 && !unknown_19c8_)
    {
        voiceSoundEffectTimer_ = 0;
        StopVoiceSoundEffect();
    }
    else // usa further checks if (messageGlyphHandlesMainStartOffset_ < currentTextPosition_)
    {
        if (voiceSoundEffectTimer_>= 4)
        {
            voiceSoundEffectTimer_ -= 4;
            StopVoiceSoundEffect();
            PlayVoiceSoundEffect();
        }
        // why not use the numTicks argument?
        voiceSoundEffectTimer_ += GameState::GetInstance()->GetTickCount();
    }

    bool furiganaActive = false;

    if (fastForward_)
        numTicks = 16;
    int numLoopIterations = numTicks;

    while (numLoopIterations != 0)
    {
        if (messageGlyphHandlesWritePosition_ <= currentTextPosition_)
            return;
        unsigned short glyph = messageGlyphHandles_[currentTextPosition_];
        if (IsWordControl(glyph))
        {
            int numExtraWords = GetControlWordNumExtraWords(glyph);
            if (numExtraWords != 0)
            {
                currentTextPosition_ += numExtraWords;
                currentTextPosition_++;
                continue;
            }
            if (glyph == ControlWord_End)
            {
                if (textEffects_ & 4)
                    textEffects_ |= 8; // set fade-in in motion
                
                pauseType_ = 0;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_EndRTurn)
            {
                pauseType_ = 0;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_Close)
            {
                pauseType_ = 0;
                StopVoiceSoundEffect();
                Cleanup();
                ResetTextBGLayers();
                return;
            }
            else if (glyph == ControlWord_Auto)
            {
                pauseType_ = 4;
                StopVoiceSoundEffect();
                autoTimer_ = autoParameter_;
                voiceSoundEffectTimer_ = 0;
                if (overrideAutoParameter_ >= 0)
                {
                    autoTimer_ = overrideAutoParameter_;
                    overrideAutoParameter_ = -1;
                }
                return;
            }
            else if (glyph == ControlWord_PageT)
            {
                pageTTimer_ = pageTParameter_;
                pauseType_ = 1;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_Page)
            {
                pauseType_ = 1;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_Add)
            {
                pauseType_ = 3;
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
                recoveryData.unknown_0 = !recoveryFirstFlag_;
                recoveryData.unknown_1 = !recoverySecondFlag_;
                recoveryData.recoveryAmount = recoveryAmount_;
                recoveryData.unknown_4 = true;
                func_ov017_0218e390(GetGameResources(), &recoveryData);
                currentTextPosition_++;
                return;
            }
            else if (glyph == ControlWord_ST)
            {
                int var16 = unknownOtherTagSTArrayIndex_;
                if (var16 >= 0 && var16 < unknownTagSTArrayIndex_)
                {
                    int var17;
                    int var18 = unknownTagSTArray2_[var16];
                    var17 = unknownTagSTArray1_[var16];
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
                unknownOtherTagSTArrayIndex_++;
                currentTextPosition_++;
                return;
            }
            else if (glyph == ControlWord_Time)
            {
                if (autoTimerPaused_)
                    return;
                StopVoiceSoundEffect();
                waitDurationQueue_[waitDurationQueueConsumptionIndex_]--;
                if (waitDurationQueue_[waitDurationQueueConsumptionIndex_] <= 0)
                {
                    waitDurationQueue_[waitDurationQueueConsumptionIndex_] = 0;
                    currentTextPosition_++;
                    waitDurationQueueConsumptionIndex_++;
                    waitDurationQueueConsumptionIndex_ &= 3;
                    voiceSoundEffectTimer_ = 0;
                }
                return;
            }
            else if (glyph == ControlWord_PadWait)
            {
                pauseType_ = 2;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_PadT)
            {
                StopVoiceSoundEffect();
                waitDurationQueue_[waitDurationQueueConsumptionIndex_]--;
                if (waitDurationQueue_[waitDurationQueueConsumptionIndex_] > 0)
                {
                    // can advance with any key except right, start or select
                    if (!g_keyManager.TestKeysPressed(0xfe3) && !g_touchInput.pressed_)
                        return;
                }
                waitDurationQueue_[waitDurationQueueConsumptionIndex_] = 0;
                currentTextPosition_++;
                waitDurationQueueConsumptionIndex_++;
                waitDurationQueueConsumptionIndex_ &= 3;
                voiceSoundEffectTimer_ = 0;
                return;
            }
            else if (glyph == ControlWord_PadWaitNoCursor)
            {
                isNextPageCursorPresent_ = false;
                pauseType_ = 2;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_WinOn)
            {
                isBoxVisible_ = true;
                bgVRAMClearNeeded_ = true;
            }
            else if (glyph == ControlWord_WinOff)
            {
                isBoxVisible_ = false;
                bgVRAMClearNeeded_ = true;
            }
            else if (glyph == ControlWord_CenOn)
            {
                isCentered_ = true;
            }
            else if (glyph == ControlWord_CenOff)
            {
                isCentered_ = false;
            }
            else if (glyph == ControlWord_Turn)
            {
                currentNPCRotation_ = customNPCRotation_;
                isNPCTurning_ = true;
                currentTextPosition_++;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_RTurn)
            {
                currentNPCRotation_ = prevNPCRotation_;
                isNPCTurning_ = true;
                currentTextPosition_++;
                StopVoiceSoundEffect();
                return;
            }
            else if (glyph == ControlWord_TurnP)
            {
                PartyMember* leader = GameState::GetInstance()->GetPartyLeader();
                void* npc = func_0203e1e0(func_0203d484(), npcID_);
                if (leader != NULL && npc != NULL)
                {
                    Vector3fix leaderPos = leader->position_;
                    Vector3fix npcPos = func_02040bf4(npc);
                    currentNPCRotation_ = fix32ReduceAngle0To2Pi(fix32_Atan2(
                        leaderPos.x - npcPos.x, leaderPos.z - npcPos.z
                    ));
                    isNPCTurning_ = true;
                    StopVoiceSoundEffect();
                }
                currentTextPosition_++;
                return;
            }
            else if (glyph == ControlWord_Exclamation)
            {
                StopVoiceSoundEffect();
                npcReactionTimer_ = 60;
                npcReactionInProgress_ = true;
                npcReactionType_ = 0;
                currentTextPosition_++;
                voiceSoundEffectTimer_ = 0;
                func_0205fd8c(data_021086a4, 6, 0);
                return;
            }
            else if (glyph == ControlWord_Question)
            {
                StopVoiceSoundEffect();
                npcReactionTimer_ = 60;
                npcReactionInProgress_ = true;
                npcReactionType_ = 1;
                currentTextPosition_++;
                voiceSoundEffectTimer_ = 0;
                func_0205fd8c(data_021086a4, 28, 0);
                return;
            }
            else if (glyph == ControlWord_YesNo || glyph == ControlWord_NoYes ||
                glyph == ControlWord_YesNo_NotSe || glyph == ControlWord_YesNo_NotSe_IIE)
            {
                Unknown_02065418(isUsingBGRenderer_);
                int initialOption = 0;
                if (nextYesNoDefault_ == 1 || glyph == ControlWord_NoYes)
                    initialOption = 1;
                nextYesNoDefault_ = 0;
                // why does the compiler not allow overloading these?
                ::ShowBinaryOptionDialogue(&dialogueOptions_, initialOption, "はい", "いいえ");
                chosenQuestionResponse_ = initialOption;
                isDialogueOptionMenuActive_ = true;
                currentQuestionType_ = 0;
                pauseType_ = 6;
                StopVoiceSoundEffect();
                func_0205fd8c(data_021086a4, 5, 0);
                bool unknownBool = true;
                GameState* gs = GameState::GetInstance();
                GameResources* res = func_0200f9e8(gs);
                if (gs->unknown_5cc8_ == 2)
                    unknownBool = false;
                if (res != NULL && unknownBool)
                    res->unknown_4354 = 10;
                return;
            }
            else if (glyph == ControlWord_UkeYame)
            {
                // enable OBJ layer
                DISPCNT = (DISPCNT & ~0x1f00) | ((GetMainEnabledLayers() | 0x10) << 8);
                Unknown_02065418(isUsingBGRenderer_);
                ::ShowBinaryOptionDialogue(&dialogueOptions_, 0, "うける", "やめる");
                chosenQuestionResponse_ = 0;
                isDialogueOptionMenuActive_ = true;
                currentQuestionType_ = 1;
                pauseType_ = 6;
                StopVoiceSoundEffect();
                func_0205fd8c(data_021086a4, 5, 0);
                GameResources* res = func_0200f9e8(GameState::GetInstance());
                if (res != NULL)
                    res->unknown_4354 = 10;
                return;
            }
            else if (glyph == ControlWord_QuestSE)
            {
                unsigned short* quest = (unsigned short*)unknownQuestData_;
                // jpn version doesn't check whether this is null
                quest[0x6d] |= 0x40;
                func_0208c800(unknownQuestData_, maybeQuestID_, 0);
                textEffects_ |= 1;
                void* quests = func_020969bc();
                int var39 = func_020981fc(quests, maybeQuestID_);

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
                isJinglePlaying_ = true;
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
                short* questData = (short*)unknownQuestData_;
                if (questData != NULL)
                    questData[0x69] = maybeQuestID_;
            }
            else if (glyph == ControlWord_QuestHan)
            {
                unsigned short* questData = (unsigned short*)unknownQuestData_;
                if (questData != NULL)
                {
                    questData[0x6d] |= 0x200;
                    func_0208c76c((void*)unknownQuestData_);
                    textEffects_ |= 1;
                    func_0209e5a8(data_021098ac, 51);
                }
            }
            else if (glyph == ControlWord_QuestFailed)
            {
                unsigned short* questData = (unsigned short*)unknownQuestData_;
                if (questData != NULL)
                {
                    questData[0x6d] |= 0x300;
                    func_0208c76c((void*)unknownQuestData_);
                    textEffects_ |= 1;
                    func_0209e5a8(data_021098ac, 68);
                }
            }
            else if (glyph == ControlWord_SlashQuest)
            {
                if (unknownQuestData_ != NULL)
                    func_0208c78c((void*)unknownQuestData_);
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
                int volume = voiceVolumeTable_[glyph - ControlWord_VoiceVolumeBase];
                // approximation to map [0, 15] to [0, 127]
                func_0205fc30(data_021086a4, ((volume * 0x21dd) >> 10) & 0x7f);
            }
            else if (glyph == ControlWord_Shake)
            {
                isBoxShakeInProgress_ = true;
                boxShakeTimer_ = 30;
            }
            else if (glyph == ControlWord_FullSpace || glyph == ControlWord_HalfSpace)
            {
                numLoopIterations++; // don't make the space part of the typewriter effect
            }
        }
        pauseType_ = 5;
        currentTextPosition_++;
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
            dumbGlyph = &renderGlyphs_[word];
            char glyphString[3] = {0};
            glyphString[0] = dumbGlyph->characterBytes[0];
            glyphString[1] = dumbGlyph->characterBytes[1];
            furiganaWidth += GetFuriganaSpacing(glyphString);
        }
        furiganaLength++;
    }

    int drawX = x + (((mainLength - 2) * textHSpacing_ + 12 - furiganaWidth) >> 1);
    // this typing is very strange and necessary...
    int drawY = y - 7;
    int objDrawY;
    short bufferedDrawY;
    short use2DDrawY;
    RenderGlyph* glyphs;
    unsigned short color = 0x56b5;
    if (!isBoxVisible_)
        color = 0x6b5a;
    glyphs = renderGlyphs_;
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
            RenderGlyph2D(bgRenderer_, glyph, drawX, use2DDrawY, 6);
        }
        else if (unknown_19ce_)
        {
            if (lastFrameTextPosition_ != currentTextPosition_)
            {
                void* stagingMemory = AllocateVRAMStagingMemory(0x3000);
                if (stagingMemory != NULL)
                {
                    unsigned int offset = textureArena_->GetImageVRAMOffset();
                    RenderGlyph2DToBuffer(stagingMemory, 256, 96, glyph,
                        drawX, bufferedDrawY, (!isBoxVisible_ ? 1 : 0) + 6);
                    StageMemoryToVRAM(VRAMSubregion_TextureImage, stagingMemory, offset + 0x700, 
                        0x3000, true, false);
                    FreeVRAMStagingMemory(stagingMemory);
                }
            }
        }
        else if (objRenderer_ != NULL)
        {
            char glyphString[3] = {0};
            glyphString[0] = glyph->characterBytes[0];
            glyphString[1] = glyph->characterBytes[1];
            objRenderer_->DrawText(0, drawX, objDrawY, glyphString, 6, 6);
        }
        else
        {
            glyph->drawX = drawX;
            glyph->drawY = drawY;
            glyph->drawZ = 0;
            glyph->Draw3D(color, NULL, alpha);
        }

        char glyphString[3] = {0};
        glyphString[0] = glyph->characterBytes[0];
        glyphString[1] = glyph->characterBytes[1];
        drawX += GetFuriganaSpacing(glyphString);
    }

    return furiganaLength - 1;
}

int dummy_to_force_emission_of_RenderGlyph_SetPosition(RenderGlyph* glyph)
{
    glyph->SetPosition(1, 2, 3);
}

void TextManager::DrawSpeakerName(bool use2D)
{
    if (!hasSpeaker_)
        return;
    BoxGraphics3D* boxHandler = &boxGraphics_;
    unsigned int count;
    unsigned short* indices;
    RenderGlyph* glyph;
    count = 0;
    indices = NULL;
    if (speakerIdentified_)
    {
        indices = speakerName_;
        count = speakerNameLength_ & 0xff;
    }
    if (indices != NULL)
    {
        int shakeX, shakeY;
        GetBoxShakeOffset(&shakeX, &shakeY);
        short x, y;
        boxHandler->GetBoxPosition(&x, &y);
        y -= 19;
        boxHandler->activeBox_ = &speakerTextBox_;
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
        for (unsigned char i = 0; i < count; i++)
        {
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
            glyph = &renderGlyphs_[code];
            if (use2D)
                RenderGlyph2D(bgRenderer_, glyph, x, y, 15);
            else
            {
                glyph->SetPosition(x, y, 0);
                glyph->Draw3D(textColor_, 0, 31);
            }
            x += 10;
        }
    }
    boxHandler->activeBox_ = &mainTextBox_;
}

void TextManager::InternalDraw(bool use2D)
{
    if (isUsingBGRenderer_)
        return;

    int shakeX, shakeY;
    GetBoxShakeOffset(&shakeX, &shakeY);

    if ((maybeMasterEnable_ && isBoxVisible_) || isBoxPersistent_)
    {
        if (isBoxPersistent_ && boxGraphics_.IsBoxHidden())
        {
            boxGraphics_.BeginDisplay();
            boxGraphics_.Update(1);
        }

        if (maybeMasterEnable_ && isBoxVisible_)
            DrawSpeakerName(use2D);

        short boxX, boxY;
        boxGraphics_.GetBoxPosition(&boxX, &boxY);
        boxGraphics_.SetBoxPosition(boxX + shakeX, boxY + shakeY);

        if (!use2D)
        {
            if (objRenderer_ != NULL)
                objRenderer_->DrawTextBoxBorder();
            else
                boxGraphics_.Draw(true, 1);
        }

        boxGraphics_.SetBoxPosition(boxX, boxY);
    }

    if (!maybeMasterEnable_)
        return;

    DrawNPCOverheadIcon();
    Viewport* pViewport = NULL;
    if (isViewportInUse_ == true)
        pViewport = &viewport_;
    
    if (currentPageStartInFull_ == NULL | currentPageEndInFull_ == NULL)
        return;
    if (messageGlyphHandlesWritePosition_ == 0)
        return;

    DrawDialogueOptions(use2D);

    unsigned short nextWord;
    int currentLine = 0;
    int lineCenteringX[16] = {0};
    int lineCenteringY[16] = {0};

    RenderGlyph* rglyph;

    int alphaSrc = 31;
    int xShift = 0;
    int alphaDst = 31;
    if (textEffects_ & 4)
    {
        alphaDst = fadeRescaledAlpha_ >> 16;
        if (use2D)
        {
            alphaDst &= 31;
            if (alphaDst != 0)
                alphaSrc = 15 - (alphaDst >> 1);
            ColorEffect_ConfigureAlphaBlend(ADDR_BLDCNT, BLEND_TARGET_BG3, BLEND_TARGET_BG0, alphaDst, alphaSrc);
        }
    }

    if (fastForward_)
    {
        if (!IsWordInteractionControl(messageGlyphHandles_[currentTextPosition_]))
            return;
    }

    if (textEffects_ & 0x40)
        CenterTextVertical();

    if (isCentered_)
    {
        GetLineCenteringOffsets(lineCenteringX, lineCenteringY);
        for (int i = 0; i < 16; i++)
            lineCenteringY[i] = textY_;
    }
    else
    {
        if (offsetPastSpeakerEnd_ < 0)
            xShift = 10;
        for (int i = 0; i < 16; i++)
        {
            lineCenteringX[i] = textX_;
            lineCenteringY[i] = textY_;
        }
    }

    unsigned int numWords = currentTextPosition_;
    int offsetX, offsetY;
    unsigned int wordIndex = startTextPosition_;
    
    if (speakerIdentified_ && offsetPastSpeakerEnd_ >= 0 && wordIndex < speakerNameLength_)
        wordIndex = offsetPastSpeakerEnd_;
    
    bool atLineStart = true;
    int furiganaX, furiganaY;
    
    unsigned short* openFuriganaStart = NULL;
    unsigned short* activeFuriganaStart = NULL;

    offsetY = lineCenteringY[0] - verticalScrollAmount_;
    offsetX = lineCenteringX[0];

    for (; wordIndex < numWords; wordIndex++)
    {
        nextWord = messageGlyphHandles_[wordIndex];
        if (IsWordControl(nextWord))
        {
            if (IsWordInteractionControl(nextWord))
                break;
            else if (nextWord == ControlWord_LineBreak)
            {
                currentLine++;
                offsetX = lineCenteringX[currentLine];
                offsetY += textVSpacing_;
                atLineStart = true;
            }
            else if (nextWord == ControlWord_FullSpace)
            {
                if (atLineStart)
                    offsetX += textHSpacing_;
                else
                    offsetX += fullSpaceWidth_;
            }
            else if (nextWord == ControlWord_HalfSpace)
            {
                offsetX += textHSpacing_ >> 1;
            }
            else if (nextWord == ControlWord_Time || nextWord == ControlWord_PadWait ||
                nextWord == ControlWord_PadT || nextWord == ControlWord_PadWaitNoCursor)
            {
            }
            else if (nextWord == ControlWord_OpenFurigana)
            {
                furiganaY = offsetY;
                furiganaX = offsetX + xShift;
                openFuriganaStart = &messageGlyphHandles_[wordIndex];
            }
            else if (nextWord == ControlWord_ActivateFurigana)
            {
                activeFuriganaStart = &messageGlyphHandles_[wordIndex];
            }
            else if (nextWord == ControlWord_Unknown_ff19)
            {
                offsetX += textHSpacing_;
            }
            else if (nextWord == ControlWord_X)
            {
                wordIndex++;
                offsetX = lineCenteringX[currentLine] + messageGlyphHandles_[wordIndex];
            }
            else if (nextWord == ControlWord_Y)
            {
                wordIndex++;
                offsetY = lineCenteringY[currentLine] + messageGlyphHandles_[wordIndex];
            }
            else if (nextWord == ControlWord_XY)
            {
                wordIndex++;
                offsetX = lineCenteringX[currentLine] + messageGlyphHandles_[wordIndex];
                wordIndex++;
                offsetY = lineCenteringY[currentLine] + messageGlyphHandles_[wordIndex];
            }
            else if (nextWord == ControlWord_W)
            {
                wordIndex++;
                offsetX += messageGlyphHandles_[wordIndex];
            }
            else if (nextWord == ControlWord_H)
            {
                wordIndex++;
                offsetY += messageGlyphHandles_[wordIndex];
            }
            else if (nextWord == ControlWord_WH)
            {
                wordIndex++;
                offsetX += messageGlyphHandles_[wordIndex];
                wordIndex++;
                offsetY += messageGlyphHandles_[wordIndex];
            }
            continue;
        }

        rglyph = &renderGlyphs_[nextWord];
        atLineStart = false;
        if (openFuriganaStart != NULL && activeFuriganaStart != NULL)
        {
            wordIndex += DrawFurigana(furiganaX, furiganaY, openFuriganaStart, activeFuriganaStart, 
                alphaDst, use2D);
            openFuriganaStart = NULL;
            activeFuriganaStart = NULL;
            continue;
        }

        int drawX = offsetX + xShift;
        if (use2D)
        {
            if (maybeFirstGlyphToDraw_ <= wordIndex)
                RenderGlyph2D(bgRenderer_, rglyph, drawX, offsetY + 2, 15);
        }
        else if (unknown_19ce_)
        {
            if (lastFrameTextPosition_ != currentTextPosition_)
            {
                void* stagingSpace = AllocateVRAMStagingMemory(256 * 96 / 2);
                if (stagingSpace != NULL)
                {
                    unsigned int vramOffset = textureArena_->GetImageVRAMOffset();
                    RenderGlyph2DToBuffer(stagingSpace, 256, 96, rglyph,
                        drawX, offsetY - 116, 15);
                    StageMemoryToVRAM(VRAMSubregion_TextureImage, stagingSpace, vramOffset + 0x700,
                        0x3000, true, false);
                    FreeVRAMStagingMemory(stagingSpace);
                }
            }
        }
        else if (objRenderer_ != NULL)
        {
            char glyphString[3] = {0};
            glyphString[0] = rglyph->characterBytes[0];
            glyphString[1] = rglyph->characterBytes[1];
            objRenderer_->DrawText(0, drawX, offsetY - 116, glyphString, 12, 15);
        }
        else
        {
            rglyph->drawX = drawX;
            rglyph->drawY = offsetY;
            rglyph->drawZ = 0;
            rglyph->Draw3D(textColor_, pViewport, alphaDst);
        }

        offsetX += textHSpacing_;
    }

    DrawBlinkingNextPageCursor(use2D);
    maybeFirstGlyphToDraw_ = numWords;

    if (!unknown_19ce_)
        return;

    if (textureArena_ == NULL)
        return;
    
    unsigned int imageVRAMOffset = textureArena_->GetImageVRAMOffset();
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
    GXFIFO_TEXIMAGE_PARAMS = 0x6e500000 | ((imageVRAMOffset + 0x700) >> 3);
    GXFIFO_PALETTE_BASE = RenderGlyph::s_paletteBase >> 4;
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
    if (!maybeMasterEnable_)
        return;
    void* npc = func_0203e1e0(func_0203d484(), npcID_);
    if (npc == NULL || !npcReactionInProgress_)
        return;
    GameResources* res = GetGameResources();
    void* maybeCamera = func_0200ff18(GameState::GetInstance());
    Vector3fix worldPos = func_02040bf4(npc);
    
    int pixelX, pixelY;
    func_0202e7f4(maybeCamera, &worldPos, &pixelX, &pixelY);
    pixelX -= 12;
    pixelY -= 62;

    static const unsigned char iconIndexLookup[] = { 13, 14 };

    SPRSprite* sprite = &res->overheadIcons_2b90_[iconIndexLookup[npcReactionType_]];
    fix32_t fixX = MAKEFIX32(pixelX);
    fix32_t fixY = MAKEFIX32(pixelY);
    sprite->position_.x = fixX;
    sprite->position_.y = fixY;
    sprite->position_.z = 0;
    sprite->DrawAnimatedNoRotation(true);
}

void TextManager::CheckAndHandleDialogueOption(unsigned int numTicks)
{
    if (pauseType_ != 6 || !isDialogueOptionMenuActive_)
        return;
    dialogueOptions_.Update(numTicks);
    if (!dialogueOptions_.IsActive())
    {
        dialogueOptions_.ShowInstant();
        return;
    }
    bool acceptTouchInput = true;
    bool confirmPressed = (CBool)g_keyManager.TestKeysPressed(KEY_A | KEY_X);
    bool cancelPressed = (CBool)g_keyManager.TestKeysPressed(KEY_B);

    GameState* gs;
    unsigned char* unknownPtr;
    GameResources* res;
    int questionType = currentQuestionType_;
    gs = GameState::GetInstance();
    unknownPtr = (unsigned char*)func_0200ff54(gs);
    res = func_0200f9e8(gs);
    if (questionType != 1 && confirmYesNoWithL_)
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
    if (!unknownCondition && unknownQuestData_ != NULL && (((unsigned short*)unknownQuestData_)[0x6d] & 0x20))
    {
        confirmPressed = false;
        cancelPressed = false;
        acceptTouchInput = false;
    }

    int selection = -1;
    if (acceptTouchInput)
        selection = dialogueOptions_.GetTouchInputSelection();
    if (confirmPressed)
        selection = dialogueOptions_.GetSelection();
    else if (cancelPressed)
        selection = -2;
    chosenQuestionResponse_ = selection;

    static void (TextManager::*processingFunctionLookup[])(int) =
    {
        &ProcessYesNoInput,
        &ProcessUkeYameInput,
        &ProcessUnknownSevenWayInput
    };

    (this->*processingFunctionLookup[questionType])(selection);
}

void TextManager::ProcessYesNoInput(int input)
{
    unsigned short control = messageGlyphHandles_[currentTextPosition_];
    bool silentYesNo = (control == ControlWord_YesNo_NotSe);
    bool silentNo = (control == ControlWord_YesNo_NotSe_IIE);

    switch (input)
    {
    case 0: // yes
        ReleaseMainMessageGlyphs();
        if (!silentYesNo)
            func_0205fd8c(data_021086a4, 1, 0);
        SubmitQuestionResponse(ControlWord_Yes, currentPageEndInFull_);
        dialogueOptions_.Destroy();
        bgVRAMClearNeeded_ = true;
        maybeFirstGlyphToDraw_ = 0;
        break;
    case 1: // no
        if (!silentYesNo && !silentNo)
            func_0205fd8c(data_021086a4, 1, 0);
        // fallthrough
    case -2: // cancel (no)
        chosenQuestionResponse_ = 1;
        ReleaseMainMessageGlyphs();
        SubmitQuestionResponse(ControlWord_No, currentPageEndInFull_);
        dialogueOptions_.Destroy();
        bgVRAMClearNeeded_ = true;
        maybeFirstGlyphToDraw_ = 0;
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
        SubmitQuestionResponse(ControlWord_Uke, currentPageEndInFull_);
        dialogueOptions_.Destroy();
        bgVRAMClearNeeded_ = true;
        maybeFirstGlyphToDraw_ = 0;
        break;
    case 1: // decline (yame)
        func_0205fd8c(data_021086a4, 1, 0);
        // fallthrough
    case -2: // cancel (yame)
        chosenQuestionResponse_ = 1;
        ReleaseMainMessageGlyphs();
        SubmitQuestionResponse(ControlWord_Yame, currentPageEndInFull_);
        dialogueOptions_.Destroy();
        bgVRAMClearNeeded_ = true;
        maybeFirstGlyphToDraw_ = 0;
        break;
    default:
        break;
    }
}

void TextManager::ProcessUnknownSevenWayInput(int input)
{
    switch (input)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        func_0205fd8c(data_021086a4, 1, 0);
        SubmitQuestionResponse(input + ControlWord_SelBase, currentPageEndInFull_);
        break;
    case 6:
        func_0205fd8c(data_021086a4, 1, 0);
        // fallthrough
    case -2:
        SubmitQuestionResponse(ControlWord_SelBase + 6, currentPageEndInFull_);
        break;
    default:
        return;
    }
    dialogueOptions_.Destroy();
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

void TextManager::AllocateMessageGlyphHandlesSingleStep()
{
    if (currentPageStartInFull_ == NULL | currentPageEndInFull_ == NULL)
        return;
    if (messageGlyphHandlesTotalWriteCount_ <= messageGlyphHandlesWritePosition_)
        return;

    char sjisBuffer[3] = {0};

    while (messageGlyphHandlesWritePosition_ < messageGlyphHandlesTotalWriteCount_)
    {
        unsigned short* srcCursor = currentPageMessage_ + messageGlyphHandlesWritePosition_;
        unsigned short word = *srcCursor;
        unsigned short* dstCursor;
        unsigned char fontSize = jpFontSize_;
        dstCursor = messageGlyphHandles_ + messageGlyphHandlesWritePosition_;

        if (IsWordControl(word))
        {
            if (word == ControlWord_ActivateFurigana)
                isInFuriganaMode_ = true;
            else if (word == ControlWord_CloseFurigana)
                isInFuriganaMode_ = false;
            *dstCursor = word;
            messageGlyphHandlesWritePosition_++;
            int numExtraWords = GetControlWordNumExtraWords(word);
            memcpy(dstCursor + 1, srcCursor + 1, numExtraWords * 2);
            messageGlyphHandlesWritePosition_ += numExtraWords;
            continue;
        }
        memcpy(sjisBuffer, srcCursor, 2);
        if (!finishedProcessingSpeaker_)
        {
            hasSpeaker_ = true;
            if (offsetPastSpeakerEnd_ <= 0)
                hasSpeaker_ = false;
            fontSize = 10;
            if (memcmp(sjisBuffer, "「", 2) == 0)
            {
                if (speakerNameLength_ == 0)
                    hasSpeaker_ = false;
                else
                {
                    int speakerNameWidth = speakerNameLength_ * fontSize;
                    short widthAlignPadding = 8 - (speakerNameWidth & 7);
                    speakerTextBox_.width = widthAlignPadding + (speakerNameWidth + 18);
                    speakerTextBox_.height = 22;
                }
                speakerIdentified_ = true;
                finishedProcessingSpeaker_ = true;
                fontSize = jpFontSize_;
            }
        }
        if (isInFuriganaMode_)
            fontSize = 6;
        int glyphIdx = GetNextFontGlyphIndex(fontSize, sjisBuffer);
        if (glyphIdx >= 0)
        {
            int glyphAllocIdx = GetAllocatedGlyphHandle(sjisBuffer, fontSize);
            if (glyphAllocIdx < 0)
            {
                unsigned short newAllocIdx = AllocateTextGlyph(sjisBuffer, glyphIdx, fontSize);
                if (!finishedProcessingSpeaker_)
                    speakerName_[speakerNameLength_] = newAllocIdx;
                *dstCursor = newAllocIdx;
                messageGlyphHandlesWritePosition_++;
                numAllocatedGlyphs_++;
                numAllocatedGlyphs_ &= 0x7f;
                break;
            }
            unsigned short allocIdx16 = (unsigned short)glyphAllocIdx;
            if (!finishedProcessingSpeaker_)
            {
                speakerName_[speakerNameLength_] = allocIdx16;
                speakerNameLength_++;
                speakerNameLength_ &= 0xf;
            }
            *dstCursor = allocIdx16;
            if (glyphRefcounts_[allocIdx16] < 255)
                glyphRefcounts_[allocIdx16]++;
        }
        else
        {
            if (!finishedProcessingSpeaker_)
            {
                speakerName_[speakerNameLength_] = ControlWord_Unknown_ff19;
                speakerNameLength_++;
                speakerNameLength_ &= 0xf;
            }
            *dstCursor = ControlWord_Unknown_ff19;
        }
        messageGlyphHandlesWritePosition_++;
    }

    if (!finishedProcessingSpeaker_)
    {
        speakerNameLength_++;
        speakerNameLength_ &= 0xf;
    }
}

void TextManager::InternalAllocateMessageGlyphHandles(unsigned int minTicks)
{
    if (minTicks == 0)
        return;
    unsigned int dt = GameState::GetInstance()->GetTickCount();
    int loopCounter = minTicks;
    if (loopCounter < dt)
        loopCounter = dt;
    while (loopCounter != 0 || isInFuriganaMode_)
    {
        AllocateMessageGlyphHandlesSingleStep();
        if (loopCounter != 0)
            loopCounter--;
    }
}

void TextManager::ProcessTextContinuation(const char* message)
{
    ReleaseMainMessageGlyphs();
    memset(fullMessage_, 0, 0x800);
    SubstituteVariableTags(jpFontSize_, message, scratchBufferA_);
    SubstituteGeneralTags(scratchBufferA_, scratchBufferB_);
    LoadFirstPage(scratchBufferB_);
    pauseType_ = 5;
}

static inline void CopyControlWord(char* buffer, unsigned short word)
{
    memcpy(buffer, &word, 2);
}

static const unsigned char useless_020e87de[] = { 0xe0 };
static const int useless_020e8800[] = { 7 };
static const int useless_020e8804[] = { 0xc0 };

void TextManager::SubstituteVariableTags(int argFontSize, const char* input, char* output)
{
    if (input == NULL || output == NULL)
        return;
    unsigned char fontSize = argFontSize;
    while (*input != 0)
    {
        if (DoesStringBeginWith(input, "○")) // character/party member names
        {
            GameState* gs = GameState::GetInstance();
            char partyIndices[] = {
                0, 0, func_0200ff0c(gs), func_0200ff04(gs), func_0200ff0c(gs)
            };

            static const char* characterTypeLookup[] =
            {
                "○ホ主○○", "○ホスト○", "○ＰＣ○○", "○自主○○", "○先頭○○", NULL
            }; // "lord", "host", "PC", "independent", "beginning"


            unsigned char i = 0;
            bool matchedString = false;
            for (const char** pTestString = characterTypeLookup; *pTestString != NULL; i++, pTestString++)
            {
                if (!DoesStringBeginWith(input + 2, *pTestString + 2))
                    continue;
                PartyMember* member = gs->GetPartyMemberByIndex(partyIndices[i]);
                if (member != NULL)
                {
                    input += func_020d4a54(*pTestString);
                    output += sprintf(output, member->baseStats_->name);
                    matchedString = true;
                }
                break;
            }
            if (matchedString)
                continue;
        }

        char ch = *input;
        if (ch == '[')
        {
            bool errorOccurred = false;
            if (memcmp(input, "[WPN", 4) == 0)
            {
                input += 4;
                PartyMember* member = (PartyMember*)GameState::GetInstance()->GetObject100(partyMemberIndex_);
                if (member != NULL)
                {
                    intptr_t intptr_foo = (intptr_t)member->partyMemberStats_ + 0x294;
                    struct Foo { 
                        char unk_0[4];
                        const char* weaponName;
                        unsigned int thing_we_care_about : 4;
                        char unk_c[0xc];
                        short other_thing_we_care_about;
                    } *pFoo = (Foo*)intptr_foo;
                    if (pFoo != NULL && pFoo->other_thing_we_care_about > 0 && pFoo->thing_we_care_about == 0)
                    {
                        output += sprintf(output, pFoo->weaponName);
                    }
                }
            }
            else if (memcmp(input, "[ACTER", 6) == 0) // [sic]
            {
                input += 6;
                output += sprintf(output, actorString_);
            }
            else if (memcmp(input, "[SEL", 4) == 0)
            {
                input += 4;
                output += sprintf(output, selectionString_);
            }
            else if (memcmp(input, "[TARGET", 7) == 0)
            {
                input += 7;
                output += sprintf(output, targetString_);
            }
            else if (memcmp(input, "[ACTION", 7) == 0)
            {
                input += 7;
                output += sprintf(output, actionString_);
            }
            else if (memcmp(input, "[REFLEX", 7) == 0)
            {
                input += 7;
                output += sprintf(output, reflexString_);
            }
            else if (memcmp(input, "[VAL", 4) == 0)
            {
                input += 4;
                output += sprintf(output, "%d", combatTextNumber_);
            }
            else if (memcmp(input, "[文字列", 7) == 0) // 'string'
            {
                input += 7;
                int stringIndex = func_020059b0(input) - 1;
                if (stringIndex >= 0 && stringIndex < 16)
                    output += sprintf(output, customStrings_[stringIndex]);
                else
                    errorOccurred = true;
            }
            else if (memcmp(input, "[アイテム", 9) == 0) // 'item'
            {
                input += 9;
            }
            else if (memcmp(input, "[NUMBER]", 8) == 0 || memcmp(input, "[Number]", 8) == 0)
            {
                input += 8;
            }
            else if (memcmp(input, "[数値", 5) == 0) // 'numerical value'
            {
                input += 5;
                int numberIndex = func_020059b0(input) - 1;
                if (numberIndex >= 0 && numberIndex < 16)
                {
                    int number = customNumbers_[numberIndex];
                    unsigned char digitCapacity = numberLengths_[numberIndex];
                    if (digitCapacity != 0)
                    {
                        unsigned char spareDigits = digitCapacity - GetNumberLength(number);
                        int spaceSizePixels = spareDigits * fontSize;
                        switch (numberAlignments_[numberIndex])
                        {
                        case 0: // left aligned, pad right
                            output += sprintf(output, "%d<W=%d>", number, spaceSizePixels);
                            break;
                        case 1: // right aligned, pad left
                            output += sprintf(output, "<W=%d>%d", spaceSizePixels, number);
                            break;
                        default:
                            output += sprintf(output, "%d", number);
                        }
                    }
                    else
                        output += sprintf(output, "%d", number);
                }
                else
                    errorOccurred = true;
            }
            else
            {
                *output = ch;
                output++;
                input++;
                continue;
            }

            while (*input != ']' && *input != 0)
                input++;
            if (*input == 0)
            {
                output += sprintf(output, "エラー"); // 'error'
                break;
            }
            input++;
            if (errorOccurred)
                output += sprintf(output, "エラー"); // 'error'
            continue;
        }

        if (ch == '<')
        {
            if (memcmp(input, "<SIZE=", 6) == 0)
            {
                // input pointer doesn't get advanced here...?
                unsigned char newSize = func_020059b0(input + 6);
                switch (newSize)
                {
                case 8:
                    fontSize = 8;
                    break;
                case 10:
                    fontSize = 10;
                    break;
                case 12:
                    fontSize = 12;
                    break;
                default:
                    fontSize = argFontSize;
                    break;
                }
            }
            if (memcmp(input, "<SELECT_ITEM>", 13) == 0)
            {
                input += 13;
                GameState* gs = GameState::GetInstance();
                char itemName[0x30] = {0};
                func_020de968(*(short*)((intptr_t)gs + 0x6f9c), itemName);
                if (func_020d4a54(itemName) != 0)
                    output += sprintf(output, itemName);
            }
        }

        unsigned char encodingTestByte = *input;
        if ((encodingTestByte >= 0x81 && encodingTestByte <= 0x9f) || (encodingTestByte >= 0xe0 && encodingTestByte <= 0xea))
            *output++ = *input++;
        *output++ = *input++;
    }
    *output = 0;
}

void TextManager::SubstituteGeneralTags(char* input, char* output)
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
            const char* skippedTags[] =
            {
                "<INN=", "<CHURCH=", "<BANK>", "<SHOP", "RENKIN", NULL
            };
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

            if (CaseInsensitiveDoesStringBeginWith(readCursor, "<PAGE_T="))
            {
                int skipLength = 8;
                pageTParameter_ = func_020059b0(readCursor + skipLength);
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
            if (CaseInsensitiveDoesStringBeginWith(readCursor, "<PAGE>"))
            {
                CopyControlWord(output, ControlWord_Page);
                readCursor += 6;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<AUTO="))
            {
                int skipLength = 6;
                autoParameter_ = func_020059b0(readCursor + skipLength);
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
            if (DoesStringBeginWith(readCursor, "<ADD>"))
            {
                CopyControlWord(output, ControlWord_Add);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<TIME="))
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
                RecordWaitTimeValue(time, waitDurationQueueInsertionIndex_);
                waitDurationQueueInsertionIndex_++;
                CopyControlWord(output, ControlWord_Time);
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<PAD_WAIT>"))
            {
                CopyControlWord(output, ControlWord_PadWait);
                readCursor += 10;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<PAD_T="))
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
                RecordWaitTimeValue(time, waitDurationQueueInsertionIndex_);
                waitDurationQueueInsertionIndex_++;
                CopyControlWord(output, ControlWord_PadT);
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<PAD_WAIT_NOCUR>"))
            {
                CopyControlWord(output, ControlWord_PadWaitNoCursor);
                readCursor += 16;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<WIN_ON>"))
            {
                CopyControlWord(output, ControlWord_WinOn);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<WIN_OFF>"))
            {
                CopyControlWord(output, ControlWord_WinOff);
                readCursor += 9;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<CEN_ON>"))
            {
                CopyControlWord(output, ControlWord_CenOn);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<CEN_OFF>"))
            {
                CopyControlWord(output, ControlWord_CenOff);
                readCursor += 9;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<ALL_RECOVER="))
            {
                int skipLength = 13;
                recoveryFirstFlag_ = (bool)func_020059b0(readCursor + skipLength);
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
                recoverySecondFlag_ = func_020059b0(readCursor + skipLength) != 0;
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
                recoveryAmount_ = func_020059b0(readCursor + skipLength);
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
            if (DoesStringBeginWith(readCursor, "<ST="))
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
                unknownTagSTArray1_[unknownTagSTArrayIndex_] = param1;
                unknownTagSTArray2_[unknownTagSTArrayIndex_] = param2;
                unknownTagSTArrayIndex_++;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<X="))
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
            if (DoesStringBeginWith(readCursor, "<Y="))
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
            if (DoesStringBeginWith(readCursor, "<XY="))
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
            if (DoesStringBeginWith(readCursor, "<W="))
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
            if (DoesStringBeginWith(readCursor, "<H="))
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
            if (DoesStringBeginWith(readCursor, "<WH="))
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
            if (DoesStringBeginWith(readCursor, "<YESNO>"))
            {
                CopyControlWord(output, ControlWord_YesNo);
                readCursor += 7;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<NOYES>"))
            {
                CopyControlWord(output, ControlWord_NoYes);
                readCursor += 7;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<YESNO_NOTSE>"))
            {
                CopyControlWord(output, ControlWord_YesNo_NotSe);
                readCursor += 11; // shouldn't this be a 13?
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<YESNO_NOTSE_IIE>"))
            {
                CopyControlWord(output, ControlWord_YesNo_NotSe_IIE);
                readCursor += 15; // and this a 17?
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<UKEYAME>"))
            {
                CopyControlWord(output, ControlWord_UkeYame);
                readCursor += 9;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<VOICE_VOLUME="))
            {
                int skipLength = 14;
                int voiceVolumeArg = func_020059b0(readCursor + skipLength);
                while (readCursor[skipLength] != '>')
                {
                    if (readCursor[skipLength] == 0)
                        return;
                    skipLength++;
                }
                voiceVolumeTable_[voiceVolumeIndex] = voiceVolumeArg;
                CopyControlWord(output, voiceVolumeIndex + ControlWord_VoiceVolumeBase);
                voiceVolumeIndex++;
                voiceVolumeIndex &= 3;
                readCursor += skipLength + 1;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<SEL_"))
            {
                indexedControl = ControlWord_SelBase;
                char selIndex = readCursor[5] - '0';
                indexedControl += selIndex;
                CopyControlWord(output, indexedControl);
                readCursor += 7;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<LB_"))
            {
                indexedControl = ControlWord_LBBase;
                unsigned short labelIndex = readCursor[4] - 0x40;
                indexedControl += labelIndex;
                CopyControlWord(output, indexedControl);
                readCursor += 6;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<JP_"))
            {
                indexedControl = ControlWord_JPBase;
                unsigned short labelIndex = readCursor[4] - 0x40;
                indexedControl += labelIndex;
                CopyControlWord(output, indexedControl);
                readCursor += 6;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<IF_SP>"))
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
                    isSinglePlayer = true;
                else
                {
                    isSinglePlayer = false;
                    AdvanceTextCursorTo(&readCursor, "<ELSE_SP>", 9);
                }
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<ELSE_SP>"))
            {
                if (!isSinglePlayer)
                    readCursor += 9;
                else
                    AdvanceTextCursorTo(&readCursor, "<END_SP>", 8);
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<END_SP>"))
            {
                readCursor += 8;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<IF_OTOKO>"))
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
                    AdvanceTextCursorTo(&readCursor, "<ELSE_OTOKO>", 12);
                }
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<ELSE_OTOKO>"))
            {
                if (!isMale)
                    readCursor += 12;
                else
                    AdvanceTextCursorTo(&readCursor, "<END_OTOKO>", 11);
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<END_OTOKO>"))
            {
                readCursor += 11;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<IF_OTOKO_HOST>"))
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
                    AdvanceTextCursorTo(&readCursor, "<ELSE_OTOKO_HOST>", 17);
                }
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<ELSE_OTOKO_HOST>"))
            {
                if (!isHostMale)
                    readCursor += 17;
                else
                    AdvanceTextCursorTo(&readCursor, "<END_OTOKO_HOST>", 16);
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<END_OTOKO_HOST>"))
            {
                readCursor += 16;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<IF_SNPC>"))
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
                    AdvanceTextCursorTo(&readCursor, "<ELSE_SNPC>", 11);
                }
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<ELSE_SNPC>"))
            {
                if (!isSupportingNPCPresent)
                    readCursor += 11;
                else
                    AdvanceTextCursorTo(&readCursor, "<END_SNPC>", 10);
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<END_SNPC>"))
            {
                readCursor += 10;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<TURN="))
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
                customNPCRotation_ = angle * 4096.0f;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<QUEST_SE>"))
            {
                CopyControlWord(output, ControlWord_QuestSE);
                readCursor += 10;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<ME_"))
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
            if (DoesStringBeginWith(readCursor, "<SE_"))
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
                short seLookup[2] = { 14, -1 };
                for (; seLookup[i] >= 0; i++)
                {
                    if (seLookupIndex == seLookup[i])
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
            if (DoesStringBeginWith(readCursor, "<QUEST="))
            {
                int skipLength = 7;
                short questID = func_020059b0(readCursor + skipLength);
                maybeQuestID_ = func_02098210(func_020969bc(), questID);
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
            if (DoesStringBeginWith(readCursor, "<QUEST_HAN>"))
            {
                CopyControlWord(output, ControlWord_QuestHan);
                readCursor += 11;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<QUEST_FAILED>"))
            {
                CopyControlWord(output, ControlWord_QuestFailed);
                readCursor += 14;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "</QUEST>"))
            {
                CopyControlWord(output, ControlWord_SlashQuest);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<N_TURN>"))
            {
                CopyControlWord(output, ControlWord_NTurn);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<END_R_TURN>"))
            {
                CopyControlWord(output, ControlWord_EndRTurn);
                readCursor += 12;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<R_TURN>"))
            {
                CopyControlWord(output, ControlWord_RTurn);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<TURN_P>"))
            {
                CopyControlWord(output, ControlWord_TurnP);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<EXC>"))
            {
                CopyControlWord(output, ControlWord_Exclamation);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<QES>"))
            {
                CopyControlWord(output, ControlWord_Question);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<YES>"))
            {
                CopyControlWord(output, ControlWord_Yes);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<NO>"))
            {
                CopyControlWord(output, ControlWord_No);
                readCursor += 4;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<UKE>"))
            {
                CopyControlWord(output, ControlWord_Uke);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<YAME>"))
            {
                CopyControlWord(output, ControlWord_Yame);
                readCursor += 6;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<END>"))
            {
                CopyControlWord(output, ControlWord_End);
                readCursor += 5;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<CLOSE>"))
            {
                CopyControlWord(output, ControlWord_Close);
                readCursor += 7;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<SHAKE>"))
            {
                CopyControlWord(output, ControlWord_Shake);
                readCursor += 7;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<N_WEST>"))
            {
                // can't match this format just yet, need to use an actual string literal
                char nwString[] = "\xea\x43";
                unsigned short nwCharSJIS;
                memcpy(&nwCharSJIS, nwString, 2);
                CopyControlWord(output, nwCharSJIS);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<S_WEST>"))
            {
                char swString[] = "\xea\x44";
                unsigned short swCharSJIS;
                memcpy(&swCharSJIS, swString, 2);
                CopyControlWord(output, swCharSJIS);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<N_EAST>"))
            {
                char neString[] = "\xea\x45";
                unsigned short neCharSJIS;
                memcpy(&neCharSJIS, neString, 2);
                CopyControlWord(output, neCharSJIS);
                readCursor += 8;
                output += 2;
                continue;
            }
            if (DoesStringBeginWith(readCursor, "<S_EAST>"))
            {
                char seString[] = "\xea\x46";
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
            memcpy(output, JPSTRING_UPPER_A, 2);
            output[1] += letterIndex;
            output += 2;
            readCursor++;
            continue;
        }
        if (*readCursor >= 'a' && *readCursor <= 'z')
        {
            char letterIndex = *readCursor - 'a';
            memcpy(output, JPSTRING_LOWER_A, 2);
            output[1] += letterIndex;
            output += 2;
            readCursor++;
            continue;
        }
        if (*readCursor >= '0' && *readCursor <= '9')
        {
            char number = *readCursor - '0';
            memcpy(output, JPSTRING_DIGIT_0, 2);
            output[1] += number;
            output += 2;
            readCursor++;
            continue;
        }

        bool foundSpecialCharacter = false;
        int specialCharIdx = 0;
        char specialCharLookup[] = "-!?[]{}()~,.a";
        char replacementLookup[] = "－！？「」「」（）～、．";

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
        char skippedCharLookup[] = "+*/%&|=:;<>$@#^_" "\\" "\"" "\'" "a";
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

static const int useless_020e880c[] = { 0x74 };

char* TextManager::HandleImmediateTags(char* input)
{
    bool moreTagsToGo = true;
    isNPCTurning_ = true;
    PartyMember* leader = GameState::GetInstance()->GetPartyLeader();
    void* maybeNPC = func_0203e1e0(func_0203d484(), npcID_);
    if (leader != NULL && maybeNPC != NULL)
    {
        Vector3fix playerPos = leader->position_;
        Vector3fix npcPos = func_02040bf4(maybeNPC);
        
        currentNPCRotation_ = fix32ReduceAngle0To2Pi(
            fix32_Atan2(playerPos.x - npcPos.x, playerPos.z - npcPos.z)
        );
        isNPCTurning_ = true;
    }
    npcReactionTimer_ = 0;
    npcReactionInProgress_ = false;
    while (moreTagsToGo)
    {
        if (DoesStringBeginWith(input, "<N_TURN>")) // <N_TURN>
        {
            currentNPCRotation_ = prevNPCRotation_;
            isNPCTurning_ = false;
            input += 8;
            continue;
        }

        if (DoesStringBeginWith(input, "<EXC>"))
        {
            npcReactionTimer_ = 60;
            npcReactionInProgress_ = true;
            npcReactionType_ = 0;
            input += 5;
            func_0205fd8c(data_021086a4, 6, 0);
            continue;
        }

        if (DoesStringBeginWith(input, "<QES>"))
        {
            npcReactionTimer_ = 60;
            npcReactionInProgress_ = true;
            npcReactionType_ = 1;
            input += 5;
            func_0205fd8c(data_021086a4, 28, 0);
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, "<RECT="))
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

        if (CaseInsensitiveDoesStringBeginWith(input, "<WIN>"))
        {
            isBoxVisible_ = false;
            input += 5;
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, "<CEN>"))
        {
            isCentered_ = true;
            input += 5;
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, "<GYOU="))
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
            unknownGyouParameter_ = argument;
            input += tagLength + 1;
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, "<MOJI="))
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

            textHSpacing_ = arg1;
            textVSpacing_ = arg2;
            input += totalTagLength + 1;
            continue;
        }
        
        if (CaseInsensitiveDoesStringBeginWith(input, "<COLOR="))
        {
            int argReadOffset = 7;
            int totalTagLength = 7;
            while (input[totalTagLength] != '>')
            {
                if (input[totalTagLength] == 0)
                    return input + totalTagLength;
                totalTagLength++;
            }

            typedef char JPNColorName[3];
            static const JPNColorName colorNameLookup[10] =
            {
                "白", "茶", "赤", "黄", "緑", "青", "紫", "水", "灰", ""
            };

            static const unsigned short colorValueLookup[10] =
            {
                RGB15(31, 31, 31), RGB15(31, 15, 0), RGB15(31, 0, 0),
                RGB15(31, 31, 0), RGB15(0, 31, 0), RGB15(0, 0, 31),
                RGB15(31, 0, 31), RGB15(0, 31, 31), RGB15(15, 15, 15), 0
            };

            bool outOfTagParameters = false;
            char jpnColorName[3] = {0};
            char jpnColorNameIdx = 0;
            memcpy(jpnColorName, input + argReadOffset, 2);

            for (; colorNameLookup[jpnColorNameIdx][0] != 0; jpnColorNameIdx++)
            {
                if (memcmp(jpnColorName, colorNameLookup[jpnColorNameIdx], 2) != 0)
                    continue;
                textColor_ = colorValueLookup[jpnColorNameIdx];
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
            textColor_ = (argRed >> 3) | ((argGreen >> 3) << 5) | ((argBlue >> 3) << 10);
            input += totalTagLength + 1;
            continue;
        }

        if (CaseInsensitiveDoesStringBeginWith(input, "<SKIP>"))
        {
            unknownSkipTagFlag_ = false;
            input += 6;
            continue;
        }

        moreTagsToGo = false;
    }
    return input;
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

void TextManager::LoadFirstPage(const char* inFullMsg)
{
    if (inFullMsg == NULL)
        return;
    unsigned short* copyDest = fullMessage_;
    totalMessageLength_ = func_020d4a54(inFullMsg);
    memcpy(copyDest, inFullMsg, totalMessageLength_);
    currentPageStartInFull_ = currentPageEndInFull_ = fullMessage_;
    memset(messageGlyphHandles_, 0, 0x140);
    memset(currentPageMessage_, 0, 0x140);
    CopyPage();
}

void TextManager::CopyPage()
{
    messageGlyphHandlesWritePosition_ = 0;
    messageGlyphHandlesTotalWriteCount_ = 0;
    startTextPosition_ = 0;
    currentTextPosition_ = 0;
    unsigned short* source = currentPageStartInFull_;
    unsigned short* dest = currentPageMessage_;

    bool foundNormalGlyph = false;
    while (source != NULL) // probably was intended to be (*source != 0)
    {
        *dest = *source;
        dest++;
        messageGlyphHandlesTotalWriteCount_++;
        if (totalMessageLength_ < source - fullMessage_)
        {
            maybeMasterEnable_ = false;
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
                    messageGlyphHandlesTotalWriteCount_--;
                    source++;
                    currentPageStartInFull_ = source;
                    dest--;
                    continue;
                }
                currentPageEndInFull_ = source;
                break;
            }
            if (IsControlWordJump(*source))
            {
                unsigned short jumpIdx = GetJumpControlIndex(*source) + 0xffd0;
                source = FindControlCharacter(jumpIdx, fullMessage_);
                if (source == NULL)
                {
                    bool old = isUsingBGRenderer_;
                    Cleanup();
                    ResetTextBGLayers();
                    isUsingBGRenderer_ = old;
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
        if (totalMessageLength_ < bytesSearched)
            break;
    }
    return NULL;
}

void TextManager::ComputeSpeaker()
{
    // in jpn version, page messages are formatted as
    // "speaker「message"
    // so identify the speaker by looking until the first open quote「

    unsigned char nameLength = 0;
    unsigned short name[16] = {0};
    unsigned short* searchPtr = currentPageMessage_;
    bool reachedEnd = false;
    offsetPastSpeakerEnd_ = 0;

    bool prevFinishedProcessingSpeaker = finishedProcessingSpeaker_;
    while (true)
    {
        if (IsWordInteractionControl(*searchPtr))
        {
            nameLength = 0;
            offsetPastSpeakerEnd_ = -1;
            speakerNameLength_ = 0;
            hasSpeaker_ = 0;
            reachedEnd = true;
            break;
        }
        if (!IsWordControl(*searchPtr))
        {
            if (memcmp(searchPtr, "「", 2) == 0)
            {
                finishedProcessingSpeaker_ = false;
                break;
            }
            name[nameLength] = *searchPtr;
            nameLength++;
            nameLength &= 15;
        }
        offsetPastSpeakerEnd_++;
        searchPtr++;
    }
    searchPtr++;
    while (true)
    {
        if (IsWordInteractionControl(*searchPtr))
            break;
        if (!IsWordControl(*searchPtr))
        {
            if (memcmp(searchPtr, "」", 2) == 0)
            {
                nameLength = 0;
                offsetPastSpeakerEnd_ = -1;
                speakerNameLength_ = 0;
                hasSpeaker_ = 0;
                finishedProcessingSpeaker_ = prevFinishedProcessingSpeaker;
                reachedEnd = true;
                break;
            }
            if (memcmp(searchPtr, "「", 2) == 0)
                break;
        }
        searchPtr++;
    }

    if (!finishedProcessingSpeaker_ && nameLength != 0)
    {
        unsigned short glyphHandle;
        for (unsigned char i = 0; i < speakerNameLength_; i++)
        {
            glyphHandle = speakerName_[i];
            if (!IsWordControl(glyphHandle))
            {
                RenderGlyph* glyph = &renderGlyphs_[glyphHandle];
                if (glyph->bitAllocationIndex >= 0 && glyph->characterWord != name[i])
                {
                    reachedEnd = true;
                    break;
                }
            }
        }
    }

    if (reachedEnd)
    {
        for (unsigned char i = 0; i < speakerNameLength_; i ++)
            ReleaseGlyphByHandle(10, speakerName_[i]);
        memset(speakerName_, 0xff01, sizeof(speakerName_));
        speakerIdentified_ = false;
    }
    else if (speakerNameLength_ != 0)
    {
        messageGlyphHandlesWritePosition_ = offsetPastSpeakerEnd_;
        startTextPosition_ = offsetPastSpeakerEnd_;
        currentTextPosition_ = offsetPastSpeakerEnd_;
        return;
    }
    
    speakerNameLength_ = 0;
}

void TextManager::ReleaseMainMessageGlyphs()
{
    if (currentPageStartInFull_ == NULL | currentPageEndInFull_ == NULL)
        return;
    if (messageGlyphHandlesWritePosition_ == 0)
        return;
    unsigned short* pIndex;
    for (unsigned int i = startTextPosition_; i < messageGlyphHandlesWritePosition_; i++)
    {
        pIndex = &messageGlyphHandles_[i];
        if (IsWordControl(*pIndex))
            i += GetControlWordNumExtraWords(*pIndex);
        else
        {
            ReleaseGlyphByHandle(12, *pIndex);
            ReleaseGlyphByHandle(6, *pIndex);
        }
    }
    messageGlyphHandlesWritePosition_ = 0;
    messageGlyphHandlesTotalWriteCount_ = 0;
    startTextPosition_ = 0;
    currentTextPosition_ = 0;
}

void TextManager::ReleaseGlyphByHandle(unsigned char fontSize, unsigned short ch)
{
    if (ch >= 0x80)
        return;
    if (IsWordControl(ch))
        return;
    
    RenderGlyph* glyph = &renderGlyphs_[ch];
    if (glyph->bitAllocationIndex < 0)
        return;
    if (glyphRefcounts_[ch] == 0)
        return;
    if (fontSize != glyph->fontSize)
        return;
    int newRefcount = glyphRefcounts_[ch] - 1;
    glyphRefcounts_[ch] = newRefcount;
    if ((newRefcount & 0xff) == 0)
    {
        glyph->Destroy();
        numAllocatedGlyphs_ = (numAllocatedGlyphs_ - 1) & 0x7f;
    }
}

void TextManager::LoadNextPage()
{
    ReleaseMainMessageGlyphs();
    memset(messageGlyphHandles_, 0, 0x140);
    memset(currentPageMessage_, 0, 0x140);
    currentPageStartInFull_ = currentPageEndInFull_ + 1;
    currentPageEndInFull_ = currentPageStartInFull_;
    CopyPage(); // will update currentPageEndInFull_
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
    memset(messageGlyphHandles_, 0, 0x140);
    memset(currentPageMessage_, 0, 0x140);
    currentPageStartInFull_ = currentPageEndInFull_ = newPos;
    CopyPage();
    pauseType_ = 5;
}

int TextManager::MeasureLine(const unsigned short* text) const
{
    if (text == NULL)
        return 0;

    unsigned short word;
    int totalWidth = 0;
    bool furigana = false;
    while (!IsWordControlOrJump(*text))
    {
        word = *text;
        if (IsWordControl(word))
        {
            int numExtraWords = GetControlWordNumExtraWords(word);
            switch (word)
            {
            case ControlWord_Unknown_ff19:
                totalWidth += jpFontSize_;
                break;
            case ControlWord_FullSpace:
                switch (jpFontSize_)
                {
                case 8:
                case 10:
                    totalWidth += jpFontSize_;
                    break;
                case 12:
                    totalWidth += fullSpaceWidth_;
                    break;
                }
                break;
            case ControlWord_HalfSpace:
                totalWidth += jpFontSize_ >> 1;
                break;
            case ControlWord_X:
                if (totalWidth < text[1])
                    totalWidth = text[1];
                break;
            case ControlWord_W:
                totalWidth += text[1];
                break;
            case ControlWord_ActivateFurigana:
                furigana = true;
                break;
            case ControlWord_CloseFurigana:
                furigana = false;
                break;
            }
            text += numExtraWords;
            text++;
        }
        else
        {
            if (furigana)
                text++;
            else
            {
                text++;
                totalWidth += textHSpacing_;
            }
        }
    }
    
    return totalWidth;
}

void TextManager::InternalGetLineCenteringOffsets(int* outXs, int* outYs) const
{
    int middle = boxCenterX_;
    int currentLine;
    const unsigned short* textPtr = currentPageMessage_ + startTextPosition_;
    const unsigned short* textEnd = currentPageMessage_ + currentTextPosition_;

    currentLine = 0;
    outXs[0] = middle - (MeasureLine(textPtr) >> 1);
    outYs[0] = 0;
    textPtr++;
    currentLine++;
    
    while (textPtr != textEnd)
    {
        if (IsWordInteractionControl(*textPtr))
            return;
        if (IsWordControlOrJump(*textPtr))
        {
            textPtr++;
            outXs[currentLine] = middle - (MeasureLine(textPtr) >> 1);
            outYs[currentLine] = 0;
            currentLine++;
        }

        textPtr++;
    }
}

void TextManager::AdvanceLine()
{
    bool moreChars = true;
    int wordSkip = 0;
    unsigned short* wordPtr = messageGlyphHandles_ + startTextPosition_;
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
            ReleaseGlyphByHandle(jpFontSize_, *wordPtr);
            ReleaseGlyphByHandle(12, *wordPtr);
            ReleaseGlyphByHandle(6, *wordPtr);
        }
        wordPtr++;
        wordSkip++;
    }

    startTextPosition_ += wordSkip;
    currentTextPosition_++;
}

void TextManager::CenterTextVertical()
{
    unsigned short* textCursor = currentPageStartInFull_;
    unsigned short* textEnd = currentPageEndInFull_;
    int numLineBreaks = 0;

    while (textCursor != textEnd)
    {
        if (*textCursor == ControlWord_End || 
            *textCursor == ControlWord_PageT ||
            *textCursor == ControlWord_Page)
            break;
        if (*textCursor == ControlWord_LineBreak)
            numLineBreaks++;
        textCursor++;
    }
    int approxHeight = (numLineBreaks - 1) * textVSpacing_ + 12;
    int top = ((192 - approxHeight) >> 1) - 16;
    ConfigureMainTextBox(2, top, 252, 192 - top);
}

void TextManager::PositionOptionDialogue()
{
    short mainX = mainTextBox_.x;
    short mainW = mainTextBox_.width;
    short optionW = dialogueOptions_.textBox_.width;
    short optionH = dialogueOptions_.textBox_.height;
    short mainY = mainTextBox_.y;

    short x = mainX + mainW - optionW;
    if (x < 0)
        x = 0;
       
    short y = mainY - optionH;
    if (y < 0)
        y = 0;
    dialogueOptions_.textBox_.x = x;
    dialogueOptions_.textBox_.y = y;
}

static const unsigned char useless_020e87df[] = {0};

void TextManager::GetBoxShakeOffset(int *outX, int *outY)
{
    *outX = *outY = 0;
    if (!isBoxShakeInProgress_)
        return;
    bgVRAMClearNeeded_ = true;
    maybeFirstGlyphToDraw_ = 0;
    int index = boxShakeTimer_ & 3;

    // note: shake x values are { -2, 0, 0, 0 }
    // and y values are { 0, 0, -3, 0 }
    // but we can't make them local bc of data ordering being a pain

    *outX = s_shakeXValues[index];
    *outY = s_shakeYValues[index];
}

int useless_function_to_emit_missing_rodata()
{
    return useless_020e87f0[0] + useless_020e87fc[0] +
        useless_020e8800[0] + useless_020e8804[0] +
        useless_020e8808[0] + useless_020e880c[0] + 
        useless_020e8810[0] + useless_020e8814[0] +
        useless_020e87df[0] + useless_020e87de[0] +
        useless_020e87dc[0] + useless_020e87dd[0];
}

#endif