#include "GameState/PartyState.h"
#include "GameState/InventoryBag.h"
#include "GameState/GameState.h"

#ifdef jpn
#define func_02053c6c func_02054fe4
#endif

extern "C"
{
    // get party member stats/data
    PartyMemberStats* func_02053c6c(PartyMember*);
}

// more functions to follow...

short PartyState::GetItemCount(short itemID) const
{
    if (itemID < 0)
        return 0;

    short total = 0;
    total += everydayItems_.GetItemCount(itemID);;
    total += equipment_.GetItemCount(itemID, 9);
    total += importantItems_.GetItemCount(itemID);
    return total;
}

short PartyState::GetItemCountWithin(int inventoryID, short itemID) const
{
    GameState* gs = GameState::GetInstance();
    short total = 0;
    CBool isPlayerInventory = inventoryID >= 0 && inventoryID <= 3;
    if (isPlayerInventory)
    {
        PartyMember* member = (PartyMember*)gs->GetObject100(inventoryID);
        if (member == NULL)
            return 0;
        PartyMemberStats* memberStats = func_02053c6c(member);
        if (memberStats == NULL)
            return 0;
        total += memberStats->GetNumHeldItemsOfType(itemID);
    }
    else if (inventoryID == 4)
        total = everydayItems_.GetItemCount(itemID);
    else if (inventoryID == 5)
        total = equipment_.GetItemCount(itemID, 9);
    else if (inventoryID == 6)
        total = importantItems_.GetItemCount(itemID);
    return total;
}

short PartyState::GetTotalNumHeldItems() const
{
    short counter = 0;
    GameState* gs = GameState::GetInstance();
    for (int i = 0; i < partySize_; i++)
    {
        PartyMember* member = (PartyMember*)gs->GetObject100(partyObjectIndices_[i]);
        if (member == NULL)
            continue;

        PartyMemberStats* memberData = func_02053c6c(member);
        if (memberData == NULL)
            continue;

        counter += memberData->GetNumHeldItems();
    }
    return counter;
}

bool PartyState::RemoveItem(short id)
{
    if (id < 0)
        return false;

    if (everydayItems_.RemoveItem(id, 1))
        return true;

    if (equipment_.RemoveItem(id, 9))
        return true;

    if (importantItems_.RemoveItem(id, 1))
        return true;

    GameState* gs = GameState::GetInstance();
    for (unsigned char i = 0; i < partySize_; i++)
    {
        PartyMember* member = (PartyMember*)gs->GetObject100(partyObjectIndices_[i]);
        if (member == NULL)
            continue;
        PartyMemberStats* memberData = func_02053c6c(member);
        if (memberData == NULL)
            continue;
        if (memberData->RemoveHeldItemByType(id))
            return true;   
    }

    return false;
}

// more functions to follow...