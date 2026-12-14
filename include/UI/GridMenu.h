#pragma once

#include "../Input/Input.h"
#include <globaldefs.h>

// sizeof == 0x30. Not responsible for any rendering
// In this class x, y, width and height count entries in the grid, not their
// on-screen position / dimensions
class BasicGridMenu
{
public:
    enum ElementOrdering
    {
        ElementOrdering_ColumnMajor = 0,
        ElementOrdering_RowMajor = 1,
    };

    /* 0x00 */ int numElements_;
    /* 0x04 */ int numPages_;
    /* 0x08 */ int gridWidth_; // #cols
    /* 0x0c */ int gridHeight_; // #rows
    /* 0x10 */ unsigned char elementOrdering_;
    /* 0x14 */ int currentPage_;
    /* 0x18 */ int currentX_; // column index of current item
    /* 0x1c */ int currentY_; // row index of current item
               // point to width, height, x & y in some order to allow handling
               // column major vs row major without any if statements
    /* 0x20 */ int* pOuterArrayLength_;
    /* 0x24 */ int* pInnerArrayLength_;
    /* 0x28 */ int* pOuterIndex_;
    /* 0x2c */ int* pInnerIndex_;

public:
    void Reset();
    void SetSize(int w, int h, unsigned char elementOrdering);

    void SetElementCount(int to);
    int GetElementCount() const;

    void SetCurrentElementIndex(int idx);
    int GetCurrentElementIndex() const;
};

// sizeof == 0x50. Not responsible for any rendering, but x, y, width, height
// values in the *derived* part of this class refer to screen coordinates
class TouchGridMenu : public BasicGridMenu
{
public:
               // the element most recently clicked
    /* 0x30 */ int touchChoice_;
    /* 0x34 */ int numClickableElements_;
    /* 0x38 */ short originX_;
    /* 0x3a */ short originY_;
               // pointers to externally held buffers
    /* 0x3c */ short* elementXValues_;
    /* 0x40 */ short* elementYValues_;
    /* 0x44 */ short* elementWidths_;
    /* 0x48 */ short* elementHeights_;
    /* 0x4c */ bool choiceConfirmedThisFrame_;
    /* 0x4d */ bool unknown_4d_;
    /* 0x4e */ bool choiceMadeThisFrame_;

public:
    void Reset();

    void ClearFlags();
    void SetChoice(int);

    // Returns true if an element has just been clicked
    bool Update(int numTicks);
    void SetCurrentElementAndRemoveHighlight(int selection);

    // returns the element that has just been clicked (this frame),
    // or -1 if there isn't one
    int GetNewTouchChoice() const;
    bool IsSelectionConfirmed(int unused) const;

    // pass an array of each element's x-value, an array of each element's y-value, ... 
    void SetElementBounds(int num, short* x, short* y, short* w, short* h);

private:
    // returns the ID of the clicked element (-1 if none)
    int ProcessClick(int touchX, int touchY);

public:
    // returns true if an element has been clicked this frame,
    // doesn't store the selected element
    bool TestClick();
};

// sizeof == 0x40. Not responsible for any rendering
class KeyInputGridMenu : public BasicGridMenu
{
public:
               // how much to change the relevant coordinate by (+1 when pressing/holding
               // right or down, -1 for left or up)
    /* 0x30 */ int changeAmount_;
    /* 0x34 */ unsigned short currentKey_;
    /* 0x36 */ bool changingY_;
    /* 0x37 */ bool changingX_;
    /* 0x38 */ unsigned char inputCountdown_;
    /* 0x39 */ unsigned char keyRepeatInitialDelay_;
    /* 0x3a */ unsigned char keyRepeatLoopDelay_;
    /* 0x3b */ char unk_3b[1];
    /* 0x3c */ bool wrapX_;
    /* 0x3d */ bool wrapY_;

public:
    void Reset();
    void CancelInput();
    // returns true if the selection changed
    bool Update(int numTicks);
    void AdvancePage(int change);
    // returns a range [start, end)
    void GetCurrentPageElementRange(int* outStart, int* outEnd) const;
};

// sizeof == 0x98. Not responsible for any rendering
// TouchGridMenu & KeyInputGridMenu both being derived from the same base class
// makes this a bit of a mess, lots of duplicated fields
class DualInputGridMenu
{
public:
    /* 0x00 */ char unk_0[4];
    /* 0x04 */ TouchGridMenu touchInput_;
    /* 0x54 */ KeyInputGridMenu keyInput_;
    /* 0x94 */ bool touchInputEnabled_;
               // generally used to prevent key input, but if you manually switch it
               // off you lose touch input too. probably just a bug (which never
               // comes up naturally bc key input is always enabled)?
    /* 0x95 */ bool keyInputEnabled_;

    int GetCurrentX() const { return keyInput_.currentX_; }
    int GetCurrentY() const { return keyInput_.currentY_; }

public:
    void Reset();
    void Destroy();

    int GetSelectedElementIndex() const;

    // returns 1 = received key input, 2 = received touch input to highlight,
    // 0 otherwise. Returns 0 for confirming touch input
    int Update(int numTicks);
    bool TestClick();
    int GetPageCount() const;
    int GetCurrentPage() const;
};