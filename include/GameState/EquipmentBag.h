#pragma once

#define EQUIPMENTBAG_CAPACITY_WEAPON 272
#define EQUIPMENTBAG_CAPACITY_SHIELD 48
#define EQUIPMENTBAG_CAPACITY_TORSO 192
#define EQUIPMENTBAG_CAPACITY_LEGS 96
#define EQUIPMENTBAG_CAPACITY_HEAD 144
#define EQUIPMENTBAG_CAPACITY_ARMS 80
#define EQUIPMENTBAG_CAPACITY_FEET 112
#define EQUIPMENTBAG_CAPACITY_ACCESSORY 64

class EquipmentBag
{
public:
    /* 0x000 */ short weaponIDs_[EQUIPMENTBAG_CAPACITY_WEAPON];
    /* 0x220 */ char weaponCounts_[EQUIPMENTBAG_CAPACITY_WEAPON];

    /* 0x330 */ short shieldIDs_[EQUIPMENTBAG_CAPACITY_SHIELD];
    /* 0x390 */ char shieldCounts_[EQUIPMENTBAG_CAPACITY_SHIELD];

    /* 0x3c0 */ short torsoIDs_[EQUIPMENTBAG_CAPACITY_TORSO];
    /* 0x540 */ char torsoCounts_[EQUIPMENTBAG_CAPACITY_TORSO];

    /* 0x600 */ short legIDs_[EQUIPMENTBAG_CAPACITY_LEGS];
    /* 0x6c0 */ char legCounts_[EQUIPMENTBAG_CAPACITY_LEGS];

    /* 0x720 */ short headIDs_[EQUIPMENTBAG_CAPACITY_HEAD];
    /* 0x840 */ char headCounts_[EQUIPMENTBAG_CAPACITY_HEAD];

    /* 0x8d0 */ short armIDs_[EQUIPMENTBAG_CAPACITY_ARMS];
    /* 0x970 */ char armCounts_[EQUIPMENTBAG_CAPACITY_ARMS];

    /* 0x9c0 */ short footIDs_[EQUIPMENTBAG_CAPACITY_FEET];
    /* 0xaa0 */ char footCounts_[EQUIPMENTBAG_CAPACITY_FEET];

    /* 0xb10 */ short accessoryIDs_[EQUIPMENTBAG_CAPACITY_ACCESSORY];
    /* 0xb90 */ char accessoryCounts_[EQUIPMENTBAG_CAPACITY_ACCESSORY];

    /* 0xbd0 */ short* pIDArrays_[8];
    /* 0xbf0 */ char* pCountArrays_[8];

    /* 0xc10 */ short capacities_[8];
    /* 0xc20 */ unsigned char bagIndices_[8];
                // Looks to be 0 always. Saved when entering multiplayer and restored on leaving?
                // But it never changes otherwise...? At least not by function calls
    /* 0xc28 */ unsigned char unknownField_c28_[8];

public:
    void Reset();
    bool AddItems(short id, char count, int bag);
    // returns true if at least one item was successfully removed
    bool RemoveItems(short id, char count, int bag);

    bool CompressSpace(int bag);
    short* GetIDArray(unsigned int n);
    inline const short* GetIDArray(unsigned int n) const
    {
        return (const_cast<EquipmentBag*>(this))->GetIDArray(n);
    }

    char* GetCountArray(unsigned int n);
    inline const char* GetCountArray(unsigned int n) const
    {
        return (const_cast<EquipmentBag*>(this))->GetCountArray(n);
    }
    short GetBagCapacity(unsigned int n) const;

    short GetNumItemsInBag(unsigned int n) const;
    unsigned char GetBagUnknownField(unsigned int n) const;
    void SetBagUnknownField(unsigned int n, unsigned char value);

    // Get the Nth non-empty entry in the given bag
    short GetNthItemID(unsigned int bag, unsigned int idx) const;
    // Get the Nth non-empty entry in the given bag
    char GetNthItemCount(unsigned int bag, unsigned int idx) const;

    char GetItemCount(short id, unsigned int bag) const;
    bool RemoveItem(short id, unsigned int bag);

    // returns true on failure?
    // Gets weapons in the bag of the given type + the currently equipped one.
    bool GetAvailableWeapons(int partyMember, int type, short* outIDs, short* outNumWritten) const;

    // for example, with input n = 2, the output will be 4, because
    // type #2 as shown to the player (headgear) is stored in position
    // #4 here.
    static unsigned char TypeIndexToStorageIndex(unsigned int n);
    short FindItem(short id, unsigned int bag) const;

    bool SetBagItemSlot(int position, unsigned int bag, short id, char count);
};
