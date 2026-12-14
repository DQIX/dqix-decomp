#ifndef jpn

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

// this TU has a ton of string literals not in the string pool as well as 
// rodata of the same length that should really be function local (including
// some rodata that's never used), so a few hacks are needed to force the right
// order. You can safely ignore anything that begins with useless_...
// (and accept my sincerest apologies for this mess)
static const char* const useless_stringOrderingHack[] =
{
    "YESNO_NOTSE_IIE>",
    "PAD_WAIT_NOCUR>",
    "W=", "X=", 
    "ST=", "JP_", "/XR", "NO>", "WH=", "LB_", "XY=", "XR=",
    "ART_", "NOM_", "END>", "QES>", "EXC>", "DAT_", "PLR_", "ADD>", "UKE>",
    "HERO", "YES>", "STR_", "ACC_", "VAL_", "DEF_", "SGL_", "GEN_", "val_",
    "<INN=", "<SHOP", "TURN=", "YAME>", "TIME=", "SIZE=", "ACTOR", "PAGE>", "AUTO=",
    "ACTION", "REFLEX", "QUEST=", "PAD_T=", "CLOSE>", "SHAKE>", "/TITLE", "YESNO>", 
    "NOYES>", "<BANK>", "RENKIN", "LEADER", "INDEF_", "I_NAME", "M_NAME", "TARGET",
    "WIN_ON>", "CEN_ON>", "/QUEST>", "N_TURN>", "R_TURN>", "TURN_P>", "PAGE_T=",
    "WIN_OFF>", "CEN_OFF>", "<CHURCH=", "UKEYAME>", "TMAP_SEC",
    "PAD_WAIT>", "QUEST_SE>", "ADDRESSEE",
    "QUEST_HAN>",
    "END_R_TURN>",
    "YESNO_NOTSE>", "ALL_RECOVER=",
    "QUEST_FAILED>",
};

void useless_function_to_add_missing_rodata()
{
    static const char a = 15, b = 3;
    static const unsigned char c[] = { 0xe0, 0, 0x44 };
    static const unsigned char d[] = { 0x84, 0, 0};
}

extern "C"
{
    // probably atoi
    int func_02005a94(const char*);
    // probably atof
    double func_020055d4(const char*);

    // get language
    int func_0200fb08(GameState*);
    GameResources* func_0200fb8c(GameState*);
    void* func_020100bc(GameState*);
    void* func_020100f8(GameState*);
    // get party data struct?
    unsigned char* func_02010828(GameState*);
    // get total number of player characters, including companions
    // and wifi players. (Q: Does this count Ivor?)
    unsigned char func_02011538(GameState*);

    void func_0202ec84(void*, Vector3fix*, int*, int*);

    void* func_0203dce4(void*, int);
    void* func_0203cf4c();
    Vector3fix func_020406f8(void*);
    void func_02040af0(void*, fix32_t);
    fix32_t func_020409e0(void*);
    fix32_t func_02040a20(void*);

    int func_02046b24(void*);
    int func_02046b60(void*, int);

    int func_020546a8(PartyMember*);
    void func_0205c840(void*);

    void func_0205e944(void*, int);
    // play sound effect?
    void func_0205eaa0(void*, int effect, int);

    void func_0208be94(void*);
    void func_0208beb4(void*);
    void func_0208bf28(void*, int, int);


    // probably get quest manager instance or something?
    void* func_02094d6c();
    int func_020965ac(void*, unsigned char);
    // maybe convert quest ID to real quest ID?
    unsigned char func_020965c0(void*, unsigned char);
    void func_0209c830(void*, int);
    int func_0209ca2c(void*);

    // is overlay loaded
    CBool func_020a18f4(unsigned int);

    int func_020a27c4(void*);

    // based on usage with quests, probably get day/time data
    void func_020cf0fc(int*);
    void func_020cf1a8(int*);

    // alternative strlen implementation
    int func_020d2ff0(const char*);

    void func_ov017_0218b5c0(int, char);
    void func_ov017_0218b5f8(char);
    // heal the party?
    void func_ov017_0218d7b0(GameResources*, void*);
    int func_ov017_021a4e70(GameResources*);
    void func_ov017_021a5ab0(void*);
}

static const short s_yOffsets2[] = { 1, 0, 2, 1 };
static const short s_yOffsets1[] = { 1, 0, 2, 1 };
static const short s_xOffsets1[] = { 0, 1, 1, 2 };
static const short s_xOffsets2[] = { 0, 1, 1, 2 };

extern char data_02109bf4[];
extern char data_02108760[]; // sound effect system?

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
    dialogue->ConfigureTouchRegions(true, -4);
    TextManager::GetInstance()->PositionOptionDialogue();
    dialogue->ConfigureTouchRegions(true, -4);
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
    if (!func_020a18f4(OVERLAY_ID(17)))
        return;
    void* ptr = func_0200fb8c(GameState::GetInstance())->unknown_ptr_array_36fc[0];
    if (ptr == NULL)
        return;
    if (func_02046b24(ptr) == 45 || func_02046b24(ptr) == 42)
        return;
    if (arg != 0)
        return;
    SetMainEnabledLayers(GetMainEnabledLayers() | 0x10);
    ColorEffect_ConfigureAlphaBlend(ADDR_BLDCNT, 1 << 1, 1 << 0, 10, 6);
}

void TextManager::RenderGlyph2D(BGTextUIControl *renderer, RenderGlyph *glyph,
    short x, short preShiftY, unsigned char colorIndex)
{
    if (glyph->baseGlyph == NULL)
        return;

    const char* str = glyph->baseGlyph->tag;
    short y = preShiftY - (short)(bgRenderer_->topTile_ * 8);
    
    unsigned char effects = TextManager::GetInstance()->textEffects_;

    short outX, outY;

    if (effects & 0x80)
    {
        for (unsigned char i = 0; i < 4; i++)
        {
            // x: 0, 1, 1, 2
            // y: 1, 0, 2, 1
            renderer->RenderText(x + s_xOffsets1[i], y + s_yOffsets1[i], str,
                10, 1, &outX, &outY, fontID_);
        }
        renderer->RenderText(x + 1, y + 1, str, 10, colorIndex, &outX, &outY, fontID_);
    }
    else if (effects & 2)
    {
        int shadowX = x + 1, shadowY = y + 1;
        int mainX = x, mainY = y;
        renderer->RenderText(shadowX, shadowY, str, 10, 1, &outX, &outY, fontID_);
        renderer->RenderText(mainX, mainY, str, 10, colorIndex, &outX, &outY, fontID_);
    }
    else
    {
        renderer->RenderText(x, y, str, 10, colorIndex, &outX, &outY, fontID_);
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

    void* npc = func_0203dce4(func_0203cf4c(), npcID_);
    if (npc == NULL)
        return false;

    bool stillInProgress = true;

    func_02040af0(npc, currentNPCRotation_);
    fix32_t targetAngle = func_020409e0(npc);
    fix32_t currentAngle = func_02040a20(npc);
    if (targetAngle == currentAngle)
    {
        isNPCTurning_ = false;
        stillInProgress = false;
    }
    return stillInProgress;
}

bool TextManager::UpdateNPCReaction(unsigned int numTicks)
{
    void* npc = func_0203dce4(func_0203cf4c(), npcID_);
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
            fadeRescaledAlpha_ += numTicks * ((31 << 16) / 60);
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
            fadeRescaledAlpha_ -= numTicks * ((31 << 16) / 60);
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
    pauseType_ = 5;
    LoadNextPage();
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
        if (func_0209ca2c(data_02109bf4) == 0)
            textEffects_ &= ~1;
    }
    else
    {
        if (unknownQuestData_ != NULL && ((unsigned char*)unknownQuestData_)[0xd4] == 2)
            return;

        if (isJinglePlaying_)
        {
            if (func_0209ca2c(data_02109bf4) == 0)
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
    else if (messageGlyphHandlesMainStartOffset_ < currentTextPosition_)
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

    if (fastForward_)
        numTicks = 16;
    if ((textEffects_ & 4) && pauseType_ != 0)
        numTicks = 24;
    int prevCounterValue = highPrecisionTimer_ >> 4;
    highPrecisionTimer_ += numTicks * 16;
    int numLoopIterations = (highPrecisionTimer_ >> 4) - prevCounterValue;
    if (highPrecisionTimer_ >= 0xffffff)
        highPrecisionTimer_ = 0;

    while (numLoopIterations != 0)
    {
        if (messageGlyphHandlesWritePosition_ <= currentTextPosition_)
            return;
        unsigned short word = messageGlyphHandles_[currentTextPosition_];
        if (IsNextCharacterControlAlt(&word))
        {
            int numExtraWords = GetControlWordNumExtraWords(&word);
            if (numExtraWords != 0)
            {
                currentTextPosition_ += numExtraWords;
                currentTextPosition_++;
                continue;
            }
            if (word == ControlWord_End)
            {
                if (textEffects_ & 4)
                    textEffects_ |= 8; // set fade-in in motion
                
                pauseType_ = 0;
                StopVoiceSoundEffect();
                return;
            }
            else if (word == ControlWord_EndRTurn)
            {
                pauseType_ = 0;
                StopVoiceSoundEffect();
                return;
            }
            else if (word == ControlWord_Close)
            {
                pauseType_ = 0;
                StopVoiceSoundEffect();
                Cleanup();
                ResetTextBGLayers();
                return;
            }
            else if (word == ControlWord_Auto)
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
            else if (word == ControlWord_PageT)
            {
                pageTTimer_ = pageTParameter_;
                pauseType_ = 1;
                StopVoiceSoundEffect();
                return;
            }
            else if (word == ControlWord_Page)
            {
                pauseType_ = 1;
                StopVoiceSoundEffect();
                return;
            }
            else if (word == ControlWord_Add)
            {
                pauseType_ = 3;
                StopVoiceSoundEffect();
                return;
            }
            else if (word == ControlWord_AllRecover)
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
                func_ov017_0218d7b0(GetGameResources(), &recoveryData);
                currentTextPosition_++;
                return;
            }
            else if (word == ControlWord_ST)
            {
                int var16 = unknownOtherTagSTArrayIndex_;
                if (var16 >= 0 && var16 < unknownTagSTArrayIndex_)
                {
                    int var17;
                    int var18 = unknownTagSTArray2_[var16];
                    var17 = unknownTagSTArray1_[var16];
                    if (var18 > 0)
                    {
                        func_0205eaa0(data_02108760, 0x65, 0); // heal sound effect
                        if (var18 == 2) // used for "... returns to life" & "is no longer poisoned"
                        {
                            var17 = -1;
                            func_ov017_0218b5c0(1, -1);
                            func_ov017_0218b5f8(-1);
                        }
                    }
                    if (var17 >= 10 && var17 <= 50)
                    {
                        int numTens = (var17 / 10) - 1;
                        if ((numTens >= 0 && numTens <= 3) ? 1 : 0)
                        {
                            func_ov017_0218b5c0(1, numTens);
                            func_ov017_0218b5f8(numTens);
                        }
                        var17 -= (numTens + 1) * 10;
                    }
                    if ((var17 >= 0 && var17 <= 3) ? 1 : 0)
                    {
                        func_ov017_0218b5c0(1, var17);
                        func_ov017_0218b5f8(var17);
                        GameResources* res = GetGameResources();
                        if (func_02046b60(res->unknown_ptr_array_36fc[0], 12) != 0)
                            func_ov017_021a5ab0(res->unknown_ptr_array_371c[0]);
                    }
                }
                unknownOtherTagSTArrayIndex_++;
                currentTextPosition_++;
                return;
            }
            else if (word == ControlWord_Time)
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
            else if (word == ControlWord_PadWait)
            {
                pauseType_ = 2;
                StopVoiceSoundEffect();
                return;
            }
            else if (word == ControlWord_PadT)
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
            else if (word == ControlWord_PadWaitNoCursor)
            {
                isNextPageCursorPresent_ = false;
                pauseType_ = 2;
                StopVoiceSoundEffect();
                return;
            }
            else if (word == ControlWord_WinOn)
            {
                isBoxVisible_ = true;
                bgVRAMClearNeeded_ = true;
            }
            else if (word == ControlWord_WinOff)
            {
                isBoxVisible_ = false;
                bgVRAMClearNeeded_ = true;
            }
            else if (word == ControlWord_CenOn)
            {
                isCentered_ = true;
            }
            else if (word == ControlWord_CenOff)
            {
                isCentered_ = false;
            }
            else if (word == ControlWord_Turn)
            {
                currentNPCRotation_ = customNPCRotation_;
                isNPCTurning_ = true;
                currentTextPosition_++;
                StopVoiceSoundEffect();
                return;
            }
            else if (word == ControlWord_RTurn)
            {
                currentNPCRotation_ = prevNPCRotation_;
                isNPCTurning_ = true;
                currentTextPosition_++;
                StopVoiceSoundEffect();
                return;
            }
            else if (word == ControlWord_TurnP)
            {
                PartyMember* leader = GameState::GetInstance()->GetPartyLeader();
                void* npc = func_0203dce4(func_0203cf4c(), npcID_);
                if (leader != NULL && npc != NULL)
                {
                    Vector3fix leaderPos = leader->position_;
                    Vector3fix npcPos = func_020406f8(npc);
                    currentNPCRotation_ = fix32ReduceAngle0To2Pi(fix32_Atan2(
                        leaderPos.x - npcPos.x, leaderPos.z - npcPos.z
                    ));
                    isNPCTurning_ = true;
                    StopVoiceSoundEffect();
                }
                currentTextPosition_++;
                return;
            }
            else if (word == ControlWord_Exclamation)
            {
                StopVoiceSoundEffect();
                npcReactionTimer_ = 60;
                npcReactionInProgress_ = true;
                npcReactionType_ = 0;
                currentTextPosition_++;
                voiceSoundEffectTimer_ = 0;
                func_0205eaa0(data_02108760, 6, 0);
                return;
            }
            else if (word == ControlWord_Question)
            {
                StopVoiceSoundEffect();
                npcReactionTimer_ = 60;
                npcReactionInProgress_ = true;
                npcReactionType_ = 1;
                currentTextPosition_++;
                voiceSoundEffectTimer_ = 0;
                func_0205eaa0(data_02108760, 28, 0);
                return;
            }
            else if (word == ControlWord_YesNo || word == ControlWord_NoYes ||
                word == ControlWord_YesNo_NotSe || word == ControlWord_YesNo_NotSe_IIE)
            {
                Unknown_02065418(isUsingBGRenderer_);
                int defaultOption = 0;
                if (nextYesNoDefault_ == 1 || word == ControlWord_NoYes)
                    defaultOption = 1;
                nextYesNoDefault_ = 0;
                const char* yesString = GetGameString(GameString_Yes);
                const char* noString = GetGameString(GameString_No);
                // why does the compiler not allow overloading these?
                ::ShowBinaryOptionDialogue(&dialogueOptions_, defaultOption, yesString, noString);
                chosenQuestionResponse_ = defaultOption;
                isDialogueOptionMenuActive_ = true;
                currentQuestionType_ = 0;
                pauseType_ = 6;
                StopVoiceSoundEffect();
                func_0205eaa0(data_02108760, 5, 0);
                bool unknownBool = true;
                GameState* gs = GameState::GetInstance();
                GameResources* res = func_0200fb8c(gs);
                if (gs->unknown_5cc8_ == 2)
                    unknownBool = false;
                if (res != NULL && unknownBool)
                    res->unknown_4354 = 10;
                return;
            }
            else if (word == ControlWord_UkeYame)
            {
                // enable OBJ layer
                DISPCNT = (DISPCNT & ~0x1f00) | ((GetMainEnabledLayers() | 0x10) << 8);
                Unknown_02065418(isUsingBGRenderer_);
                const char* acceptString = GetGameString(GameString_Accept);
                const char* declineString = GetGameString(GameString_Decline);
                ::ShowBinaryOptionDialogue(&dialogueOptions_, 0, acceptString, declineString);
                chosenQuestionResponse_ = 0;
                isDialogueOptionMenuActive_ = true;
                currentQuestionType_ = 1;
                pauseType_ = 6;
                StopVoiceSoundEffect();
                func_0205eaa0(data_02108760, 5, 0);
                GameResources* res = func_0200fb8c(GameState::GetInstance());
                if (res != NULL)
                    res->unknown_4354 = 10;
                return;
            }
            else if (word == ControlWord_QuestSE)
            {
                unsigned short* quest = (unsigned short*)unknownQuestData_;
                if (quest != NULL)
                {
                    quest[0x6d] |= 0x40;
                    func_0208bf28(unknownQuestData_, maybeQuestID_, 0);
                    textEffects_ |= 1;
                    void* quests = func_02094d6c();
                    int var39 = func_020965ac(quests, maybeQuestID_);

                    int maybeDayData[4];
                    int maybeTimeData[3];
                    func_020cf0fc(maybeDayData);
                    func_020cf1a8(maybeTimeData);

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
                    func_0209c830(data_02109bf4, 50);
                }
            }
            else if (word > ControlWord_MEBase && word < ControlWord_MEBase + 21)
            {
                StopVoiceSoundEffect();
                func_0209c830(data_02109bf4, word - ControlWord_MEBase + 49);
                isJinglePlaying_ = true;
                return;
            }
            else if (word >= ControlWord_SEBase - 1 && word <= ControlWord_SEBase + 1)
            {
                int effectID = -1;
                if (word == ControlWord_SEBase)
                    effectID = 14;
                if (effectID >= 0)
                    func_0205eaa0(data_02108760, 14, 0);
            }
            else if (word == ControlWord_Quest)
            {
                short* questData = (short*)unknownQuestData_;
                if (questData != NULL)
                    questData[0x69] = maybeQuestID_;
            }
            else if (word == ControlWord_QuestHan)
            {
                unsigned short* questData = (unsigned short*)unknownQuestData_;
                if (questData != NULL)
                {
                    questData[0x6d] |= 0x200;
                    func_0208be94((void*)unknownQuestData_);
                    textEffects_ |= 1;
                    func_0209c830(data_02109bf4, 51);
                }
            }
            else if (word == ControlWord_QuestFailed)
            {
                unsigned short* questData = (unsigned short*)unknownQuestData_;
                if (questData != NULL)
                {
                    questData[0x6d] |= 0x300;
                    func_0208be94((void*)unknownQuestData_);
                    textEffects_ |= 1;
                    func_0209c830(data_02109bf4, 68);
                }
            }
            else if (word == ControlWord_SlashQuest)
            {
                if (unknownQuestData_ != NULL)
                    func_0208beb4((void*)unknownQuestData_);
            }
            else if (word >= ControlWord_VoiceVolumeBase && word <= ControlWord_VoiceVolumeBase + 3)
            {
                int volume = voiceVolumeTable_[word - ControlWord_VoiceVolumeBase];
                // approximation to map [0, 15] to [0, 127]
                func_0205e944(data_02108760, ((volume * 0x21dd) >> 10) & 0x7f);
            }
            else if (word == ControlWord_Shake)
            {
                isBoxShakeInProgress_ = true;
                boxShakeTimer_ = 30;
            }
        }
        pauseType_ = 5;
        currentTextPosition_++;
        numLoopIterations--;
    }
}

void TextManager::DrawSpeakerName(bool use2D)
{
    if (!hasSpeaker_)
        return;
    BoxGraphics3D* boxHandler = &boxGraphics_;
    int count;
    unsigned short* indices;
    RenderGlyph* glyph;
    int i;
    count = 0;
    indices = NULL;
    if (speakerIdentified_)
    {
        indices = speakerName_;
        count = speakerNameLength_ & 255;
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
        short widthRounding = 8 - (speakerNameWidth_ & 7);
        x += (widthRounding + 18) >> 1;
        y += 5;
        unsigned char fontWidth = GetFontSpaceSize(fontID_);
        for (i = 0; i < count; i++)
        {
            unsigned short code = indices[i];
            if ((code & 0xff00) == 0xff00)
            {
                if (code == ControlWord_End)
                    break;
                if (code == ControlWord_Unknown_ff19)
                {
                    x += fontWidth + 1;
                    continue;
                }
            }
            glyph = &renderGlyphs_[code];
            if (use2D)
                RenderGlyph2D(bgRenderer_, glyph, x, y, 15);
            else
            {
                glyph->SetPosition(x, y, 0);
                glyph->Draw3D(textColor_, 0, 31);
            }
            if (glyph->baseGlyph != NULL)
                x += glyph->baseGlyph->width + 1;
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
    
    if (currentPageStartInFull_ == NULL || currentPageEndInFull_ == NULL)
        return;
    if (messageGlyphHandlesWritePosition_ == 0)
        return;

    DrawDialogueOptions(use2D);

    int currentLine = 0;
    int lineCenteringX[16] = {0};
    int lineCenteringY[16] = {0};

    int alphaSrc = 31, alphaDst = 31;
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

    unsigned short nextWord;
    if (fastForward_)
    {
        nextWord = messageGlyphHandles_[currentTextPosition_];
        if (!IsNextCharacterInteractionControl(&nextWord))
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
        for (int i = 0; i < 16; i++)
        {
            lineCenteringX[i] = textX_ + 12;
            lineCenteringY[i] = textY_;
        }
    }

    RenderGlyph* rglyph;
    
    unsigned char lastGlyphIndex = 0xff;
    unsigned char thisGlyphIndex;
    unsigned int numWords = currentTextPosition_;
    int offsetX, offsetY;
    unsigned int wordIndex = startTextPosition_;
    unsigned int messageStart = messageGlyphHandlesMainStartOffset_;
    if (wordIndex < messageStart)
        wordIndex = messageStart;

    unsigned char spaceSize = GetFontSpaceSize(fontID_);
    offsetY = lineCenteringY[0] - verticalScrollAmount_;
    offsetX = lineCenteringX[0];

    for (; wordIndex < numWords; wordIndex++)
    {
        nextWord = messageGlyphHandles_[wordIndex];
        if (IsNextCharacterControlAlt(&nextWord))
        {
            if (IsNextCharacterInteractionControl(&nextWord))
                break;
            if (nextWord == ControlWord_LineBreak)
            {
                int vSpacing = textVSpacing_;
                offsetX = lineCenteringX[currentLine + 1];
                currentLine++;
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

        rglyph = &renderGlyphs_[nextWord];
        thisGlyphIndex = rglyph->indexInFontFile;
        offsetX += GetFontGlyphKerning(lastGlyphIndex, thisGlyphIndex, fontID_);
        lastGlyphIndex = thisGlyphIndex;

        if (use2D)
        {
            if (maybeFirstGlyphToDraw_ <= wordIndex)
                RenderGlyph2D(bgRenderer_, rglyph, offsetX, offsetY + 2, 15);
        }
        else if (unknown_19ce_)
        {
            if (lastFrameTextPosition_ != currentTextPosition_)
            {
                unsigned char* staging = (unsigned char*)AllocateVRAMStagingMemory(256 * 96 / 2);
                if (staging != NULL)
                {
                    unsigned char i; // cursed
                    unsigned int vramOffset = textureArena_->GetImageVRAMOffset();
                    unsigned char fontIndex = fontID_;
                    const VarWidthGlyph* glyph = rglyph->baseGlyph;
                    if (glyph != NULL)
                    {
                        unsigned char effects = TextManager::GetInstance()->textEffects_;
                        if (effects & 0x80)
                        {
                            for (i = 0; i < 4; i++)
                            {                                
                                short baseX = offsetX;
                                short baseY = offsetY - 116;
                                BlitGlyphTo4BitPixelBuffer(s_xOffsets2[i] + baseX, s_yOffsets2[i] + baseY, 
                                    glyph, staging, 256, 96, 15, fontIndex);
                            }
                            short baseX = offsetX;
                            short baseY = offsetY - 116;
                            BlitGlyphTo4BitPixelBuffer(baseX + 1, baseY + 1, glyph, staging,
                                256, 96, 15, fontIndex);
                        }
                        else if (effects & 2)
                        {
                            short baseY = offsetY - 116;
                            short baseX = offsetX;
                            BlitGlyphTo4BitPixelBuffer(baseX + 1, baseY + 1, glyph, staging, 256, 96, 15, fontIndex);
                            BlitGlyphTo4BitPixelBuffer(baseX, baseY, glyph, staging, 256, 96, 15, fontIndex);
                        }
                        else
                        {
                            short baseX = offsetX;
                            short baseY = offsetY - 116;
                            BlitGlyphTo4BitPixelBuffer(baseX, baseY, glyph, staging, 256, 96, 15, fontIndex);
                        }
                    }
                    StageMemoryToVRAM(VRAMSubregion_TextureImage, staging, vramOffset, 256 * 96 / 2, true, false);
                    FreeVRAMStagingMemory(staging);
                }
            }
        }
        else if (objRenderer_ != NULL)
        {
            const char* tag = rglyph->GetGlyphTag();
            objRenderer_->DrawText(0, offsetX, offsetY - 116, tag, 15, fontID_);
        }
        else
        {
            rglyph->SetPosition(offsetX, offsetY, 0);
            rglyph->Draw3D(textColor_, pViewport, alphaDst);
        }

        if (rglyph->baseGlyph != NULL)
            offsetX += rglyph->baseGlyph->width + 1;
    }

    DrawBlinkingNextPageCursor(use2D);
    maybeFirstGlyphToDraw_ = numWords;

    if (!unknown_19ce_)
        return;

    if (textureArena_ == NULL)
        return;
    
    unsigned int imageVRAMOffsetDiv8 = textureArena_->textureImageHandle_ << 16;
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
    void* npc = func_0203dce4(func_0203cf4c(), npcID_);
    if (npc == NULL || !npcReactionInProgress_)
        return;
    GameResources* res = GetGameResources();
    void* maybeCamera = func_020100bc(GameState::GetInstance());
    Vector3fix worldPos = func_020406f8(npc);
    
    int pixelX, pixelY;
    func_0202ec84(maybeCamera, &worldPos, &pixelX, &pixelY);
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
    unknownPtr = (unsigned char*)func_020100f8(gs);
    res = func_0200fb8c(gs);
    if (questionType != 1 && confirmYesNoWithL_)
    {
        if (unknownPtr != NULL)
        {
            if ((unknownPtr[0x244] & 2) || !func_020a27c4(unknownPtr))
                confirmPressed |= g_keyManager.TestKeysPressed(KEY_L);
        }
        else
            confirmPressed |= g_keyManager.TestKeysPressed(KEY_L);
    }

    bool unknownCondition = false;
    if (gs->unknown_5cc8_ == 2)
        unknownCondition = true;
    if (!unknownCondition && res != NULL && !func_ov017_021a4e70(res))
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
        &ProcessUkeYameInput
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
            func_0205eaa0(data_02108760, 1, 0);
        SubmitQuestionResponse(ControlWord_Yes, currentPageEndInFull_);
        dialogueOptions_.Destroy();
        bgVRAMClearNeeded_ = true;
        maybeFirstGlyphToDraw_ = 0;
        break;
    case 1: // no
        if (!silentYesNo && !silentNo)
            func_0205eaa0(data_02108760, 1, 0);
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
        func_0205eaa0(data_02108760, 1, 0);
        SubmitQuestionResponse(ControlWord_Uke, currentPageEndInFull_);
        dialogueOptions_.Destroy();
        bgVRAMClearNeeded_ = true;
        maybeFirstGlyphToDraw_ = 0;
        break;
    case 1: // decline (yame)
        func_0205eaa0(data_02108760, 1, 0);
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

bool TextManager::IsNextCharacterInteractionControl(const void *input) const
{
    unsigned short word;
    memcpy(&word, input, 2);
    if (word >= 0xff01 && word <= 0xff0d)
        return true;
    return false;
}

bool TextManager::IsNextCharacterControlOrJump(const void* input) const
{
    unsigned short word;
    memcpy(&word, input, 2);
    if (word >= 0xff01 && word <= 0xff18)
        return true;
    if (IsControlWordJump(word))
        return true;
    return false;
}

void TextManager::AllocateMessageGlyphHandlesSingleStep()
{
    if (currentPageStartInFull_ == NULL || currentPageEndInFull_ == NULL || 
        messageGlyphHandlesTotalWriteCount_ <= messageGlyphHandlesWritePosition_)
        return;

    while (messageGlyphHandlesWritePosition_ < messageGlyphHandlesTotalWriteCount_)
    {
        char* srcCursor = currentPageMessage_ + currentPageMessageReadPosition_;
        unsigned short* dstCursor = messageGlyphHandles_ + messageGlyphHandlesWritePosition_;

        unsigned short control;
        memcpy(&control, srcCursor, 2);
        if (IsNextCharacterControlAlt(&control))
        {
            *dstCursor = control;
            currentPageMessageReadPosition_ += 2;
            messageGlyphHandlesWritePosition_++;
            int numExtraWords = GetControlWordNumExtraWords(&control);
            memcpy(dstCursor + 1, srcCursor + 2, numExtraWords * 2);
            currentPageMessageReadPosition_ += numExtraWords * 2;
            messageGlyphHandlesWritePosition_ += numExtraWords;
            continue;
        }

        if (!finishedProcessingSpeaker_)
        {
            hasSpeaker_ = true;
            if (offsetPastSpeakerEnd_ <= 0)
                hasSpeaker_ = false;
            if (memcmp(srcCursor, "//", 2) == 0)
            {
                if (speakerNameLength_ == 0)
                    hasSpeaker_ = false;
                else
                {
                    short widthAlignPadding = 8 - (speakerNameWidth_ & 7);
                    speakerTextBox_.width = speakerNameWidth_ + 18 + widthAlignPadding;
                    speakerTextBox_.height = 22;
                    finishedProcessingSpeaker_ = true;
                }
                speakerIdentified_ = true;
            }
        }

        VarWidthGlyph* glyph = GetNextFontGlyph(srcCursor, fontID_);
        int glyphIdx = GetNextFontGlyphIndex(srcCursor, fontID_);
        if (glyph != NULL && glyphIdx >= 0)
        {
            int glyphAllocIdx = GetAllocatedGlyphHandle(glyph);
            currentPageMessageReadPosition_ += glyph->tagLength;
            if (glyphAllocIdx < 0)
            {
                unsigned short newAllocIdx = AllocateTextGlyph(glyphIdx, glyph, fontID_);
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
                speakerNameLength_ &= 0x3f;
            }
            *dstCursor = allocIdx16;
            if (glyphRefcounts_[allocIdx16] < 255)
                glyphRefcounts_[allocIdx16]++;
        }
        else
        {
            char nextCh = *srcCursor;
            if (!finishedProcessingSpeaker_ && nextCh == ' ')
            {
                speakerName_[speakerNameLength_] = ControlWord_Unknown_ff19;
                speakerNameLength_++;
                speakerNameLength_ &= 0x3f;
            }
            *dstCursor = ControlWord_Unknown_ff19;
            currentPageMessageReadPosition_++;
        }
        messageGlyphHandlesWritePosition_++;
    }

    if (!finishedProcessingSpeaker_)
    {
        speakerNameLength_++;
        speakerNameLength_ &= 0x3f;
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
    while (loopCounter > 0)
    {
        AllocateMessageGlyphHandlesSingleStep();
        if (loopCounter != 0)
            loopCounter--;
    }
}

void TextManager::ProcessTextContinuation(const char* message)
{
    ReleaseMainMessageGlyphs();
    memset(fullMessage_, 0, 0x960);
    char* bufferA = scratchBufferA_;
    char* bufferB = scratchBufferB_;
    SubstituteValueTags(message, bufferA);
    SubstituteUnsupportedCharacters(bufferA, bufferB, fontID_);
    SubstituteConditionals(bufferB, bufferA, fontID_);
    SubstituteNamesAndArticles(bufferA, bufferB, fontID_);
    SubstituteCaps(bufferB, bufferA, fontID_);
    SubstituteControlTags(bufferA, bufferB);
    LoadFirstPage(bufferB, 227);
    pauseType_ = 5;
}

static void CapitalizeSection(char* str, int numChars)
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

static CBool DoesTextStartWithVowel(const Noun* noun, const char* text, int fontType)
{
    if (noun != NULL && noun->startsWithVowel_)
        return true;

    if (text == NULL)
        return false;

    VarWidthGlyph* glyph = GetNextFontGlyph(text, fontType);
    if (glyph != NULL)
        return glyph->isVowel;
    else
        return false;
}

static CBool DoesTextStartWithFrenchVowel(const Noun* noun, const char* text, int fontType)
{
    if (noun != NULL && !noun->specialVowelBehavior_)
        return noun->startsWithVowel_;

    VarWidthGlyph* glyph = GetNextFontGlyph(text, fontType);
    if (glyph != NULL)
    {
        if (glyph->isVowel)
            return true;
        char ch = *text;
        const char* nextText = text + glyph->tagLength;
        if (ch == 'h')
        {
            VarWidthGlyph* nextGlyph = GetNextFontGlyph(nextText, fontType);
            if (nextGlyph != NULL && nextGlyph->isVowel)
                return !DoesTextStartWithVowel(noun, nextText + nextGlyph->tagLength, fontType);
        }
        else if (ch == 'y')
        {
            return !DoesTextStartWithVowel(noun, nextText, fontType);
        }
    }
    return false;
}

// Checks if it ends with upper or lower case s, x, z or eszett
static CBool DoesGermanTextEndWithSLike(const char* text)
{
    if (func_0200fb08(GameState::GetInstance()) == 3)
    {
        char regularCharacters[] = "sSxXzZ";

        char eszett[] = "<ss>";

        int length = func_020d2ff0(text);
        if (length != 0)
        {
            char lastChar = text[length - 1];
            for (const char* regularChar = regularCharacters; *regularChar != 0; regularChar++)
            {
                char ch = *regularChar;
                if (ch == 0)
                    break;
                if (ch == lastChar)
                    return true;
            }

            if (length >= 4 && memcmp(text + (length - 4), eszett, 4) == 0)
                return true;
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
    VarWidthGlyph* glyph = GetNextFontGlyph(input, fontIndex);
    if (glyph == NULL || !glyph->unk_5_bit_7)
        return;
    CapitalizeSection(output, glyph->tagLength);
}

static int GetNextNumberInString(const char* str)
{
    while (*str != 0)
    {
        if (*str >= '0' && *str <= '9')
            return func_02005a94(str);
        str++;
    }
    return 0;
}

static void ProcessVALTag(const char* input, char** ppOutput, TextManager* manager, int index)
{
    int lookupIndex = GetNextNumberInString(input);
    
    int value = manager->customNumbers_[lookupIndex - 1];
    int totalWidth = manager->numberLengths_[lookupIndex - 1];
    int alignment = manager->numberAlignments_[lookupIndex - 1];

    if (totalWidth != 0)
    {
        int padding = totalWidth * 8 - MeasureNumberTextWidth(0, value);
        switch (alignment)
        {
        case 0: // left aligned, pad right
            *ppOutput += sprintf(*ppOutput, "%d<W=%d>", value, padding);
            break;
        case 1: // right aligned, pad left
            *ppOutput += sprintf(*ppOutput, "<W=%d>%d", padding, value);
            break;
        default:
            *ppOutput += sprintf(*ppOutput, "%d", value);
            break;
        }
    }
    else
    {
        *ppOutput += sprintf(*ppOutput, "%d", value);
    }
}

typedef void(*PFNProcessVALTag)(const char*, char**, TextManager*, int);

struct ValueTagProcessor
{
    const char* tag;
    PFNProcessVALTag callback;
};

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
                static const ValueTagProcessor valTagLookup[] =
                {
                    { "val_", &ProcessVALTag },
                    { "VAL_", &ProcessVALTag },
                    { NULL, NULL }
                };

                bool processedTag = false;
                const ValueTagProcessor* candidate;
                const char* tagInterior = input + 1;
                for (candidate = valTagLookup; candidate->tag != NULL; candidate++)
                {
                    if (!DoesStringBeginWith(tagInterior, candidate->tag))
                        continue;
                    if (candidate->callback != NULL)
                    {
                        int valueIndex = 0;
                        int tagPrefixLength = func_020d2ff0(candidate->tag);
                        char digit = tagInterior[tagPrefixLength];
                        if (digit >= '1' && digit <= '9')
                            valueIndex = func_02005a94(tagInterior + tagPrefixLength) - 1;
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

        VarWidthGlyph* glyph = GetNextFontGlyph(input, fontType);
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

        memcpy(output, "< >", 3);
        input++;
        output += 3;
    }

    *output = *input;
}

static int TextConditional_SinglePlayerMode(GameState* state, TextManager*, int)
{
    const unsigned char* partyData = func_02010828(state);
    unsigned char totalSize = func_02011538(state);
    if (partyData[0xf7c] == totalSize) // the party accounts for all chars: single player
        return 0;
    return 1;
}

static int TextConditional_HostMale(GameState* state, TextManager*, int)
{
    PartyMember* hero = state->GetPartyMemberByIndex(0);
    if (hero != NULL)
    {
        return hero->partyMemberStats_->gender_;
    }
    return 0;
}

static int TextConditional_AddresseeMale(GameState* state, TextManager*, int)
{
    PartyMember* protag = state->GetCartridgeProtagonist();
    if (protag != NULL)
    {
        return protag->partyMemberStats_->gender_;
    }
    return 0;
}

static int TextConditional_HeroMale(GameState* state, TextManager*, int)
{
    PartyMember* hero = state->GetPartyMemberByIndex(0);
    if (hero != NULL)
    {
        return hero->partyMemberStats_->gender_;
    }
    return 0;
}

static int TextConditional_LeaderMale(GameState* state, TextManager*, int)
{
    PartyMember* leader = state->GetPartyLeader();
    if (leader != NULL)
    {
        return leader->partyMemberStats_->gender_;
    }
    return 0;
}

static int TextConditional_FemaleParty(GameState* state, TextManager*, int)
{
    const unsigned char* partyData = func_02010828(state);
    for (int i = 0; i < partyData[0xf7c]; i++)
    {
        const unsigned char* memberList = partyData + 0xf78;
        PartyMember* member = state->GetPartyMemberByIndex(memberList[i]);
        if (member != NULL)
        {
            if (member->partyMemberStats_->gender_ == 0) // male
                return 1; // not all-female
        }
    }
    return 0;
}

static int TextConditional_Solo(GameState* state, TextManager* mgr, int)
{
    char partySize = mgr->partySize_;
    if (partySize < 0)
        partySize = func_02010828(state)[0xf7c];
    if (partySize != 1)
        return 1;
    return 0;
}

static int TextConditional_SoloHost(GameState* state, TextManager*, int)
{
    char hostPartySize = 0;
    for (int i = 1; i < 4; i++)
    {
        PartyMember* companion = state->GetCompanionByIndex(i);
        if (companion != NULL && func_020546a8(companion) == 0)
            hostPartySize++;
    }
    hostPartySize++;
    if (hostPartySize != 1)
        return 1;
    return 0;
}

static int TextConditional_Alone(GameState* state, TextManager* mgr, int)
{
    unsigned char* partyData = func_02010828(state);
    char numAlive = mgr->numAlivePlayers_;
    if (numAlive < 0)
    {
        numAlive = 0;
        for (int i = 0; i < partyData[0xf7c]; i++)
        {
            PartyMember* pm = state->GetPartyMemberByIndex(*(partyData + 0xf78 + i));
            if (pm == NULL)
                continue;
            const char* status = (const char*)pm->unknown_ptr_130;
            if (*(unsigned int*)status & 1)
                continue;
            if (*(unsigned short*)(status + 4) == 0)
                continue;
            numAlive++;
        }
    }
    if (numAlive != 1)
        return 1;
    return 0;
}

static int TextConditional_Value1Single(GameState*, TextManager* mgr, int) { return (mgr->customNumbers_[0] == 1) ? 0 : 1; }
static int TextConditional_Value2Single(GameState*, TextManager* mgr, int) { return (mgr->customNumbers_[1] == 1) ? 0 : 1; }
static int TextConditional_Value3Single(GameState*, TextManager* mgr, int) { return (mgr->customNumbers_[2] == 1) ? 0 : 1; }
static int TextConditional_Value4Single(GameState*, TextManager* mgr, int) { return (mgr->customNumbers_[3] == 1) ? 0 : 1; }
static int TextConditional_Value5Single(GameState*, TextManager* mgr, int) { return (mgr->customNumbers_[4] == 1) ? 0 : 1; }

static int TextConditional_Item1PluraleTantum(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->items_[0];
    if (noun != NULL)
    {
        if (noun->pluraleTantum_)
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_Monster1PluraleTantum(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->monsters_[0];
    if (noun != NULL)
    {
        if (noun->pluraleTantum_)
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_Item1Gender(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->items_[0];
    if (noun != NULL)
        return noun->gender_;
    return 0;
}

static int TextConditional_Monster1Gender(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->monsters_[0];
    if (noun != NULL)
        return noun->gender_;
    return 0;
}

static int TextConditional_Action1Gender(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->actions_[0];
    if (noun != NULL)
        return noun->gender_;
    return 0;
}

static int TextConditional_Actor1Gender_MF(GameState*, TextManager* mgr, int)
{
    // This is expected to be a binary predicate but in principle could be
    // called on a neuter noun and still return 2. This might break something?
    Noun* noun = mgr->actors_[0];
    if (noun != NULL)
        return noun->gender_;
    return 0;
}

static int TextConditional_Actor1Gender(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->actors_[0];
    if (noun != NULL)
        return noun->gender_;
    return 0;
}

static int TextConditional_Target1Gender(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->targets_[0];
    if (noun != NULL)
        return noun->gender_;
    return 0;
}

static int TextConditional_TargetParty(GameState*, TextManager* mgr, int)
{
    if (mgr->maybeIsTargetParty_)
        return 0;
    return 1;
}

static int TextConditional_ActorParty(GameState*, TextManager* mgr, int)
{
    if (mgr->maybeIsActorParty_)
        return 0;
    return 1;
}

static int TextConditional_ActorIsTarget(GameState*, TextManager* mgr, int)
{
    Noun* actor = mgr->actors_[0];
    Noun* target = mgr->targets_[0];
    if (actor != NULL && target != NULL)
    {
        if (actor == target)
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_ActorIsPerson(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->actors_[0];
    if (noun != NULL)
    {
        if (noun->isPerson_)
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_TargetIsPerson(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->targets_[0];
    if (noun != NULL)
    {
        if (noun->isPerson_)
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_TargetSingle(GameState*, TextManager* mgr, int)
{
    if (mgr->maybeMultipleTargets_)
        return 1;
    return 0;
}

static int TextConditional_TargetMixed(GameState*, TextManager* mgr, int)
{
    if (mgr->maybeTargetingMultipleGroups_)
        return 0;
    return 1;
}

static int TextConditional_HeroStartsWithFrenchVowel(GameState* state, TextManager*, int fontIndex)
{
    PartyMember* hero = state->GetPartyMemberByIndex(0);
    if (hero != NULL)
    {
        if (DoesTextStartWithFrenchVowel(NULL, hero->baseStats_->name, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_CartridgeProtagonistStartsWithFrenchVowel(GameState* state, TextManager*, int fontIndex)
{
    PartyMember* protag = state->GetCartridgeProtagonist();
    if (protag != NULL)
    {
        if (DoesTextStartWithFrenchVowel(NULL, protag->baseStats_->name, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_PartyLeaderStartsWithFrenchVowel(GameState* state, TextManager*, int fontIndex)
{
    PartyMember* leader = state->GetPartyLeader();
    if (leader != NULL)
    {
        if (DoesTextStartWithFrenchVowel(NULL, leader->baseStats_->name, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_Item1StartsWithFrenchVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->items_[0];
    if (noun != NULL)
    {
        if (DoesTextStartWithFrenchVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_Item2StartsWithFrenchVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->items_[1];
    if (noun != NULL)
    {
        if (DoesTextStartWithFrenchVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_MonsterStartsWithFrenchVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->monsters_[0];
    if (noun != NULL)
    {
        if (DoesTextStartWithFrenchVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_VocationStartsWithFrenchVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->vocation_;
    if (noun != NULL)
    {
        if (DoesTextStartWithFrenchVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_ActorStartsWithFrenchVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->actors_[0];
    if (noun != NULL)
    {
        if (DoesTextStartWithFrenchVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_TargetStartsWithFrenchVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->targets_[0];
    if (noun != NULL)
    {
        if (DoesTextStartWithFrenchVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_Value1SingleFrench(GameState*, TextManager* mgr, int)
{
    if (mgr->customNumbers_[0] != 0 && mgr->customNumbers_[0] != 1)
        return 1;
    return 0;
}

static int TextConditional_Value2SingleFrench(GameState*, TextManager* mgr, int)
{
    if (mgr->customNumbers_[1] != 0 && mgr->customNumbers_[1] != 1)
        return 1;
    return 0;
}

static int TextConditional_Value3SingleFrench(GameState*, TextManager* mgr, int)
{
    if (mgr->customNumbers_[2] != 0 && mgr->customNumbers_[2] != 1)
        return 1;
    return 0;
}

static int TextConditional_Value4SingleFrench(GameState*, TextManager* mgr, int)
{
    if (mgr->customNumbers_[3] != 0 && mgr->customNumbers_[3] != 1)
        return 1;
    return 0;
}

static int TextConditional_Value5SingleFrench(GameState*, TextManager* mgr, int)
{
    if (mgr->customNumbers_[4] != 0 && mgr->customNumbers_[4] != 1)
        return 1;
    return 0;
}

static int TextConditional_HeroStartsWithVowel(GameState* state, TextManager*, int fontIndex)
{
    // is this a bug? I don't think this tag is ever used so it doesn't come up
    PartyMember* hero = state->GetCartridgeProtagonist();
    if (hero != NULL)
    {
        if (DoesTextStartWithVowel(NULL, hero->baseStats_->name, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_PartyLeaderStartsWithVowel(GameState* state, TextManager*, int fontIndex)
{
    PartyMember* leader = state->GetPartyLeader();
    if (leader != NULL)
    {
        if (DoesTextStartWithVowel(NULL, leader->baseStats_->name, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_Item1StartsWithVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->items_[0];
    if (noun != NULL)
    {
        if (DoesTextStartWithVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_MonsterStartsWithVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->monsters_[0];
    if (noun != NULL)
    {
        if (DoesTextStartWithVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_VocationStartsWithVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->vocation_;
    if (noun != NULL)
    {
        if (DoesTextStartWithVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_ActorStartsWithVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->actors_[0];
    if (noun != NULL)
    {
        if (DoesTextStartWithVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_TargetStartsWithVowel(GameState*, TextManager* mgr, int fontIndex)
{
    Noun* noun = mgr->targets_[0];
    if (noun != NULL)
    {
        if (DoesTextStartWithVowel(noun, noun->singularName_, fontIndex))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_ItemEndsInSLikeGerman(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->items_[0];
    if (noun != NULL)
    {
        if (DoesGermanTextEndWithSLike(noun->singularName_))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_MonsterEndsInSLikeGerman(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->monsters_[0];
    if (noun != NULL)
    {
        if (DoesGermanTextEndWithSLike(noun->singularName_))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_ActorEndsInSLikeGerman(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->actors_[0];
    if (noun != NULL)
    {
        if (DoesGermanTextEndWithSLike(noun->singularName_))
            return 0;
        return 1;
    }
    return 0;
}

static int TextConditional_TargetEndsInSLikeGerman(GameState*, TextManager* mgr, int)
{
    Noun* noun = mgr->targets_[0];
    if (noun != NULL)
    {
        if (DoesGermanTextEndWithSLike(noun->singularName_))
            return 0;
        return 1;
    }
    return 0;
}

// Takes a string of form
// .....[match]....[open]....[close]
// and cuts out [open]....[close] in place
// (no square brackets in the actual string)
// Returns a pointer past the end of [match].
// if open == close then only [open] will be cut out
static char* RemoveTextBetweenTags(char* input, const char* match, const char* open, const char* close)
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

static void BuildConditionTag(const ConditionProcessor::TagWordSet& words, char* out)
{
    static const TagWord tagWordLookup[] = 
    {
        "ACTION", "ACTOR", "CONSONANT", "ELSE",
        "ENDIF", "F", "FEMALE", "FR", "FR VAL_1",
        "FR VAL_2", "FR VAL_3", "FR VAL_4", 
        "HERO", "HOST", "I", "I1", "I2", "IF",
        "LAST_LETTER", "LEADER", "M", "MALE",
        "MFN", "MIXED", "N", "NAME", "NAME1", "NOT",
        "PARTY", "PLR", "PLRNOUN", "PR", "S_DE",
        "S_DE_ACTOR", "S_DE_TARGET", "S_I", "S_M",
        "SING", "SING VAL_1", "SING VAL_2", "SING VAL_3",
        "SING VAL_4", "SING VAL_5", "SOLO", "SP",
        "TARGET", "VOCATION", "VOWEL", "ADDRESSEE",
        "ALONE", "SOLOHOST", "FR VAL_5",
    };

    if (words.indices[0] < 0)
        return;

    char stringBuilder[48] = {0};
    const char* indexPtr = words.indices;
    for (int i = 0; i < 4; i++)
    {
        if (*indexPtr < 0)
            break;
        if (i != 0)
            strcat(stringBuilder, "_");
        strcat(stringBuilder, tagWordLookup[*indexPtr]);
        indexPtr++;
    }
    sprintf(out, "<%s>", stringBuilder);
}

void TextManager::SubstituteConditionals(char *input, char *output, unsigned char fontType)
{
    GameState* gameState = GameState::GetInstance();
    while (true)
    {
        char nextChar = *input;
        if (nextChar == '\0')
            break;
        
        if (nextChar == '<' && CaseInsensitiveDoesStringBeginWith(input, "<IF_") && GetTextTagEnd(input) != NULL)
        {
            static const ConditionProcessor conditionalLookup[] = {
                    // <IF_SP><ELSE_NOT_SP><ENDIF_SP>
                { {{ 17, 44, -1, -1 }, { 3, 27, 44, -1 }, { -1, -1, -1, -1 },
                   { 4, 44, -1, -1 }}, &TextConditional_SinglePlayerMode },

                    // <IF_HOST_MALE><ELSE_HOST_NOT_MALE><ENDIF_HOST_MALE>
                { {{ 17, 13, 21, -1 }, { 3, 13, 27, 21 }, { -1, -1, -1, -1 },
                   { 4, 13, 21, -1 }}, &TextConditional_HostMale },

                    // <IF_ADDRESSEE_MALE><ELSE_ADDRESSEE_NOT_MALE><ENDIF_ADDRESSEE_MALE>
                { {{ 17, 48, 21, -1 }, { 3, 48, 27, 21 }, { -1, -1, -1, -1 },
                   { 4, 48, 21, -1 }}, &TextConditional_AddresseeMale },

                    // <IF_HERO_MALE><ELSE_HERO_NOT_MALE><ENDIF_HERO_MALE>
                { {{ 17, 12, 21, -1 }, { 3, 12, 27, 21 }, { -1, -1, -1, -1 },
                   { 4, 12, 21, -1 }}, &TextConditional_HeroMale },

                    // <IF_MALE><ELSE_NOT_MALE><ENDIF_MALE>
                { {{ 17, 21, -1, -1 }, { 3, 27, 21, -1 }, { -1, -1, -1, -1 },
                   { 4, 21, -1, -1 }}, &TextConditional_LeaderMale },

                    // <IF_FEMALE_PARTY><ELSE_NOT_FEMALE_PARTY><ENDIF_FEMALE_PARTY>
                { {{ 17, 6, 28, -1 }, { 3, 27, 6, 28 }, { -1, -1, -1, -1 },
                   { 4, 6, 28, -1 }}, &TextConditional_FemaleParty },

                    // <IF_SOLO><ELSE_NOT_SOLO><ENDIF_SOLO>
                { {{ 17, 43, -1, -1 }, { 3, 27, 43, -1 }, { -1, -1, -1, -1 },
                   { 4, 43, -1, -1 }}, &TextConditional_Solo },

                    // <IF_SOLOHOST><ELSE_NOT_SOLOHOST><ENDIF_SOLOHOST>
                { {{ 17, 50, -1, -1 }, { 3, 27, 50, -1 }, { -1, -1, -1, -1 },
                   { 4, 50, -1, -1 }}, &TextConditional_SoloHost },

                    // <IF_ALONE><ELSE_NOT_ALONE><ENDIF_ALONE>
                { {{ 17, 49, -1, -1 }, { 3, 27, 49, -1 }, { -1, -1, -1, -1 },
                   { 4, 49, -1, -1 }}, &TextConditional_Alone },

                    // <IF_SING VAL_1><ELSE_NOT_SING><ENDIF_SING>
                { {{ 17, 38, -1, -1 }, { 3, 27, 37, -1 }, { -1, -1, -1, -1 },
                   { 4, 37, -1, -1 }}, &TextConditional_Value1Single },

                    // <IF_SING VAL_2><ELSE_NOT_SING><ENDIF_SING>
                { {{ 17, 39, -1, -1 }, { 3, 27, 37, -1 }, { -1, -1, -1, -1 },
                   { 4, 37, -1, -1 }}, &TextConditional_Value2Single },

                    // <IF_SING VAL_3><ELSE_NOT_SING><ENDIF_SING>
                { {{ 17, 40, -1, -1 }, { 3, 27, 37, -1 }, { -1, -1, -1, -1 },
                   { 4, 37, -1, -1 }}, &TextConditional_Value3Single },

                    // <IF_SING VAL_4><ELSE_NOT_SING><ENDIF_SING>
                { {{ 17, 41, -1, -1 }, { 3, 27, 37, -1 }, { -1, -1, -1, -1 },
                   { 4, 37, -1, -1 }}, &TextConditional_Value4Single },

                    // <IF_SING VAL_5><ELSE_NOT_SING><ENDIF_SING>
                { {{ 17, 42, -1, -1 }, { 3, 27, 37, -1 }, { -1, -1, -1, -1 },
                   { 4, 37, -1, -1 }}, &TextConditional_Value5Single },

                    // <IF_I_NAME_PLRNOUN><ELSE_NOT_PLRNOUN><ENDIF_PLRNOUN>
                { {{ 17, 14, 25, 30 }, { 3, 27, 30, -1 }, { -1, -1, -1, -1 },
                   { 4, 30, -1, -1 }}, &TextConditional_Item1PluraleTantum },

                    // <IF_I_NAME1_PLRNOUN><ELSE_NOT_PLRNOUN><ENDIF_PLRNOUN> (same as above)
                { {{ 17, 14, 26, 30 }, { 3, 27, 30, -1 }, { -1, -1, -1, -1 },
                   { 4, 30, -1, -1 }}, &TextConditional_Item1PluraleTantum },

                    // <IF_M_NAME_PLRNOUN><ELSE_NOT_PLRNOUN><ENDIF_PLRNOUN>
                { {{ 17, 20, 25, 30 }, { 3, 27, 30, -1 }, { -1, -1, -1, -1 },
                   { 4, 30, -1, -1 }}, &TextConditional_Monster1PluraleTantum },

                    // <IF_I_NAME_M><IF_I_NAME_F><IF_I_NAME_N><ENDIF_I_NAME_MFN>
                { {{ 17, 14, 25, 20 }, { 17, 14, 25, 5 }, { 17, 14, 25, 24 },
                   { 4, 14, 25, 22 }}, &TextConditional_Item1Gender },

                    // <IF_M_NAME_M><IF_M_NAME_F><IF_M_NAME_N><ENDIF_M_NAME_MFN>
                { {{ 17, 20, 25, 20 }, { 17, 20, 25, 5 }, { 17, 20, 25, 24 },
                   { 4, 20, 25, 22 }}, &TextConditional_Monster1Gender },

                    // <IF_ACTION_M><IF_ACTION_F><IF_ACTION_N><ENDIF_ACTION>
                { {{ 17, 0, 20, -1 }, { 17, 0, 5, -1 }, { 17, 0, 24, -1 },
                   { 4, 0, -1, -1 }}, &TextConditional_Action1Gender },

                    // <IF_ACTOR_MALE><ELSE_ACTOR_NOT_MALE><ENDIF_ACTOR_MALE>
                { {{ 17, 1, 21, -1 }, { 3, 1, 27, 21 }, { -1, -1, -1, -1 },
                   { 4, 1, 21, -1 }}, &TextConditional_Actor1Gender_MF },

                    // <IF_ACTOR_M><IF_ACTOR_F><IF_ACTOR_N><ENDIF_ACTOR_MFN>
                { {{ 17, 1, 20, -1 }, { 17, 1, 5, -1 }, { 17, 1, 24, -1 },
                   { 4, 1, 22, -1 }}, &TextConditional_Actor1Gender },

                    // <IF_TARGET_M><IF_TARGET_F><IF_TARGET_N><ENDIF_TARGET_MFN>
                { {{ 17, 45, 20, -1 }, { 17, 45, 5, -1 }, { 17, 45, 24, -1 },
                   { 4, 45, 22, -1 }}, &TextConditional_Target1Gender },

                    // <IF_TARGET_PARTY><ELSE_TARGET_NOT_PARTY><ENDIF_TARGET_PARTY>
                { {{ 17, 45, 28, -1 }, { 3, 45, 27, 28 }, { -1, -1, -1, -1 },
                   { 4, 45, 28, -1 }}, &TextConditional_TargetParty },

                    // <IF_ACTOR_PARTY><ELSE_ACTOR_NOT_PARTY><ENDIF_ACTOR_PARTY>
                { {{ 17, 1, 28, -1 }, { 3, 1, 27, 28 }, { -1, -1, -1, -1 },
                   { 4, 1, 28, -1 }}, &TextConditional_ActorParty },

                    // <IF_ACTOR_TARGET><ELSE_ACTOR_NOT_TARGET><ENDIF_ACTOR_TARGET>
                { {{ 17, 1, 45, -1 }, { 3, 1, 27, 45 }, { -1, -1, -1, -1 },
                   { 4, 1, 45, -1 }}, &TextConditional_ActorIsTarget },

                    // <IF_ACTOR_PR><ELSE_ACTOR_NOT_PR><ENDIF_ACTOR_PR>
                { {{ 17, 1, 31, -1 }, { 3, 1, 27, 31 }, { -1, -1, -1, -1 },
                   { 4, 1, 31, -1 }}, &TextConditional_ActorIsPerson },

                    // <IF_TARGET_PR><ELSE_TARGET_NOT_PR><ENDIF_TARGET_PR>
                { {{ 17, 45, 31, -1 }, { 3, 45, 27, 31 }, { -1, -1, -1, -1 },
                   { 4, 45, 31, -1 }}, &TextConditional_TargetIsPerson },

                    // <IF_TARGET_SING><ELSE_TARGET_PLR><ENDIF_TARGET>
                { {{ 17, 45, 37, -1 }, { 3, 45, 29, -1 }, { -1, -1, -1, -1 },
                   { 4, 45, -1, -1 }}, &TextConditional_TargetSingle },

                    // <IF_TARGET_MIXED><ELSE_TARGET_NOT_MIXED><ENDIF_TARGET_MIXED>
                { {{ 17, 45, 23, -1 }, { 3, 45, 27, 23 }, { -1, -1, -1, -1 },
                   { 4, 45, 23, -1 }}, &TextConditional_TargetMixed },

                    // <IF_VOWEL_FR_HERO><ELSE_CONSONANT_FR_HERO><ENDIF_VOWEL_FR_HERO>
                { {{ 17, 47, 7, 12 }, { 3, 2, 7, 12 }, { -1, -1, -1, -1 },
                   { 4, 47, 7, 12 }}, &TextConditional_HeroStartsWithFrenchVowel },

                    // <IF_VOWEL_FR_ADDRESSEE><ELSE_CONSONANT_FR_ADDRESSEE><ENDIF_VOWEL_FR_ADDRESSEE>
                { {{ 17, 47, 7, 48 }, { 3, 2, 7, 48 }, { -1, -1, -1, -1 },
                   { 4, 47, 7, 48 }}, &TextConditional_CartridgeProtagonistStartsWithFrenchVowel },

                    // <IF_VOWEL_FR_LEADER><ELSE_CONSONANT_FR_LEADER><ENDIF_VOWEL_FR_LEADER>
                { {{ 17, 47, 7, 19 }, { 3, 2, 7, 19 }, { -1, -1, -1, -1 },
                   { 4, 47, 7, 19 }}, &TextConditional_PartyLeaderStartsWithFrenchVowel },

                    // <IF_VOWEL_FR_I><ELSE_CONSONANT_FR_I><ENDIF_VOWEL_FR_I>
                { {{ 17, 47, 7, 14 }, { 3, 2, 7, 14 }, { -1, -1, -1, -1 },
                   { 4, 47, 7, 14 }}, &TextConditional_Item1StartsWithFrenchVowel },

                    // <IF_VOWEL_FR_I1><ELSE_CONSONANT_FR_I><ENDIF_VOWEL_FR_I> (same as above)
                { {{ 17, 47, 7, 15 }, { 3, 2, 7, 14 }, { -1, -1, -1, -1 },
                   { 4, 47, 7, 14 }}, &TextConditional_Item1StartsWithFrenchVowel },

                    // <IF_VOWEL_FR_I2><ELSE_CONSONANT_FR_I><ENDIF_VOWEL_FR_I>
                { {{ 17, 47, 7, 16 }, { 3, 2, 7, 14 }, { -1, -1, -1, -1 },
                   { 4, 47, 7, 14 }}, &TextConditional_Item2StartsWithFrenchVowel },

                    // <IF_VOWEL_FR_M><ELSE_CONSONANT_FR_M><ENDIF_VOWEL_FR_M>
                { {{ 17, 47, 7, 20 }, { 3, 2, 7, 20 }, { -1, -1, -1, -1 },
                   { 4, 47, 7, 20 }}, &TextConditional_MonsterStartsWithFrenchVowel },

                    // <IF_VOWEL_FR_VOCATION><ELSE_CONSONANT_FR_VOCATION><ENDIF_VOWEL_FR_VOCATION>
                { {{ 17, 47, 7, 46 }, { 3, 2, 7, 46 }, { -1, -1, -1, -1 },
                   { 4, 47, 7, 46 }}, &TextConditional_VocationStartsWithFrenchVowel },

                    // <IF_VOWEL_FR_ACTOR><ELSE_CONSONANT_FR_ACTOR><ENDIF_VOWEL_FR_ACTOR>
                { {{ 17, 47, 7, 1 }, { 3, 2, 7, 1 }, { -1, -1, -1, -1 },
                   { 4, 47, 7, 1 }}, &TextConditional_ActorStartsWithFrenchVowel },

                    // <IF_VOWEL_FR_TARGET><ELSE_CONSONANT_FR_TARGET><ENDIF_VOWEL_FR_TARGET>
                { {{ 17, 47, 7, 45 }, { 3, 2, 7, 45 }, { -1, -1, -1, -1 },
                   { 4, 47, 7, 45 }}, &TextConditional_TargetStartsWithFrenchVowel },

                    // <IF_SING_FR VAL_1><ELSE_NOT_SING_FR><ENDIF_SING_FR>
                { {{ 17, 37, 8, -1 }, { 3, 27, 37, 7 }, { -1, -1, -1, -1 },
                   { 4, 37, 7, -1 }}, &TextConditional_Value1SingleFrench },

                    // <IF_SING_FR VAL_2><ELSE_NOT_SING_FR><ENDIF_SING_FR>
                { {{ 17, 37, 9, -1 }, { 3, 27, 37, 7 }, { -1, -1, -1, -1 },
                   { 4, 37, 7, -1 }}, &TextConditional_Value2SingleFrench },

                    // <IF_SING_FR VAL_3><ELSE_NOT_SING_FR><ENDIF_SING_FR>
                { {{ 17, 37, 10, -1 }, { 3, 27, 37, 7 }, { -1, -1, -1, -1 },
                   { 4, 37, 7, -1 }}, &TextConditional_Value3SingleFrench },

                    // <IF_SING_FR VAL_4><ELSE_NOT_SING_FR><ENDIF_SING_FR>
                { {{ 17, 37, 11, -1 }, { 3, 27, 37, 7 }, { -1, -1, -1, -1 },
                   { 4, 37, 7, -1 }}, &TextConditional_Value4SingleFrench },

                    // <IF_SING_FR VAL_5><ELSE_NOT_SING_FR><ENDIF_SING_FR>
                { {{ 17, 37, 51, -1 }, { 3, 27, 37, 7 }, { -1, -1, -1, -1 },
                   { 4, 37, 7, -1 }}, &TextConditional_Value5SingleFrench },

                    // <IF_VOWEL_HERO><ELSE_CONSONANT_HERO><ENDIF_VOWEL_HERO>
                { {{ 17, 47, 12, -1 }, { 3, 2, 12, -1 }, { -1, -1, -1, -1 },
                   { 4, 47, 12, -1 }}, &TextConditional_HeroStartsWithVowel },

                    // <IF_VOWEL_LEADER><ELSE_CONSONANT_LEADER><ENDIF_VOWEL_LEADER>
                { {{ 17, 47, 19, -1 }, { 3, 2, 19, -1 }, { -1, -1, -1, -1 },
                   { 4, 47, 19, -1 }}, &TextConditional_PartyLeaderStartsWithVowel },

                    // <IF_VOWEL_I><ELSE_CONSONANT_I><ENDIF_VOWEL_I>
                { {{ 17, 47, 14, -1 }, { 3, 2, 14, -1 }, { -1, -1, -1, -1 },
                   { 4, 47, 14, -1 }}, &TextConditional_Item1StartsWithVowel },

                    // <IF_VOWEL_M><ELSE_CONSONANT_M><ENDIF_VOWEL_M>
                { {{ 17, 47, 20, -1 }, { 3, 2, 20, -1 }, { -1, -1, -1, -1 },
                   { 4, 47, 20, -1 }}, &TextConditional_MonsterStartsWithVowel },

                    // <IF_VOWEL_VOCATION><ELSE_CONSONANT_VOCATION><ENDIF_VOWEL_VOCATION>
                { {{ 17, 47, 46, -1 }, { 3, 2, 46, -1 }, { -1, -1, -1, -1 },
                   { 4, 47, 46, -1 }}, &TextConditional_VocationStartsWithVowel },

                    // <IF_VOWEL_ACTOR><ELSE_CONSONANT_ACTOR><ENDIF_VOWEL_ACTOR>
                { {{ 17, 47, 1, -1 }, { 3, 2, 1, -1 }, { -1, -1, -1, -1 },
                   { 4, 47, 1, -1 }}, &TextConditional_ActorStartsWithVowel },

                    // <IF_VOWEL_TARGET><ELSE_CONSONANT_TARGET><ENDIF_VOWEL_TARGET>
                { {{ 17, 47, 45, -1 }, { 3, 2, 45, -1 }, { -1, -1, -1, -1 },
                   { 4, 47, 45, -1 }}, &TextConditional_TargetStartsWithVowel },

                    // <IF_LAST_LETTER_S_I><ELSE_NOT_LAST_LETTER_S_I><ENDIF_LAST_LETTER_S_I>
                { {{ 17, 18, 35, -1 }, { 3, 27, 18, 35 }, { -1, -1, -1, -1 },
                   { 4, 18, 35, -1 }}, &TextConditional_ItemEndsInSLikeGerman },

                    // <IF_LAST_LETTER_S_M><ELSE_NOT_LAST_LETTER_S_M><ENDIF_LAST_LETTER_S_M>
                { {{ 17, 18, 36, -1 }, { 3, 27, 18, 36 }, { -1, -1, -1, -1 },
                   { 4, 18, 36, -1 }}, &TextConditional_MonsterEndsInSLikeGerman },

                    // <IF_LAST_LETTER_S_DE_ACTOR><ELSE_NOT_LAST_LETTER_S_DE_ACTOR><ENDIF_LAST_LETTER_S_DE_ACTOR>
                { {{ 17, 18, 33, -1 }, { 3, 27, 18, 33 }, { -1, -1, -1, -1 },
                   { 4, 18, 33, -1 }}, &TextConditional_ActorEndsInSLikeGerman },

                    // <IF_LAST_LETTER_S_DE_TARGET><ELSE_NOT_LAST_LETTER_S_DE_TARGET><ENDIF_LAST_LETTER_S_DE_TARGET>
                { {{ 17, 18, 34, -1 }, { 3, 27, 18, 34 }, { -1, -1, -1, -1 },
                   { 4, 18, 34, -1 }}, &TextConditional_TargetEndsInSLikeGerman },

                { {{ -1, -1, -1, -1 }, { -1, -1, -1, -1 }, { -1, -1, -1, -1 },
                   { -1, -1, -1, -1 }}, NULL }
            };

            char* inputNoSkip = input;
            for (const ConditionProcessor* condition = conditionalLookup; condition->callback != NULL; condition++)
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

    *output = 0;
}

static void ConvertHeroTag(const char* input, char** output, TextManager* mgr, int)
{
    PartyMember* hero = GameState::GetInstance()->GetPartyMemberByIndex(0);
    if (hero == NULL)
        return;
    
    // silly matching hack
    BaseCombatStats* stats = *(BaseCombatStats* volatile*)&hero->baseStats_;
    *output += sprintf(*output, stats->name);
}

static void ConvertLeaderTag(const char* input, char** output, TextManager* mgr, int)
{
    PartyMember* leader = GameState::GetInstance()->GetPartyLeader();
    if (leader == NULL)
        return;
    
    // silly matching hack
    BaseCombatStats* stats = *(BaseCombatStats* volatile*)&leader->baseStats_;
    *output += sprintf(*output, stats->name);
}

static void ConvertAddresseeTag(const char* input, char** output, TextManager* mgr, int)
{
    PartyMember* addressee = GameState::GetInstance()->GetCartridgeProtagonist();
    if (addressee == NULL)
        return;
    
    // silly matching hack
    BaseCombatStats* stats = *(BaseCombatStats* volatile*)&addressee->baseStats_;
    *output += sprintf(*output, stats->name);
}

static void ConvertTmapSecTag(const char* input, char** output, TextManager* mgr, int)
{
    int index = GetNextNumberInString(input) - 1;
    char* source = mgr->tmapSecStrings_[index];
    if (source == NULL)
        return;
    *output += sprintf(*output, source);
}

static void ConvertStrTag(const char* input, char** output, TextManager* mgr, int)
{
    int index = GetNextNumberInString(input) - 1;
    char* source = mgr->customStrings_[index];
    if (source == NULL)
        return;
    *output += sprintf(*output, source);
}

struct NameTagProcessor
{
    const char* tag;
    void (*callback)(const char*, char**, TextManager*, int);
};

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
                static const NameTagProcessor nameTagLookup[] =
                {
                    { "HERO", &ConvertHeroTag },
                    { "LEADER", &ConvertLeaderTag },
                    { "ADDRESSEE", &ConvertAddresseeTag },
                    { "TMAP_SEC", &ConvertTmapSecTag },
                    { "STR_", &ConvertStrTag },
                    { "SIZE=", NULL },
                    { NULL, NULL }
                };
                
                bool matchedTag = false;
                char* tagInterior = input + 1;
                for (const NameTagProcessor* candidate = nameTagLookup; candidate->tag != NULL; candidate++)
                {
                    if (!DoesStringBeginWith(tagInterior, candidate->tag))
                        continue;
                    if (candidate->callback != NULL)
                    {
                        int numeric = 0;
                        int numberOffsetInTag = func_020d2ff0(candidate->tag);
                        if (tagInterior[numberOffsetInTag] >= '1' && tagInterior[numberOffsetInTag] <= '9')
                            numeric = func_02005a94(tagInterior + numberOffsetInTag) - 1;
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

                GrammarTagProcessingData grammarTags[] =
                {
                    { "DEF_", 0, 0 },
                    { "INDEF_", 0, 1 },
                    { "ART_", 1, 1 },
                    { "SGL_", 2, 0 },
                    { "PLR_", 2, 1 },
                    { "NOM_", 3, 0 },
                    { "GEN_", 3, 1 },
                    { "DAT_", 3, 2 },
                    { "ACC_", 3, 3 },
                    { "I_NAME", 4, -1 },
                    { "M_NAME", 5, -1 },
                    { "ACTOR", 6, -1 },
                    { "TARGET", 7, -1 },
                    { "ACTION", 8, -1 },
                    { "REFLEX", 9, -1 },
                    { NULL, -1, -1 },
                };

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
                        nounIndex = func_02005a94(tagInterior) - 1;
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
                        noun = items_[nounIndex];
                        break;
                    case 5:
                        noun = monsters_[nounIndex];
                        break;
                    case 6:
                        noun = actors_[nounIndex];
                        break;
                    case 7:
                        noun = targets_[nounIndex];
                        break;
                    case 8:
                        noun = actions_[nounIndex];
                        break;
                    case 9:
                        noun = reflex_;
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
                output += sprintf(output, "error");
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

void TextManager::SubstituteCaps(char *input, char *output, unsigned char fontID)
{
    while (true)
    {
        if (*input == 0)
            break;

        if (*input == '<')
        {
            const char* tagEnd = GetTextTagEnd(input);
            if (tagEnd != NULL && memcmp(input + 1, "CAP>", 4) == 0)
            {
                input = (char*)tagEnd + 1;
                VarWidthGlyph* glyph = GetNextFontGlyph(input, fontID);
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

static int ReadNumbersInTag(const char* text, int* output, int readCount)
{
    for (int i = 0; i < readCount; i++)
    {
        // if this sees anything that isn't a number the loop just ends without
        // doing anything else
        if (*text != 0 && ((*text >= '0' && *text <= '9') || *text == '-'))
        {
            output[i] = func_02005a94(text);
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

static int ConvertPageTTag(char** ppOutput, char* tagExtras)
{
    int duration;
    ReadNumbersInTag(tagExtras, &duration, 1);
    TextManager::GetInstance()->pageTParameter_ = duration;
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_PageT;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertPageTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Page;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertAutoTag(char** ppOutput, char* tagExtras)
{
    int value;
    ReadNumbersInTag(tagExtras, &value, 1);
    TextManager::GetInstance()->autoParameter_ = value;
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Auto;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertAddTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Add;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertTimeTag(char** ppOutput, char* tagExtras)
{
    int duration;
    ReadNumbersInTag(tagExtras, &duration, 1);
    TextManager::GetInstance()->RecordWaitTimeValue(duration);
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Time;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertPadWaitTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_PadWait;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertPadTTag(char** ppOutput, char* tagExtras)
{
    int duration;
    ReadNumbersInTag(tagExtras, &duration, 1);
    TextManager::GetInstance()->RecordWaitTimeValue(duration);
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_PadT;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertPadWaitNoCursorTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_PadWaitNoCursor;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertWinOnTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_WinOn;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertWinOffTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_WinOff;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertCenOnTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_CenOn;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertCenOffTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_CenOff;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertAllRecoverTag(char** ppOutput, char* tagExtras)
{
    int params[3];
    ReadNumbersInTag(tagExtras, params, 3);
    TextManager* mgr = TextManager::GetInstance();
    unsigned short healAmount = params[2];
    bool firstFlag = (bool)params[0];
    bool secondFlag = (bool)params[1];
    mgr->recoveryFirstFlag_ = firstFlag;
    mgr->recoverySecondFlag_ = secondFlag;
    mgr->recoveryAmount_ = healAmount;
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_AllRecover;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertSTTag(char** ppOutput, char* tagExtras)
{
    int params[2];
    ReadNumbersInTag(tagExtras, params, 2);
    TextManager* mgr = TextManager::GetInstance();
    int secondArg = params[1];
    mgr->unknownTagSTArrayIndex_ %= 4;
    mgr->unknownTagSTArray1_[mgr->unknownTagSTArrayIndex_] = params[0];
    mgr->unknownTagSTArray2_[mgr->unknownTagSTArrayIndex_] = secondArg;
    mgr->unknownTagSTArrayIndex_++;

    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_ST;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertYesNoTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_YesNo;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertNoYesTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_NoYes;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertYesNoNotSeTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_YesNo_NotSe;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertYesNoNotSeIIETag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_YesNo_NotSe_IIE;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertUkeYameTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_UkeYame;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertLBTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_LBBase;
    controlWord += (unsigned short)(tagExtras[0] - 0x40);
    unsigned short copySource = controlWord;
    memcpy(dest, &copySource, 2);
    return 2;
}

static int ConvertJPTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_JPBase;
    controlWord += (unsigned short)(tagExtras[0] - 0x40);
    unsigned short copySource = controlWord;
    memcpy(dest, &copySource, 2);
    return 2;
}

static int ConvertTurnTag(char** ppOutput, char* tagExtras)
{
    float angles[1];

    for (int i = 0; i < 1; i++)
    {
        if (*tagExtras != 0 && *tagExtras >= '0' && *tagExtras <= '9')
        {
            angles[i] = (float)func_020055d4(tagExtras);

            while (true)
            {
                if (*tagExtras == 0)
                    break;
                if (*tagExtras == ',' || *tagExtras == '>')
                {
                    tagExtras++;
                    break;
                }
                tagExtras++;
            }
        }
    }

    TextManager* mgr = TextManager::GetInstance();
    mgr->customNPCRotation_ = 4096.0f * angles[0];
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Turn;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertQuestSETag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_QuestSE;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertQuestTag(char** ppOutput, char* tagExtras)
{
    int internalQuestNumber;
    ReadNumbersInTag(tagExtras, &internalQuestNumber, 1);
    unsigned char converted = func_020965c0(func_02094d6c(), internalQuestNumber);
    TextManager::GetInstance()->maybeQuestID_ = converted;
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Quest;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertQuestHanTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_QuestHan;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertQuestFailedTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_QuestFailed;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertSlashQuestTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_SlashQuest;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertNTurnTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_NTurn;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertEndRTurnTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_EndRTurn;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertRTurnTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_RTurn;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertTurnPTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_TurnP;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertExclamationTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Exclamation;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertQuestionTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Question;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertYesTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Yes;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertNoTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_No;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertUkeTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Uke;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertYameTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Yame;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertEndTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_End;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertCloseTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Close;
    memcpy(dest, &controlWord, 2);
    return 2;
}

static int ConvertShakeTag(char** ppOutput, char* tagExtras)
{
    char* dest = *ppOutput;
    unsigned short controlWord = ControlWord_Shake;
    memcpy(dest, &controlWord, 2);
    return 2;
}

struct ControlTagProc
{
    const char* tag;
    int (*callback)(char**, char*);
};

static const char useless_020e7e18[] = { 0x74, 0, 0, 0 };
static const char useless_020e7e20[] = { 6, 0, 0, 0 };
static const char s_shakeXValues[] = { -2, 0, 0, 0 };
// s_shakeYValues = { 0, 0, -3, 0 } is below the next function,
// because heap sort is being mean :(
static const char useless_020e7e14[] = { 0, 0, 0x1f, 0 };

void TextManager::SubstituteControlTags(char* argInput, char* argOutput)
{
    if (argInput == NULL || argOutput == NULL)
        return;

    char* output = argOutput; // create local copy so can pass by reference
    char* input = HandleImmediateTags(argInput);
    unknown_19d4_ = true;
    unsigned short voiceVolumeIdx = 0;
    unsigned short finalControlWord;

    while (true)
    {
        if (*input == 0)
            break;

        if ((input[0] == '\\' && input[1] == 'n') || (input[0] == '\r' && input[1] == '\n'))
        {
            unsigned short controlWord = ControlWord_LineBreak;
            memcpy(output, &controlWord, 2);
            output += 2;
            input += 2;
            continue;
        }

        if (input[0] == '\n')
        {
            unsigned short controlWord = ControlWord_LineBreak;
            memcpy(output, &controlWord, 2);
            output += 2;
            input += 1;
            continue;
        }

        if (input[0] == '<')
        {
            char* tagEnd = GetTextTagEnd(input);
            if (tagEnd != NULL)
            {
                static const ControlTagProc controlTagLookup[] = 
                {
                    { "PAGE_T=", &ConvertPageTTag },
                    { "PAGE>", &ConvertPageTag },
                    { "AUTO=", &ConvertAutoTag },
                    { "ADD>", &ConvertAddTag },
                    { "TIME=", &ConvertTimeTag },
                    { "PAD_WAIT>", &ConvertPadWaitTag },
                    { "PAD_T=", &ConvertPadTTag },
                    { "PAD_WAIT_NOCUR>", &ConvertPadWaitNoCursorTag },
                    { "WIN_ON>", &ConvertWinOnTag },
                    { "WIN_OFF>", &ConvertWinOffTag },
                    { "CEN_ON>", &ConvertCenOnTag },
                    { "CEN_OFF>", &ConvertCenOffTag },
                    { "ALL_RECOVER=", &ConvertAllRecoverTag },
                    { "ST=", &ConvertSTTag },
                    { "YESNO>", &ConvertYesNoTag },
                    { "NOYES>", &ConvertNoYesTag },
                    { "YESNO_NOTSE>", &ConvertYesNoNotSeTag },
                    { "YESNO_NOTSE_IIE>", &ConvertYesNoNotSeIIETag },
                    { "UKEYAME>", &ConvertUkeYameTag },
                    { "LB_", &ConvertLBTag },
                    { "JP_", &ConvertJPTag },
                    { "TURN=", &ConvertTurnTag },
                    { "QUEST_SE>", &ConvertQuestSETag },
                    { "QUEST=", &ConvertQuestTag },
                    { "QUEST_HAN>", &ConvertQuestHanTag },
                    { "QUEST_FAILED>", &ConvertQuestFailedTag },
                    { "/QUEST>", &ConvertSlashQuestTag },
                    { "N_TURN>", &ConvertNTurnTag },
                    { "END_R_TURN>", &ConvertEndRTurnTag },
                    { "R_TURN>", &ConvertRTurnTag },
                    { "TURN_P>", &ConvertTurnPTag },
                    { "EXC>", &ConvertExclamationTag },
                    { "QES>", &ConvertQuestionTag },
                    { "YES>", &ConvertYesTag },
                    { "NO>", &ConvertNoTag },
                    { "UKE>", &ConvertUkeTag },
                    { "YAME>", &ConvertYameTag },
                    { "END>", &ConvertEndTag },
                    { "CLOSE>", &ConvertCloseTag },
                    { "SHAKE>", &ConvertShakeTag },
                    { NULL, NULL }
                };

                char* comparison = input + 1;
                bool matchedTag = false;
                for (const ControlTagProc* proc = controlTagLookup; proc->tag != NULL && proc->callback != NULL; proc++)
                {
                    if (!CaseInsensitiveDoesStringBeginWith(comparison, proc->tag))
                        continue;
                    char* tagParams = comparison + func_020d2ff0(proc->tag);
                    int writeLength = proc->callback(&output, tagParams);
                    output += writeLength;
                    input = tagEnd + 1;
                    matchedTag = true;
                    break;
                }

                if (matchedTag)
                    continue;

                const char* facilityLookup[6] =
                {
                    "<INN=", "<CHURCH=", "<BANK>", "<SHOP", "RENKIN", NULL
                };
                for (const char** loopFacility = facilityLookup; *loopFacility != NULL; loopFacility++)
                {
                    if (!DoesStringBeginWith(input, *loopFacility))
                        continue;
                    while (*input != '>')
                        input++;
                    input++;
                    break;
                }

                if (DoesStringBeginWith(input, "<VOICE_VOLUME="))
                {
                    int tagLength = 14;
                    int voiceVolume = func_02005a94(input + 14);
                    
                    while (input[tagLength] != '>')
                    {
                        if (input[tagLength] == 0)
                            return;
                        tagLength++;
                    }
                    voiceVolumeTable_[voiceVolumeIdx] = voiceVolume;
                    unsigned short controlWord = ControlWord_VoiceVolumeBase + voiceVolumeIdx;
                    memcpy(output, &controlWord, 2);
                    input += tagLength + 1;
                    output += 2;
                    voiceVolumeIdx++;
                    voiceVolumeIdx &= 3;
                    continue;
                }

                if (DoesStringBeginWith(input, "<ME_"))
                {
                    int tagLength = 4;
                    int meParam = func_02005a94(input + 4);
                    while (input[tagLength] != '>')
                    {
                        if (input[tagLength] == 0)
                            return;
                        tagLength++;
                    }
                    unsigned short controlWord = ControlWord_MEBase + meParam;
                    memcpy(output, &controlWord, 2);
                    input += tagLength + 1;
                    output += 2;
                    continue;
                }

                if (DoesStringBeginWith(input, "<SE_"))
                {
                    int tagLength = 4;
                    int seLookupIndex = func_02005a94(input + 4);
                    while (input[tagLength] != '>')
                    {
                        if (input[tagLength] == 0)
                            return;
                        tagLength++;
                    }
                    unsigned short controlWord = ControlWord_SEBase;
                    unsigned short i = 0;
                    
                    short seLookup[2] = { 14, -1 };
                    
                    for (; seLookup[i] >= 0; i++)
                    {
                        if (seLookupIndex == seLookup[i])
                        {
                            controlWord += i;
                            break;
                        }
                    }
                    unsigned short localControlWord = controlWord;
                    memcpy(output, &localControlWord, 2);
                    input += tagLength + 1;
                    output += 2;
                    continue;
                }
            }
        }

        *output = *input;
        input++;
        output++;
    }

    finalControlWord = ControlWord_End;
    memcpy(output, &finalControlWord, 2);
    output += 2;
    *output = '\0';
}

static const char useless_020e7e24[] = {0, 0x30, 0, 0 };
static const char s_shakeYValues[] = { 0, 0, -3, 0 };

int useless_function_to_keep_missing_rodata()
{
    static const char useless_020e7e2c[] = { 0xc0, 0, 0, 0};
    return useless_020e7e24[0] + useless_020e7e20[0] + useless_020e7e2c[0]
        + useless_020e7e18[0] + useless_020e7e14[0];
}

char* TextManager::HandleImmediateTags(char* input)
{
    bool moreTagsToGo = true;
    isNPCTurning_ = true;
    PartyMember* leader = GameState::GetInstance()->GetPartyLeader();
    void* maybeNPC = func_0203dce4(func_0203cf4c(), npcID_);
    if (leader != NULL && maybeNPC != NULL)
    {
        Vector3fix playerPos = leader->position_;
        Vector3fix npcPos = func_020406f8(maybeNPC);
        
        currentNPCRotation_ = fix32ReduceAngle0To2Pi(
            fix32_Atan2(playerPos.x - npcPos.x, playerPos.z - npcPos.z)
        );
        isNPCTurning_ = true;
    }
    npcReactionTimer_ = 0;
    npcReactionInProgress_ = false;
    while (moreTagsToGo)
    {
        if (DoesStringBeginWith(input, "<N_TURN>"))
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
            func_0205eaa0(data_02108760, 6, 0);
            continue;
        }

        if (DoesStringBeginWith(input, "<QES>"))
        {
            npcReactionTimer_ = 60;
            npcReactionInProgress_ = true;
            npcReactionType_ = 1;
            input += 5;
            func_0205eaa0(data_02108760, 28, 0);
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

            int rectX = func_02005a94(input + argReadOffset);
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
            int rectY = func_02005a94(input + argReadOffset);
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
            int rectWidth = func_02005a94(input + argReadOffset);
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
            int rectHeight = func_02005a94(input + argReadOffset);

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
            isBoxVisible_ = false; // seems WIN is short for windowless...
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
            int argument = func_02005a94(input + 6);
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

            int arg1 = func_02005a94(input + argReadOffset);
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
            int arg2 = func_02005a94(input + argReadOffset);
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

            bool outOfTagParameters = false;
            int argRed = func_02005a94(input + argReadOffset);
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
            int argGreen = func_02005a94(input + argReadOffset);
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
            int argBlue = func_02005a94(input + argReadOffset);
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

void TextManager::LoadFirstPage(const char* inFullMsg, int boxWidth)
{
    if (inFullMsg == NULL)
        return;
    char* copyDest = fullMessage_;
    totalMessageLength_ = func_020d2ff0(inFullMsg);
    memcpy(copyDest, inFullMsg, totalMessageLength_);
    currentPageStartInFull_ = currentPageEndInFull_ = fullMessage_;
    memset(messageGlyphHandles_, 0, 0x280);
    memset(currentPageMessage_, 0, 0x280);
    CopyPage();
    CalculateNewlines(true, currentPageMessage_, scratchBufferA_, boxWidth, 0, true, 1);
    int finalCopyLength = func_020d2ff0(scratchBufferA_);
    memcpy(currentPageMessage_, scratchBufferA_, finalCopyLength);
}

void TextManager::CopyPage()
{
    currentPageMessageReadPosition_ = 0;
    messageGlyphHandlesWritePosition_ = 0;
    messageGlyphHandlesTotalWriteCount_ = 0;
    startTextPosition_ = 0;
    currentTextPosition_ = 0;
    char* source = currentPageStartInFull_;
    char* dest = currentPageMessage_;
    bool foundNormalGlyph = false;
    while (true)
    {
        if (*source == 0)
            break;
        int controlWordByteCount = 0;
        if (IsNextCharacterControl(source))
        {
            controlWordByteCount = (GetControlWordNumExtraWords(source) + 1) * 2;
            memcpy(dest, source, controlWordByteCount);
            dest += controlWordByteCount;
            messageGlyphHandlesTotalWriteCount_ += controlWordByteCount;
        }
        if (totalMessageLength_ < (source - fullMessage_))
        {
            maybeMasterEnable_ = false;
            break;
        }
        if (IsNextCharacterControl(source))
        {
            if (IsNextCharacterInteractionControl(source))
            {
                if (foundNormalGlyph)
                {
                    currentPageEndInFull_ = source;
                    break;
                }
                bool old = isUsingBGRenderer_;
                Cleanup();
                ResetTextBGLayers();
                isUsingBGRenderer_ = old;
                break;
            }
            unsigned short control;
            memcpy(&control, source, 2);
            source += controlWordByteCount;
            if (IsControlWordJump(control))
            {
                control = GetJumpControlIndex(control) + 0xffd0;
                source = FindControlCharacter(control, fullMessage_);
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
        {
            foundNormalGlyph = true;
            int copyLength = 1;
            VarWidthGlyph* glyph = GetNextFontGlyph(source, fontID_);
            if (glyph != NULL)
                copyLength = glyph->tagLength;
            memcpy(dest, source, copyLength);
            dest += copyLength;
            messageGlyphHandlesTotalWriteCount_++;
            source += copyLength;
        }
    }
    ComputeSpeaker();
}

int TextManager::GetControlWordNumExtraWords(const char *input) const
{
    int numExtra = 0;
    unsigned short controlWord;
    memcpy(&controlWord, input, 2);
    if (!IsNextCharacterControlAlt(&controlWord))
        return 0;

    switch (controlWord)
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

bool TextManager::IsNextCharacterControl(const char* input) const
{
    unsigned short word;
    memcpy(&word, input, 2);
    if ((word & 0xff00) == 0xff00)
        return true;
    return false;
}

char* TextManager::FindControlCharacter(unsigned short control, char* input) const
{
    if (input == NULL)
        return NULL;
    if (!IsNextCharacterControlAlt(&control))
        return NULL;

    unsigned int bytesSearched = 0;
    while (true)
    {
        if (*(unsigned char*)input == 0)
            break;

        if (IsNextCharacterControl(input))
        {
            if (memcmp(&control, input, 2) == 0)
                return input;
            int skipLength = 2 * GetControlWordNumExtraWords(input) + 2;
            input += skipLength;
            bytesSearched += skipLength;
            continue;
        }

        int glyphMarkupLength = 1;
        const VarWidthGlyph* glyph = GetNextFontGlyph(input, fontID_);
        if (glyph != NULL)
            glyphMarkupLength = glyph->tagLength;
        
        bytesSearched += glyphMarkupLength;
        input += glyphMarkupLength;
        
        if (totalMessageLength_ < bytesSearched)
            break;
    }

    return NULL;
}

void TextManager::ComputeSpeaker()
{
    int speakerLength = 0;
    maybeCurrentPageMessageMainStartOffset_ = 0;
    messageGlyphHandlesMainStartOffset_ = 0;
    speakerNameWidth_ = 0;
    speakerNameLength_ = 0;
    offsetPastSpeakerEnd_ = 0;

    bool prevFinishedProcessingSpeaker = finishedProcessingSpeaker_;
    CBool newSpeaker = true;

    int numCharsAtStart = 0;
    char speakerBuffer[64] = {0};

    char* speakerPtr;
    char* textPtr = currentPageMessage_;
    char* speakerStart = strstr(textPtr, "//");
    char* noSpeakerStart = strstr(textPtr, "*:");
    char* altNoSpeakerStart = strstr(textPtr, "*<:>");

    unsigned char spaceSize = GetFontSpaceSize(fontID_);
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
        char* speakerEnd = strstr(speaker, "//");
        if (speakerEnd != NULL)
        {
            speakerLength = speakerEnd - speaker;
            memcpy(speakerBuffer, speaker, speakerLength);
            newSpeaker = false;
            finishedProcessingSpeaker_ = false;
            speakerPtr = speakerBuffer;
            while (true)
            {
                if (*speakerPtr == 0)
                    break;
                VarWidthGlyph* glyph = GetNextFontGlyph(speakerPtr, fontID_);
                if (glyph != NULL)
                {
                    speakerNameLength_++;
                    int thisWidth = glyph->width;
                    int thisLength = glyph->tagLength;
                    speakerNameWidth_ += thisWidth + 1;
                    speakerPtr += thisLength;
                }
                else
                {
                    speakerNameLength_++;
                    speakerPtr++;
                    speakerNameWidth_ += spaceSize + 1;
                }
            }
            offsetPastSpeakerEnd_ = speakerEnd - speakerStart;
            offsetPastSpeakerEnd_ += 3;
            offsetPastSpeakerEnd_ += numCharsAtStart - 2;
            voiceSoundEffectTimer_ = 4;
            short boxWidthRounding = 8 - (speakerNameWidth_ & 7);
            speakerTextBox_.width = speakerNameWidth_ + 18 + boxWidthRounding;
            speakerTextBox_.height = 22;
        }
        else
        {
            finishedProcessingSpeaker_ = prevFinishedProcessingSpeaker;
        }
    }
    else if (noSpeakerStart != NULL || altNoSpeakerStart != NULL)
        voiceSoundEffectTimer_ = 3;
    else
        offsetPastSpeakerEnd_ = -1;

    if (!finishedProcessingSpeaker_ && speakerLength != 0)
        newSpeaker = strcmp(speakerAsciiName_, speakerBuffer); // nonzero when strings distinct

    if (newSpeaker)
    {
        for (int i = 0; i < speakerNameLength_; i++)
            ReleaseGlyphByHandle(speakerName_[i]);
        // bug/oversight: memset writes bytes so will just fill with 0x01
        memset(speakerName_, 0xff01, sizeof(speakerName_));
        memset(speakerAsciiName_, 0, sizeof(speakerAsciiName_));
        memcpy(speakerAsciiName_, speakerBuffer, speakerLength);
        speakerIdentified_ = false;
        if (speakerNameLength_ != 0)
        {
            maybeCurrentPageMessageMainStartOffset_ = offsetPastSpeakerEnd_;
            messageGlyphHandlesMainStartOffset_ = speakerNameLength_ + numCharsAtStart + 3;
        }
    }
    else if (speakerNameLength_ != 0)
    {
        maybeCurrentPageMessageMainStartOffset_ = offsetPastSpeakerEnd_;
        messageGlyphHandlesMainStartOffset_ = speakerNameLength_ + numCharsAtStart + 3;
        startTextPosition_ = speakerNameLength_ + numCharsAtStart + 3;
        currentTextPosition_ = speakerNameLength_ + numCharsAtStart + 3;
        speakerNameLength_++;
        return;
    }
    speakerNameLength_ = 0;
}

void TextManager::ReleaseMainMessageGlyphs()
{
    if (currentPageStartInFull_ == NULL || currentPageEndInFull_ == NULL)
        return;
    if (messageGlyphHandlesWritePosition_ == 0)
        return;
    unsigned short* pIndex;
    for (unsigned int i = messageGlyphHandlesMainStartOffset_; i < messageGlyphHandlesWritePosition_; i++)
    {
        pIndex = &messageGlyphHandles_[i];
        if (IsNextCharacterControlAlt(pIndex))
            i += GetControlWordNumExtraWords(pIndex);
        else
            ReleaseGlyphByHandle(*pIndex);
    }
    messageGlyphHandlesWritePosition_ = 0;
    messageGlyphHandlesTotalWriteCount_ = 0;
    startTextPosition_ = 0;
    currentTextPosition_ = 0;
}

void TextManager::ReleaseGlyphByHandle(unsigned short ch)
{
    if (ch >= 0x80)
        return;
    if (IsNextCharacterControlAlt(&ch))
        return;
    
    RenderGlyph* glyph = &renderGlyphs_[ch];
    if (glyph->bitAllocationIndex < 0)
        return;
    if (glyphRefcounts_[ch] == 0)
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
    memset(messageGlyphHandles_, 0, 0x280);
    memset(currentPageMessage_, 0, 0x280);

    int skip = 1;
    unsigned char controlTest = currentPageEndInFull_[1];
    if (controlTest == 0xff)
    {
        skip = 2;
    }

    currentPageStartInFull_ = currentPageEndInFull_ + skip;
    currentPageEndInFull_ = currentPageStartInFull_;

    CopyPage();
    CalculateNewlines(true, currentPageMessage_, scratchBufferA_, 227, 0, true, 1);
    int len = func_020d2ff0(scratchBufferA_);
    memcpy(currentPageMessage_, scratchBufferA_, len);
}

void TextManager::SubmitQuestionResponse(unsigned short response, char* searchStart)
{
    char* newPos = FindControlCharacter(response, searchStart);
    if (newPos == NULL)
    {
        Cleanup();
        ResetTextBGLayers();
        return;
    }

    ReleaseMainMessageGlyphs();
    memset(messageGlyphHandles_, 0, 0x280);
    memset(currentPageMessage_, 0, 0x280);
    currentPageStartInFull_ = currentPageEndInFull_ = newPos;
    pauseType_ = 5;
    CopyPage();
    CalculateNewlines(true, currentPageMessage_, scratchBufferA_, 227, 0, true, 1);
    int len = func_020d2ff0(scratchBufferA_);
    memcpy(currentPageMessage_, scratchBufferA_, len);
}

int TextManager::MeasureLine(const char* text) const
{
    if (text == NULL)
        return 0;
    unsigned char defaultSpacing = GetFontSpaceSize(fontID_);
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
                totalWidth += GetFontGlyphKerning(lastGlyphIndex, currentGlyphIndex, fontID_);
                break;
            case ControlWord_X:
                lastGlyphIndex = 0xff;
                memcpy(&extraWord, text + 2, 2);
                if (totalWidth < extraWord)
                    totalWidth = extraWord;
                break;
            case ControlWord_W:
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
            VarWidthGlyph* glyph = GetNextFontGlyph(text, fontID_);
            if (glyph != NULL)
            {
                currentGlyphIndex = (unsigned char)GetNextFontGlyphIndex(text, fontID_);
                totalWidth += GetFontGlyphKerning(lastGlyphIndex, currentGlyphIndex, fontID_);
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
    int middle = boxCenterX_;
    int currentLine;
    const char* textPtr = currentPageMessage_ + maybeCurrentPageMessageMainStartOffset_;
    
    outXs[0] = middle - (MeasureLine(textPtr) >> 1);
    outYs[0] = 0;

    currentLine = 1;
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
                outXs[currentLine] = middle - (MeasureLine(textPtr) >> 1);
                outYs[currentLine] = 0;
                currentLine++;
            }
            else
                textPtr = textPtr + 2 + GetControlWordNumExtraWords(textPtr) * 2;
        }
        else
        {
            int tagLength = 1;
            VarWidthGlyph* glyph = GetNextFontGlyph(textPtr, fontID_);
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
    unsigned short* wordPtr = messageGlyphHandles_ + startTextPosition_;
    while (moreChars)
    {
        if (IsNextCharacterControlOrJump(wordPtr))
            moreChars = false;
        if (IsNextCharacterControlAlt(wordPtr))
        {
            int numExtraWords = GetControlWordNumExtraWords(wordPtr);
            wordPtr += numExtraWords;
            wordSkip += numExtraWords;
        }
        else
            ReleaseGlyphByHandle(*wordPtr);
        wordPtr++;
        wordSkip++;
    }

    startTextPosition_ += wordSkip;
    currentTextPosition_++;
}

void TextManager::CenterTextVertical()
{
    char* textCursor = currentPageMessage_;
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
            VarWidthGlyph* glyph = GetNextFontGlyph(textCursor, fontID_);
            if (glyph != NULL)
                cursorAdvance = glyph->tagLength;
            textCursor += cursorAdvance;
        }
    }
    int approxHeight = (numLineBreaks - 1) * textVSpacing_ + 8;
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

struct NewlineCalculationTagProcessor
{
    char* tag;
    int (*proc)(char* input, int* pX, int fontIndex, int leftMargin);
};

static int NewlineCalculation_X(char* input, int* pX, int fontIndex, int leftMargin)
{
    int value;
    ReadNumbersInTag(input, &value, 1);
    *pX = value - (GetFontSpaceSize(fontIndex) + 1);
    return 0;
}

static int NewlineCalculation_XY(char* input, int* pX, int fontIndex, int leftMargin)
{
    int value;
    ReadNumbersInTag(input, &value, 1);
    *pX = value - (GetFontSpaceSize(fontIndex) + 1);
    return 0;
}

static int NewlineCalculation_W(char* input, int* pX, int fontIndex, int leftMargin)
{
    int value;
    ReadNumbersInTag(input, &value, 1);
    *pX += value;
    return 0;
}

static int NewlineCalculation_WH(char* input, int* pX, int fontIndex, int leftMargin)
{
    int value;
    ReadNumbersInTag(input, &value, 1);
    *pX += value;
    return 0;
}

static int NewlineCalculation_CloseTitle(char* input, int* pX, int fontIndex, int leftMargin)
{
    *pX = 0;
    return 0;
}

static int NewlineCalculation_OpenXR(char* input, int* pX, int fontIndex, int leftMargin)
{
    int value;
    ReadNumbersInTag(input, &value, 1);
    *pX = value;
    return 1;
}

static int NewlineCalculation_CloseXR(char* input, int* pX, int fontIndex, int leftMargin)
{
    return 2;
}

void TextManager::CalculateNewlines(bool countLineBreaks, char *input, char *output,
    int boxWidth, int leftMargin, bool useNewlineControl, unsigned char fontType)
{
    char* inputLastWordStart = NULL;
    char* outputLastWordStart = NULL;
    int lastWordStartX = 0;
    int extraWidthFromSpeaker = 0;
    
    char* noSpeakerStart = strstr(input, "*:");
    char* altNoSpeakerStart = strstr(input, "*<:>");

    if (noSpeakerStart != NULL || altNoSpeakerStart != NULL)
        extraWidthFromSpeaker = 2;
    
    int currentX = leftMargin;
    unsigned char lastGlyphIndex = 0xff;
    bool leftAligned = true;
    bool shouldWriteHyphen = false;

    unsigned char defaultSpacing = GetFontSpaceSize(fontType);

    while (true)
    {
        char nextChar = *input;
        if (nextChar == 0)
            break;
        unsigned short control;
        memcpy(&control, input, 2);
        if (IsNextCharacterControlAlt(&control) && control != ControlWord_Unknown_ff19)
        {
            int numControlWordBytes = (GetControlWordNumExtraWords(&control) + 1) * 2;
            memcpy(output, input, numControlWordBytes);
            input += numControlWordBytes;
            output += numControlWordBytes;
            if (control == ControlWord_LineBreak)
            {
                extraWidthFromSpeaker = 0;
                currentX = leftMargin;
                inputLastWordStart = input;
                outputLastWordStart = output;
                lastWordStartX = currentX;
                lastGlyphIndex = 0xff;
                shouldWriteHyphen = false;
            }
            continue;
        }

        if (nextChar == '\\' && input[1] == 'n')
        {
            extraWidthFromSpeaker = 0;
            currentX = leftMargin;
            lastGlyphIndex = 0xff;
            
            memcpy(output, input, 2);
            input += 2;
            output += 2;
            inputLastWordStart = input;
            outputLastWordStart = output;
            lastWordStartX = currentX;
            shouldWriteHyphen = false;
            continue;
        }

        if (nextChar == '\n')
        {
            extraWidthFromSpeaker = 0;
            currentX = leftMargin;
            lastGlyphIndex = 0xff;
            memcpy(output, input, 1);
            input += 1;
            output += 1;
            inputLastWordStart = input;
            outputLastWordStart = output;
            lastWordStartX = currentX;
            shouldWriteHyphen = false;
            continue;
        }

        if (memcmp(input, "<PAGE>", 6) == 0)
        {
            extraWidthFromSpeaker = 0;
            currentX = leftMargin;
            lastGlyphIndex = 0xff;
            memcpy(output, input, 6);
            input += 6;
            output += 6;
            inputLastWordStart = input;
            outputLastWordStart = output;
            lastWordStartX = currentX;
            shouldWriteHyphen = false;
            continue;
        }

        if (memcmp(input, "//", 2) == 0)
        {
            char* speakerEnd = strstr(input, "// ");
            if (speakerEnd != NULL)
            {
                currentX = NULL;
                int speakerLength = speakerEnd - input;
                memcpy(output, input, speakerLength + 3);
                input += speakerLength + 3;
                output += speakerLength + 3;
                continue;
            }
        }

        int nextGlyphIndex = GetNextFontGlyphIndex(input, fontType);
        if (control == ControlWord_Unknown_ff19)
            nextGlyphIndex = -1;
        if (nextChar == '<' && nextGlyphIndex < 0)
        {
            char* tagEnd = GetTextTagEnd(input);
            if (tagEnd != NULL)
            {
                static const NewlineCalculationTagProcessor newlineCalcTagLookup[] =
                {
                    { "X=", &NewlineCalculation_X },
                    { "XY=", &NewlineCalculation_XY },
                    { "W=", &NewlineCalculation_W },
                    { "WH=", &NewlineCalculation_WH },
                    { "/TITLE", &NewlineCalculation_CloseTitle },
                    { "XR=", &NewlineCalculation_OpenXR },
                    { "/XR", &NewlineCalculation_CloseXR },
                    { NULL, NULL }
                };

                char* tagInner = input + 1;
                for (const NewlineCalculationTagProcessor* candidate = newlineCalcTagLookup; 
                    candidate->tag != NULL && candidate->proc != NULL; candidate++)
                {
                    if (!CaseInsensitiveDoesStringBeginWith(tagInner, candidate->tag))
                        continue;

                    int procRet = candidate->proc(tagInner + func_020d2ff0(candidate->tag), &currentX, fontType, leftMargin);
                    if (procRet != 1)
                    {
                        if (procRet == 2)
                        {
                            leftAligned = true;
                        }
                        break;
                    }
                    else
                    {
                        leftAligned = false;
                        break;
                    }
                }
                int tagInnerLength = (tagEnd - input);
                memcpy(output, input, tagInnerLength + 1);
                input += tagInnerLength + 1;
                output += tagInnerLength + 1;
                continue;
            }
        }

        bool foundHyphen = false;
        int glyphSpacing = defaultSpacing + 1;
        int ioCopyLength = 1;
        if (control == ControlWord_Unknown_ff19)
        {
            shouldWriteHyphen = true;
            ioCopyLength = 2;
        }
        if (nextChar == ' ')
        {
            shouldWriteHyphen = false;
        }
        if (memcmp(input, "[-]", 3) == 0)
        {
            nextGlyphIndex = -1;
            input += 3;
            glyphSpacing = 0;
            ioCopyLength = 0;
            shouldWriteHyphen = true;
        }
        if (nextGlyphIndex >= 0)
        {
            VarWidthGlyph* glyph = GetFontGlyphByIndex(nextGlyphIndex, fontType);
            ioCopyLength = glyph->tagLength;
            unsigned char nextGlyphUC = nextGlyphIndex;
            int kerning = GetFontGlyphKerning(lastGlyphIndex, nextGlyphUC, fontType);
            lastGlyphIndex = nextGlyphUC;
            glyphSpacing = kerning + glyph->width;
            
            foundHyphen = (glyph->tag[0] == '-');
            if (foundHyphen)
                shouldWriteHyphen = false;

            if (inputLastWordStart != NULL && outputLastWordStart != NULL && leftAligned && 
                (boxWidth + extraWidthFromSpeaker < currentX + glyphSpacing))
            {
                currentX -= lastWordStartX;
                currentX += leftMargin;
                extraWidthFromSpeaker = 0;
                int copyLength = input - inputLastWordStart;
                int clearLength = output - outputLastWordStart;
                output = outputLastWordStart;
                memset(outputLastWordStart, 0, clearLength);
                if (shouldWriteHyphen)
                {
                    memcpy(output, "-", 1);
                    output += 1;
                }
                if (useNewlineControl)
                {
                    static const unsigned short newlineWord = ControlWord_LineBreak;
                    memcpy(output, &newlineWord, 2);
                    output += 2;
                }
                else
                {
                    memcpy(output, "\n", 1);
                    output += 1;
                }
                memcpy(output, inputLastWordStart, copyLength);
                output += copyLength;
                shouldWriteHyphen = false;
                if (countLineBreaks)
                {
                    messageGlyphHandlesTotalWriteCount_++;
                }
            }
            glyphSpacing++;
        }
        if (leftAligned)
            currentX += glyphSpacing;

        memcpy(output, input, ioCopyLength);
        input += ioCopyLength;
        output += ioCopyLength;
        if (nextGlyphIndex < 0 || foundHyphen)
        {
            inputLastWordStart = input;
            outputLastWordStart = output;
            lastWordStartX = currentX;
        }
    }

    *output = *input;
}

#endif