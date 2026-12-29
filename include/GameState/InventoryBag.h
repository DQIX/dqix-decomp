#pragma once

#include <globaldefs.h>
#include "std_library_functions.h"

// sizeof == 0xc
// Represents an individual bag, such as 'everyday items' or 'important items'.
// Arrays must be allocated externally. Item counts are capped at 99
class InventoryBag
{
public:
    /* 0x00 */ short* pItemIDs_;
    /* 0x04 */ char* pItemCounts_;
    /* 0x08 */ unsigned short capacity_; // max types of item

    void Populate(short* ids, char* counts, unsigned short capacity);
    void Reset();

    bool AddItem(short id, char count);
    bool RemoveItem(short id, char count);
    void CompressSpace(short position);
    short GetItemPosition(short id) const;
    char GetItemCount(short id) const;
    int GetNumItemTypes() const;
    void RemoveAllItems();
};