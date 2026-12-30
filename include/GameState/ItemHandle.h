#pragma once

#include "../Memory/SafeAllocator.h"
#include "../Resource/ItemData.h"

// sizeof == 0x38.
// Temporary object created when acquiring an item (this seems overengineered)
class ItemHandle
{
public:
    /* 0x00 */ SafeAllocator alloc_;
    /* 0x14 */ ItemDataList list_;
    /* 0x2c */ ItemDataList* pList_;
    /* 0x30 */ const char* name_;
    /* 0x34 */ void* unknown_34_; // points to some party member's base stats?

    ItemHandle() { Reset(); }
    void Reset();
    void Destroy();

    void MarkItemAcquired(const ItemData* item);

    // return value: 0 if successful and fully stored in party member inventory,
    // 1 if successful but some/all of the items went to bag/equipment bag,
    // -1 if unsuccessful, -2 if item not found.
    // inventory overflow: if no space in party member inventory, can use bag as backup
    // bag overflow: if no more space in bag, can spill into other party member inventories
    // (see AcquireEverydayItemInBag)
    int AcquireEverydayItemByPartyMember(short id, short count, int member,
        bool inventoryOverflow, bool bagOverflow, bool preferBag);
    // if overflow is enabled, an acquisition that would bring the bag count
    // over 99 will put the remaining items in party member inventories if
    // possible. If not enabled any excess will be lost.
    // returns true if at least 1 item added to bag
    // (dumb edge case: if overflow is off & everything is lost it still returns true)
    CBool AcquireEverydayItemInBag(short id, short count, bool overflow);
    bool AcquireEquipment(short id, char count);
    bool AcquireImportantItem(short id, char count);
    bool AcquireGold(int amount);
    int AcquireItem(short id, char count, bool unknown);
    // computes the message to be displayed, e.g. Player obtains an Yggdrasil leaf
    // but doesn't actually display it. type 1 = gold, type 2 = item
#if defined(usa)
    bool AcquireLootAndGetMessage(int type, int idOrAmount, char* outMessage);
#elif defined(jpn)
    bool AcquireLootAndGetMessage(int type, int idOrAmount, char* outMessage, bool fetchName);
#endif

    void LoadItemDataByID(const short* ids, int numIDs);
};
