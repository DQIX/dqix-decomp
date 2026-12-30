#pragma once

#include "InventoryBag.h"
#include "EquipmentBag.h"

// sizeof >= 0x2c98.
// Initialized by func_0208660c (usa), seems to handle
// party arrangement and inventory, possibly other things
class PartyState
{
public:
    /* 0x0000 */ InventoryBag everydayItems_;
    /* 0x000c */ short everydayItemIDs_[152];
    /* 0x013c */ char everydayItemCounts_[152];

    /* 0x01d4 */ EquipmentBag equipment_;

    /* 0x0e04 */ InventoryBag importantItems_;
    /* 0x0e10 */ short importantItemIDs_[94];
    /* 0x0ecc */ char importantItemCounts_[94];

    /* 0x0f2a */ char unk_f2a[0x6c - 0x2a];
    /* 0x0f6c */ unsigned int gold_;
    /* 0x0f70 */ char unk_f70[8];
    
    /* 0x0f78 */ unsigned char partyObjectIndices_[4];
    /* 0x0f7c */ unsigned char partySize_;
    /* 0x0f7d */ char unk_f7d[0x2c98 - 0xf7d];

public:
    short GetItemCount(short itemID) const;
    // 0, 1, 2, 3 = player held items
    // 4 = everyday items, 5 = equipment, 6 = important items
    short GetItemCountWithin(int inventoryID, short itemID) const;

    // count across party members (not the bag)
    short GetTotalNumHeldItems() const;
    // remove an item from the bag, or failing that, a party 
    // member's held items. Returns true on success. (Used for
    // e.g. alchemy or handing items over for a quest)
    bool RemoveItem(short itemID);
};