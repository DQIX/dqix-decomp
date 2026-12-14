#include "UI/GridMenu.h"

void BasicGridMenu::Reset()
{
    numElements_ = 0;
    numPages_ = 1;
    gridWidth_ = 1;
    gridHeight_ = 1;
    elementOrdering_ = ElementOrdering_ColumnMajor;
    currentPage_ = 0;
    currentX_ = 0;
    currentY_ = 0;
    pOuterArrayLength_ = 0;
    pInnerArrayLength_ = 0;
    pOuterIndex_ = 0;
    pInnerIndex_ = 0;
}

void BasicGridMenu::SetSize(int w, int h, unsigned char elementOrdering)
{
    gridWidth_ = w;
    gridHeight_ = h;
    elementOrdering_ = elementOrdering;
    if (elementOrdering == ElementOrdering_ColumnMajor)
    {
        pOuterArrayLength_ = &gridWidth_;
        pInnerArrayLength_ = &gridHeight_;
        pOuterIndex_ = &currentX_;
        pInnerIndex_ = &currentY_;
    }
    else if (elementOrdering == ElementOrdering_RowMajor)
    {
        pOuterArrayLength_ = &gridHeight_;
        pInnerArrayLength_ = &gridWidth_;
        pOuterIndex_ = &currentY_;
        pInnerIndex_ = &currentX_;
    }
}

void BasicGridMenu::SetElementCount(int to)
{
    if (to < 0)
        return;
    numElements_ = to;
    // prevent going off the end if we reduced the count
    if (GetCurrentElementIndex() >= to)
        SetCurrentElementIndex(to - 1);
}

int BasicGridMenu::GetElementCount() const
{
    return numElements_;
}

void BasicGridMenu::SetCurrentElementIndex(int idx)
{
    if (idx < 0 || idx >= numElements_)
        return;
    int pageStride = gridHeight_ * gridWidth_;
    if (pageStride == 0)
        return;

    currentPage_ = idx / pageStride;
    idx %= pageStride;
    *pInnerIndex_ = idx % *pInnerArrayLength_;
    *pOuterIndex_ = idx / *pInnerArrayLength_;
}

int BasicGridMenu::GetCurrentElementIndex() const
{
    short offsetOnPage = (*pInnerArrayLength_) * (*pOuterIndex_) + (*pInnerIndex_);
    short pageBase = currentPage_ * gridHeight_ * gridWidth_;
    return pageBase + offsetOnPage;
}

void TouchGridMenu::Reset() 
{
    this->BasicGridMenu::Reset();
    touchChoice_ = -1;
    numClickableElements_ = 0;
    originX_ = 0;
    originY_ = 0;
    elementXValues_ = NULL;
    elementYValues_ = NULL;
    elementWidths_ = NULL;
    elementHeights_ = NULL;
    choiceConfirmedThisFrame_ = false;
    unknown_4d_ = false;
    choiceMadeThisFrame_ = false;
}

void TouchGridMenu::ClearFlags()
{
    choiceConfirmedThisFrame_ = false;
    unknown_4d_ = false;
    choiceMadeThisFrame_ = false;
}

void TouchGridMenu::SetChoice(int choice)
{
    touchChoice_ = choice;
}

bool TouchGridMenu::Update(int)
{
    if (numElements_ == 0)
        return false;

    int touchX, touchY;
    g_touchInput.GetTouchPoint(&touchX, &touchY);
    if (g_touchInput.pressed_ && !choiceMadeThisFrame_)
    {
        choiceMadeThisFrame_ = true;
        int priorChoice = touchChoice_;
        touchChoice_ = ProcessClick(touchX, touchY);
        if (touchChoice_ < 0)
        {
            choiceMadeThisFrame_ = false;
            return false;
        }
        choiceConfirmedThisFrame_ = true;
        if (priorChoice != touchChoice_)
            choiceConfirmedThisFrame_ = false;
        return true;
    }
    else
    {
        choiceConfirmedThisFrame_ = false;
        choiceMadeThisFrame_ = false;
        return false;
    }
}

void TouchGridMenu::SetCurrentElementAndRemoveHighlight(int selection)
{
    if (selection < 0)
        return;
    if (numElements_ <= selection)
        return;

    touchChoice_ = -1;
    SetCurrentElementIndex(selection);
}

int TouchGridMenu::GetNewTouchChoice() const
{
    if (!choiceMadeThisFrame_)
        return -1;
    return GetCurrentElementIndex();
}

bool TouchGridMenu::IsSelectionConfirmed(int) const
{
    bool confirmed = false;
    if (g_touchInput.pressed_ && choiceMadeThisFrame_ == true && choiceConfirmedThisFrame_)
        confirmed = true;
    return confirmed;
}

void TouchGridMenu::SetElementBounds(int num, short* x, short* y, short* w, short* h)
{
    numClickableElements_ = num;
    elementXValues_ = x;
    elementYValues_ = y;
    elementWidths_ = w;
    elementHeights_ = h;
}

int TouchGridMenu::ProcessClick(int touchX, int touchY)
{
    if (numClickableElements_ == 0)
        return -1;
    if (elementXValues_ == NULL)
        return -1;
    if (elementYValues_ == NULL)
        return -1;
    if (elementWidths_ == NULL)
        return -1;
    if (elementHeights_ == NULL)
        return -1;

    touchX -= originX_;
    touchY -= originY_;

    for (int innerCoord = 0; innerCoord < *pInnerArrayLength_; innerCoord++)
    {
        for (int outerCoord = 0; outerCoord < *pOuterArrayLength_; outerCoord++)
        {
            int elementIdx = outerCoord * *pInnerArrayLength_ + innerCoord;
            if (numClickableElements_ <= elementIdx)
                continue;
            
            int eltLeft = elementXValues_[elementIdx];
            int eltTop = elementYValues_[elementIdx];
            int eltRight = eltLeft + elementWidths_[elementIdx];
            int eltBottom = eltTop + elementHeights_[elementIdx];

            if (touchX < eltLeft || eltRight < touchX || touchY < eltTop || eltBottom < touchY)
                continue;

            // sets the selection in BasicGridMenu members
            *pInnerIndex_ = innerCoord;
            *pOuterIndex_ = outerCoord;

            // update derived members to match
            int newChoice = GetNewTouchChoice();
            if (numElements_ <= newChoice)
                newChoice = -1;
            SetCurrentElementAndRemoveHighlight(newChoice);
            return newChoice;
        }
    }

    return -1;
}

bool TouchGridMenu::TestClick()
{
    if (g_touchInput.pressed_)
    {
        int touchX, touchY;
        g_touchInput.GetTouchPoint(&touchX, &touchY);
        return ProcessClick(touchX, touchY) >= 0;
    }
    return false;
}

void KeyInputGridMenu::Reset()
{
    this->BasicGridMenu::Reset();
    changeAmount_ = 0;
    currentKey_ = 0;
    changingY_ = false;
    changingX_ = false;
    inputCountdown_ = 0;
    keyRepeatInitialDelay_ = 20;
    keyRepeatLoopDelay_ = 10;
    wrapX_ = true;
    wrapY_ = true;
}

void KeyInputGridMenu::CancelInput()
{
    changeAmount_ = 0;
    currentKey_ = 0;
    changingY_ = false;
    changingX_ = false;
    inputCountdown_ = 0;
}

bool KeyInputGridMenu::Update(int numTicks)
{
    if (numElements_ == 0)
        return false;
    if (gridWidth_ <= 0)
        return false;
    if (gridHeight_ <= 0)
        return false;

    unsigned char initialDelay = keyRepeatInitialDelay_;
    unsigned char loopDelay = keyRepeatLoopDelay_;

    unsigned short keyCandidates[] = { KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, -1 };
    
    for (int i = 0; keyCandidates[i] != 0xffff && currentKey_ == 0; i++)
    {
        unsigned short candidate = keyCandidates[i];
        // test for *new* key presses (held keys handled further down)
        if (!g_keyManager.TestKeysPressed(candidate))
            continue;

        if (changingY_ | changingX_)
        {
            CancelInput();
            break;
        }

        int changeAmounts[4] = { -1, 1, -1, 1 };
        bool changeYLookup[4] = { true, true, false, false };
        bool changeXLookup[4] = { false, false, true, true };

        currentKey_ = candidate;
        inputCountdown_ = initialDelay;
        changeAmount_ = changeAmounts[i];
        changingY_ = changeYLookup[i];
        changingX_ = changeXLookup[i];
        if (currentKey_ == KEY_UP || currentKey_ == KEY_DOWN)
        {
            int oldY = currentY_;
            currentY_ += changeAmount_;
            if (wrapY_)
            {
                if (gridHeight_ <= currentY_)
                    currentY_ = 0;
                else if (currentY_ < 0)
                    currentY_ = gridHeight_ - 1;
                
                // in addition to wrapping from top of page to bottom or vice
                // versa, we also need to account for the last page having fewer
                // entries, so going to gridHeight - 1 can take us past the end
                // of the total list of elements
                if (currentKey_ == KEY_UP)
                {
                    int numElements = numElements_;
                    if (numElements <= GetCurrentElementIndex())
                        SetCurrentElementIndex(numElements - 1);
                }
                else if (currentKey_ == KEY_DOWN)
                {
                    if (numElements_ <= GetCurrentElementIndex())
                        currentY_ = 0;
                }
            }
            else
            {
                if (gridHeight_ <= currentY_)
                    currentY_ = oldY;
                else if (currentY_ < 0)
                    currentY_ = oldY;
                // same consideration as in above comment, don't go past the end
                if (GetCurrentElementIndex() >= numElements_)
                    currentY_ = oldY;
            }
        }
        else if (currentKey_ == KEY_LEFT || currentKey_ == KEY_RIGHT)
        {
            int oldX = currentX_;
            currentX_ += changeAmount_;
            if (gridWidth_ <= currentX_)
            {
                if (wrapX_)
                {
                    // if pressing instead of holding: cursor on the right
                    // goes to left of next page. This is different from e.g.
                    // bestiary / alchenomicon
                    currentX_ = 0;
                    if (numPages_ > 1)
                        AdvancePage(1);
                }
                else if (numPages_ == 1)
                    currentX_ = oldX;
                else
                {
                    currentX_ = 0;
                    AdvancePage(1);
                }
            }
            else if (currentX_ < 0)
            {
                if (wrapX_)
                {
                    currentX_ = gridWidth_ - 1;
                    if (numPages_ > 1)
                        AdvancePage(-1);
                }
                else if (numPages_ == 1)
                    currentX_ = oldX;
                else
                {
                    currentX_ = gridWidth_ - 1;
                    AdvancePage(-1);
                }
            }

            // more considerations for the last page
            if (GetCurrentElementIndex() >= numElements_)
            {
                if (numPages_ == 1)
                    currentX_ = oldX;
                else
                {
                    currentX_ = 0;
                    AdvancePage(1);
                }
            }
        }
        return true;
    }

    if (changingY_)
    {
        if (g_keyManager.TestKeysHeld(KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))
        {
            unsigned char dt = numTicks;
            if (dt < inputCountdown_)
                inputCountdown_ -= dt;
            else
            {
                inputCountdown_ = loopDelay;
                changingY_ = true;
                changingX_ = false;
                currentY_ += changeAmount_;
                if (gridHeight_ <= currentY_)
                    currentY_ = gridHeight_ - 1;
                else if (currentY_ < 0)
                    currentY_ = 0;
                int elementCount = numElements_;
                if (elementCount <= GetCurrentElementIndex())
                    SetCurrentElementIndex(elementCount - 1);
                if (currentKey_ == KEY_UP || currentKey_ == KEY_LEFT)
                {
                    int elementCount = numElements_;
                    if (elementCount <= GetCurrentElementIndex())
                        SetCurrentElementIndex(elementCount - 1);
                }
                else if (currentKey_ == KEY_DOWN || currentKey_ == KEY_RIGHT)
                {
                    if (numElements_ <= GetCurrentElementIndex())
                        currentY_ = 0;
                }
            }
        }
        if (g_keyManager.TestKeysReleased(KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))
            CancelInput();

        return true;
    }
    else if (changingX_)
    {
        if (g_keyManager.TestKeysHeld(KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))
        {
            unsigned char dt = numTicks;
            if (dt < inputCountdown_)
                inputCountdown_ -= dt;
            else
            {
                inputCountdown_ = loopDelay;
                changingY_ = false;
                changingX_ = true;
                currentX_ += changeAmount_;
                if (gridWidth_ <= currentX_)
                {
                    currentX_ = gridWidth_ - 1;
                    AdvancePage(1);
                }
                else if (currentX_ < 0)
                {
                    currentX_ = 0;
                    AdvancePage(-1);
                }

                if (GetCurrentElementIndex() >= numElements_)
                {
                    if (numPages_ == 1)
                        currentX_ = 0;
                    else
                    {
                        currentX_ = 0;
                        AdvancePage(1);
                    }
                }
            }
        }
        if (g_keyManager.TestKeysReleased(KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))
            CancelInput();

        return true;
    }

    return false;
}

void KeyInputGridMenu::AdvancePage(int change)
{
    currentPage_ += change;
    if (numPages_ <= currentPage_)
        currentPage_ -= numPages_;
    else if (currentPage_ < 0)
        currentPage_ += numPages_;

    int elementCount = GetElementCount();
    if (elementCount <= GetCurrentElementIndex())
        SetCurrentElementIndex(elementCount - 1);
}

void KeyInputGridMenu::GetCurrentPageElementRange(int* outStart, int* outEnd) const
{
    int pageStride = gridWidth_ * gridHeight_;
    
    *outStart = pageStride * currentPage_;
    *outEnd = *outStart + pageStride;

    if (numElements_ < *outEnd)
        *outEnd = numElements_;
}

void DualInputGridMenu::Reset()
{
    touchInput_.Reset();
    keyInput_.Reset();
    touchInputEnabled_ = false;
    keyInputEnabled_ = false;
}

void DualInputGridMenu::Destroy()
{
    Reset();
}

int DualInputGridMenu::GetSelectedElementIndex() const
{
    int idx = -1;
    if (touchInputEnabled_ && touchInput_.choiceConfirmedThisFrame_)
        idx = touchInput_.GetNewTouchChoice();
    if (!keyInputEnabled_)
        return idx;

    idx = keyInput_.GetCurrentElementIndex();
    return idx;
}

int DualInputGridMenu::Update(int numTicks)
{
    int outcome = 0;
    int prevTouchChoice = touchInput_.touchChoice_;
    // this first branch never seems to fire, clicking an item makes the second
    // condition run instead
    if (touchInputEnabled_ && TestClick())
    {
        keyInput_.SetCurrentElementIndex(touchInput_.GetNewTouchChoice());
        keyInput_.CancelInput();
        touchInput_.ClearFlags();
        outcome = 1;
    }
    else if (touchInputEnabled_ && touchInput_.Update(numTicks))
    {
        int newTouchChoice = touchInput_.GetNewTouchChoice();
        if (prevTouchChoice != newTouchChoice)
            outcome = 2;
        keyInput_.SetCurrentElementIndex(newTouchChoice);
        keyInput_.CancelInput();
    }
    else if (keyInputEnabled_)
    {
        int prevKeySelection = keyInput_.GetCurrentElementIndex();
        if (keyInput_.Update(numTicks) && prevKeySelection != keyInput_.GetCurrentElementIndex())
        {
            outcome = 1;
            touchInput_.SetCurrentElementAndRemoveHighlight(keyInput_.GetCurrentElementIndex());
            touchInput_.touchChoice_ = -1;
            touchInput_.ClearFlags();
        }
    }

    return outcome;
}

bool DualInputGridMenu::TestClick()
{
    bool clicked = false;
    if (touchInputEnabled_)
        clicked = touchInput_.TestClick();
    return clicked;
}

int DualInputGridMenu::GetPageCount() const
{
    int count = 0;
    if (touchInputEnabled_ && touchInput_.choiceConfirmedThisFrame_)
        count = touchInput_.numPages_;
    if (keyInputEnabled_)
        count = keyInput_.numPages_;
    return count;
}

int DualInputGridMenu::GetCurrentPage() const
{
    int current = 0;
    if (touchInputEnabled_ && touchInput_.choiceConfirmedThisFrame_)
        current = touchInput_.currentPage_;
    if (keyInputEnabled_)
        current = keyInput_.currentPage_;
    return current;
}