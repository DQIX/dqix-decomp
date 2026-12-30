#include "GameState/PartyMember.h"

// more functions to follow...

void PartyMemberStats::AddHeldItem(short id)
{
    if (id < 0)
        return;

    for (int i = 0; i < 8; i++)
    {
        if (inventory_[i] >= 0)
            continue;
        
        inventory_[i] = id;
        return;
    }
}

bool PartyMemberStats::RemoveHeldItemByPosition(int pos)
{
    if (pos < 0 || pos >= 8)
        return;

    inventory_[pos] = -1;

    for (int i = pos; i < 7; i++)
    {
        inventory_[i] = inventory_[i + 1];
        inventory_[i + 1] = -1;
    }
}

bool PartyMemberStats::RemoveHeldItemByType(short id)
{
    if (id < 0)
        return false;

    bool itemFound = false;
    for (int i = 0; i < 8; i++)
    {
        if (id != inventory_[i])
            continue;
        
        inventory_[i] = -1;
        itemFound = true;
        break;
    }

    if (itemFound)
    {
        for (int i = 0; i < 7; i++)
        {
            if (inventory_[i] < 0)
            {
                inventory_[i] = inventory_[i + 1];
                inventory_[i + 1] = -1;
            }
        }
    }

    return itemFound;
}

int PartyMemberStats::GetNumHeldItems() const
{
    int counter = 0;
    for (int i = 0; i < 8; i++)
    {
        if (inventory_[i] > 0)
            counter++;
    }
    return counter;
}

int PartyMemberStats::GetNumHeldItemsOfType(short id) const
{
    if (id < 0)
        return 0;
    int counter = 0;
    for (int i = 0; i < 8; i++)
    {
        short loopItem = inventory_[i];
        if (loopItem < 0)
            break;
        if (loopItem == id)
            counter++;
    }
    return counter;
}

// more functions to follow...