#include "UI/DialogueOptions.h"
#include "UI/Text.h"
#include "Input/Input.h"

void DialogueOptionManager::Substruct_4::Reset()
{
    unknown_0 = unknown_4 = 0;
    unknown_8 = unknown_c = 8 << 12;
    unknown_10 = 0x7fff;
    unknown_12 = 30;
    unknown_13 = 0;
    unknown_14 = 30;
    unknown_15 = 0;
    unknown_16 = true;
}

void DialogueOptionManager::Substruct_4::SetFields(bool to)
{
    unknown_13 = 0;
    unknown_15 = 0;
    unknown_16 = to;
}

void DialogueOptionManager::Reset()
{
    unknown_4_.Reset();
    gridMenu_.Reset();
    textBox_.Reset();
    textWidth_ = 0;
    hSpacing_ = 52;
    vSpacing_ = 16;
    numTouchRegions_ = 0;
    memset(touchRegionXArray_, 0, sizeof(touchRegionXArray_));
    memset(touchRegionYArray_, 0, sizeof(touchRegionYArray_));
    memset(touchRegionWidthArray_, 0, sizeof(touchRegionWidthArray_));
    memset(touchRegionHeightArray_, 0, sizeof(touchRegionHeightArray_));
    memset(textWords_, 0, sizeof(textWords_));
    memset(optionTextOffsets_, 0, sizeof(optionTextOffsets_));
    totalNumWords_ = 0;
    numOptions_ = 0;
    visible_ = false;
    acceptingInput_ = false;
}

void DialogueOptionManager::Destroy()
{
    TextManager::GetInstance()->isManualTextMode_ = false;
    unknown_4_.Reset();
    gridMenu_.Destroy();
    textBox_.Reset();
    textWidth_ = 0;
    if (numOptions_ != 0)
    {
        TextManager* mgr = TextManager::GetInstance();
#if defined(usa)
        for (int i = 0; i < numOptions_; i++)
            mgr->FreeTextGlyphs(textWords_ + optionTextOffsets_[i], 0x100);
#elif defined(jpn)
        for (int i = 0; i < numOptions_; i++)
            mgr->FreeTextGlyphs(12, textWords_ + optionTextOffsets_[i], 0x100);
#endif
    }

    memset(textWords_, 0, sizeof(textWords_));
    memset(optionTextOffsets_, 0, sizeof(optionTextOffsets_));
    totalNumWords_ = 0;
    numOptions_ = 0;
    visible_ = false;
    acceptingInput_ = false;
}

void DialogueOptionManager::Update(int numTicks)
{
    if (!visible_ || !acceptingInput_)
        return;
    TextManager* mgr = TextManager::GetInstance();
    mgr->SetActiveTextBox(&textBox_);
    mgr->boxGraphics_.Update(numTicks);
    mgr->RevertActiveTextBox();
    if (IsActive())
        gridMenu_.Update(numTicks);
}

void DialogueOptionManager::Draw(bool use2D)
{
    if (!visible_ || numOptions_ == 0)
        return;
    TextManager* mgr = TextManager::GetInstance();
    int touchSelection = gridMenu_.touchInput_.touchChoice_;
    int pageOptionStart, pageOptionEnd;
    int selected = gridMenu_.GetSelectedElementIndex();
    unsigned short defaultColor = 0x7fff;
    if (!acceptingInput_)
        defaultColor = 0x3def; // (15,15,15)
    
    if (!use2D)
    {
        textBox_.color = defaultColor;
        mgr->SetActiveTextBox(&textBox_);
        mgr->boxGraphics_.Draw(true, 1);
        mgr->RevertActiveTextBox();
    }

    if (!IsActive())
        return;

    mgr->isManualTextMode_ = true;
    int gridHeight = gridMenu_.keyInput_.gridHeight_;
    int drawX, drawY, baseY;
    pageOptionStart = gridHeight * gridMenu_.keyInput_.currentPage_;
    pageOptionEnd = pageOptionStart + gridHeight;
    drawX = textBox_.x + 12;
    drawY = baseY = textBox_.y + 8;

    for (int i = pageOptionStart; i < pageOptionEnd; i++)
    {
        unsigned short textColor = defaultColor;
        if (i == touchSelection && touchSelection == selected)
            textColor = 0xf0a; // green
        
#if defined(usa)
        mgr->DrawAllocatedText(textWords_ + optionTextOffsets_[i],
            drawX, drawY, textColor, 12, 20, use2D, 1, 17);
#elif defined(jpn)
        mgr->DrawAllocatedText(textWords_ + optionTextOffsets_[i],
            drawX, drawY, textColor, 12, 20, use2D);
#endif
        drawY += vSpacing_;
    }


    if (gridMenu_.touchInputEnabled_ | gridMenu_.keyInputEnabled_)
    {
        int currentX = gridMenu_.GetCurrentX();
        int currentY = gridMenu_.GetCurrentY();
        drawX = currentX * hSpacing_ + (drawX - 16);
        drawY = currentY * vSpacing_ + (baseY - 2);
        OBJSpriteSet* cursorSet = mgr->cursorObjects_;
        OBJSpriteSet::List* spriteList = mgr->cursorSpriteList_;
        unsigned short cursorSpriteID = mgr->cursorSpriteID_;
        if (cursorSet == NULL || spriteList == NULL)
            return;

        spriteList->PlaySpriteAnimation(cursorSpriteID);
        OBJSpriteSet::Sprite* cursorSprite = spriteList->GetSprite(cursorSpriteID);
        if (cursorSprite != NULL)
            cursorSprite->flags |= 8;

        cursorSprite = spriteList->GetSprite(cursorSpriteID);
        if (cursorSprite != NULL)
        {
            cursorSprite->drawX = drawX;
            cursorSprite->drawY = drawY;
        }
        cursorSet->DrawAll();
    }
}

void DialogueOptionManager::EmptyFunction() const {}

int DialogueOptionManager::GetSelection() const
{
    return gridMenu_.GetSelectedElementIndex();
}

void DialogueOptionManager::AddOption(const char* text)
{
    if (text == NULL)
        return;

    TextManager* mgr = TextManager::GetInstance();
    optionTextOffsets_[numOptions_] = totalNumWords_;
#if defined(usa)
    totalNumWords_ += mgr->AllocateTextGlyphs(text, &textWords_[totalNumWords_], 1);
    int width = mgr->MeasureAllocatedText(&textWords_[optionTextOffsets_[numOptions_]], 256, 1);
#elif defined(jpn)
    totalNumWords_ += mgr->AllocateTextGlyphs(text, &textWords_[totalNumWords_], 12);
    int width = mgr->MeasureAllocatedText(12, &textWords_[optionTextOffsets_[numOptions_]], 256);
#endif

    if (textWidth_ < width)
        textWidth_ = width;

    numOptions_++;
    if (numTouchRegions_ < 8)
    {
        touchRegionWidthArray_[numTouchRegions_] = width;
        touchRegionHeightArray_[numTouchRegions_] = 12;
    }
    else
        numTouchRegions_ = 7;
    numTouchRegions_++;
}

#if defined(usa)
void DialogueOptionManager::ConfigureTouchRegions(bool alignWidth, int widthAdjust)
#elif defined(jpn)
void DialogueOptionManager::ConfigureTouchRegions()
#endif
{
    (void)TextManager::GetInstance();
    int numOptions = gridMenu_.keyInput_.gridHeight_;
    int minHeight = numOptions * 12 + 16;
    textBox_.width = textWidth_ + 24;
    textBox_.height = minHeight + (numOptions - 1) * (vSpacing_ - 12);

#ifdef usa
    if (alignWidth)
    {
        short roundedUp = (textBox_.width + 7) & ~7;
        textBox_.width = roundedUp + widthAdjust;
    }
#endif

    for (int i = 0; i < numTouchRegions_; i++)
    {
        touchRegionXArray_[i] = 12;
        touchRegionYArray_[i] = vSpacing_ * i + 8;
    }

    short originX = textBox_.x, originY = textBox_.y;

    gridMenu_.touchInput_.originX_ = originX;
    gridMenu_.touchInput_.originY_ = originY;

    gridMenu_.touchInput_.SetElementBounds(numTouchRegions_,
        touchRegionXArray_, touchRegionYArray_, touchRegionWidthArray_, touchRegionHeightArray_);
}

void DialogueOptionManager::Show()
{
    TextManager* mgr = TextManager::GetInstance();
    mgr->SetActiveTextBox(&textBox_);
    if (!mgr->boxGraphics_.IsBoxActive())
        mgr->boxGraphics_.BeginDisplay();
    mgr->RevertActiveTextBox();
}

void DialogueOptionManager::ShowInstant()
{
    TextManager* mgr = TextManager::GetInstance();
    mgr->SetActiveTextBox(&textBox_);
    if (!mgr->boxGraphics_.IsBoxActive())
    {
        mgr->boxGraphics_.activeBox_->status = 2;
        mgr->boxGraphics_.activeBox_->scaleY = 1 << 12;
    }
    mgr->RevertActiveTextBox();
}

bool DialogueOptionManager::IsActive()
{
    TextManager* mgr = TextManager::GetInstance();
    mgr->SetActiveTextBox(&textBox_);
    bool isActive = mgr->boxGraphics_.IsBoxActive();
    mgr->RevertActiveTextBox();
    return isActive;
}

bool DialogueOptionManager::Unused_IsHidden()
{
    TextManager* mgr = TextManager::GetInstance();
    mgr->SetActiveTextBox(&textBox_);
    bool hidden = mgr->boxGraphics_.IsBoxHidden();
    mgr->RevertActiveTextBox();
    return hidden;
}

void DialogueOptionManager::Hide()
{
    TextManager* mgr = TextManager::GetInstance();
    mgr->SetActiveTextBox(&textBox_);
    if (!mgr->boxGraphics_.IsBoxHidden())
        mgr->boxGraphics_.EndDisplay();
    mgr->RevertActiveTextBox();
}

void DialogueOptionManager::HideInstant()
{
    TextManager* mgr = TextManager::GetInstance();
    mgr->SetActiveTextBox(&textBox_);
    mgr->boxGraphics_.ResetBoxStatus();
    mgr->RevertActiveTextBox();
}

int DialogueOptionManager::GetTouchInputSelection() const
{
    if (!gridMenu_.touchInput_.IsSelectionConfirmed(1)) // the 1 is an unused arg
        return -1;
    return gridMenu_.GetSelectedElementIndex();
}