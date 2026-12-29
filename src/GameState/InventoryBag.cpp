#include "GameState/InventoryBag.h"

void InventoryBag::Populate(short* ids, char* counts, unsigned short capacity)
{
    pItemIDs_ = ids;
    pItemCounts_ = counts;
    capacity_ = capacity;
}

void InventoryBag::Reset()
{
    pItemIDs_ = NULL;
    pItemCounts_ = NULL;
    capacity_ = 0;
}

bool InventoryBag::AddItem(short id, char count)
{
    short* idArray = pItemIDs_;
    char* countArray = pItemCounts_;
    short capacity = capacity_;
    if (id < 0)
        return false;
    if (count <= 0)
        return false;

    bool success = false;
    int position = GetItemPosition(id);
    if (position >= 0)
    {
        success = true;
        if (countArray[position] < 99)
        {
            char remainingSpace = 99 - countArray[position];
            if (count > remainingSpace)
                count = remainingSpace;
            countArray[position] += count;
        }
    }
    else
    {
        for (short i = 0; i < capacity; i++)
        {
            if (idArray[i] >= 0)
                continue;
            
            idArray[i] = id;
            countArray[i] = count;
            success = true;
            break;
        }
    }
    return success;
}

bool InventoryBag::RemoveItem(short id, char count)
{
    short* idArray = pItemIDs_;
    char* countArray = pItemCounts_;
    short position = GetItemPosition(id);

    bool success = false;
    if (position >= 0)
    {
        countArray[position] -= count;
        if (countArray[position] <= 0)
        {
            idArray[position] = -1;
            countArray[position] = 0;
            CompressSpace(position);
        }
        success = true;
    }
    return success;
}

void InventoryBag::CompressSpace(short position)
{
    short* idArray = pItemIDs_;
    char* countArray = pItemCounts_;
    short capacity = capacity_;
    for (short i = position; i < capacity - 1; i++)
    {
        if (countArray[i] != 0)
            continue;
        // Find the next used space and swap its item in
        for (short j = i + 1; j < capacity; j++)
        {
            if (countArray[j] == 0)
                continue;
            idArray[i] = idArray[j];
            countArray[i] = countArray[j];
            idArray[j] = -1;
            countArray[j] = 0;
            break;
        }
    }
}

short InventoryBag::GetItemPosition(short id) const
{
    const short* idArray = pItemIDs_;
    short capacity = capacity_;
    if (id < 0)
        return -1;
    for (short i = 0; i < capacity; i++)
    {
        if (idArray[i] == id)
            return i;
    }
    return -1;
}

char InventoryBag::GetItemCount(short id) const
{
    short* idArray = pItemIDs_;
    char* countArray = pItemCounts_;
    short capacity = capacity_;
    if (id < 0)
        return 0;
    
    for (short i = 0; i < capacity; i++)
    {
        if (idArray[i] == id)
            return countArray[i];
    }

    return 0;
}

int InventoryBag::GetNumItemTypes() const
{
    char* countArray = pItemCounts_;
    short capacity = capacity_;

    short count = 0;
    for (short i = 0; i < capacity; i++)
    {
        if (countArray[i] != 0)
            count++;
    }

    return count;
}

void InventoryBag::RemoveAllItems()
{
    short* idArray = pItemIDs_;
    char* countArray = pItemCounts_;
    short capacity = capacity_;
    for (short i = 0; i < capacity; i++)
    {
        idArray[i] = -1;
        countArray[i] = 0;
    }
}