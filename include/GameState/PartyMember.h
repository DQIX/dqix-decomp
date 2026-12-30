#pragma once

#include "Combatant.h"
#include "../Resource/ItemData.h"

// sizeof == 0x964 (usa), 0x8cc (jpn)
// exists at GameState+0x474 in an array
class PartyMemberStats
{
public:
    char unk_0[0x16c];
    /* 0x16c */ unsigned short vocationLevels_[13];
    /* 0x186 */ unsigned char revocationCounts_[13];
                // (torso, leg, -, -, -, arm, foot, head, weapon, shield, accessory)
    /* 0x194 */ ItemData equippedItemData_[11];
    char unk_2f4[0x454 - 0x2f4];
    /* 0x454 */ short inventory_[8];
    char unk_464[0x9c - 0x64];
    /* 0x49c.0 */ unsigned char gender_ : 1; // 0 = m, 1 = f (matches nouns)
    unsigned char unk_49c_rest : 7;
    char unk_49d[0x56f - 0x49d];

#if defined(usa) // see func_0208349c
    /* usa: 0x56f, jpn: ----- */ char blankStringBuffer_[1];
    /* usa: 0x570, jpn: ----- */ char torsoArmorName_[0x30];
    /* usa: 0x5a0, jpn: ----- */ char legArmorName_[0x30];
    /* usa: 0x5d0, jpn: ----- */ char armArmorName_[0x30];
    /* usa: 0x600, jpn: ----- */ char footArmorName_[0x30];
    /* usa: 0x630, jpn: ----- */ char headArmorName_[0x30];
    /* usa: 0x660, jpn: ----- */ char weaponName_[0x30];
    /* usa: 0x690, jpn: ----- */ char shieldName_[0x30];
    /* usa: 0x6c0, jpn: ----- */ char accessoryName_[0x30];
#elif defined(jpn)
    /* usa: -----, jpn: 0x56f */ char equippedItemNames_[11][0x15];
#endif
    /* usa: 0x6f0, jpn: 0x658 */ ItemDataExtended extendedItemData_[11];
    char unk_850[0x964 - 0x850]; // jpn: 0x7b8

public:
    void AddHeldItem(short id);
    bool RemoveHeldItemByPosition(int pos);
    bool RemoveHeldItemByType(short id);
    int GetNumHeldItems() const;
    int GetNumHeldItemsOfType(short id) const;
};

class PartyMember : public Combatant
{
public:
    // i don't know where the difference in bytes comes from. might be in combatant
#if defined(usa)
    char unk_140[0x10];
#elif defined(jpn)
    char unk_140[4];
#endif
    // offset 0x150 from the start
    PartyMemberStats* partyMemberStats_;
};