#pragma once

#include <globaldefs.h>
#include "std_library_functions.h"
#include <asmhacks.h>
#include "../Memory/SafeAllocator.h"

#ifdef jpn
#define func_020836e4 func_02083fdc
#endif

// I don't like exposing this in a header but this is almost certainly
// needed within an inline
extern "C"
{
    // types are ItemDataNAT::Entry
    // ItemDataNAT::Entry::operator=
    void func_020836e4(void*, const void*);
}

// sizeof == 0x20
struct ItemDataExtended
{
    char unk[0x20];
};

// sizeof == 0x20
struct ItemData
{
    ItemDataExtended* extra;
    char* name;
    unsigned int itemType : 4; // item type? e.g. 4 = headgear
    unsigned int itemSubtype : 5; // item subtype? e.g. 18 = helmet, 19 = hat
    unsigned int unk_8_9 : 16;
    unsigned int unknown_8_25 : 1;
    unsigned int unk_8_26 : 6;
    unsigned int unk_c_0 : 12;
    // game flag #(3190 + flagIDOffset) represents whether you've
    // acquired this item or not
    unsigned int flagIDOffset : 11;
    unsigned int unk_c_23 : 9;
    char unk_10[6];
    short unknown_16;
    short itemID;
    char unk_1a[0x6];
};

// This is similar to the NAT<> template but I can't figure out how to
// make one consistent version, so here's an analogue instead
class ItemDataNAT
{
public:
    typedef int (*Predicate)(const ItemData*);
    typedef int (*Visitor)(ItemDataNAT*, ItemData*);

    struct Header
    {
        uint16_t numEntries_;
        uint16_t numExtraEntries_ : 15;
        uint16_t hasExtra58_ : 1;
        uint16_t unknown_4_;
        uint16_t unknown_6_;
        uint32_t stringSectionSize_ : 31;
        uint32_t initialized_ : 1;
    };

    Header header_;
    ItemData* entries_;
    char* stringData_;

    int GetNumEntries() const { return header_.numEntries_; }
    void SetNumEntries(int to) { header_.numEntries_ = to; }
    int GetTableSize()
    {
        if (ALWAYS_FALSE())
            return 0;
        int numExtra = header_.numExtraEntries_;
        int numMain = header_.numEntries_;
        int total = header_.hasExtra58_ ? 0x58 : 0;
        total += numExtra * sizeof(ItemDataExtended);
        total += numMain * sizeof(ItemData);
        return total;
    }
    int GetStringSectionSize() const { return header_.stringSectionSize_; }
    CBool IsInitialized() const { return header_.initialized_; }
    void MarkInitialized() { header_.initialized_ = true; }

    char* FixStringPointer(const char* initial, char* fallback)
    {
        int offset = initial - (char*)NULL;
        bool useFallback = true;
        
        if (offset != -1 && stringData_ != NULL)
            useFallback = false;

        if (useFallback)
            return fallback;
        else
            return stringData_ + offset;
    }

    bool ForEach(Visitor proc)
    {
        if (entries_ == NULL || GetNumEntries() == 0 || proc == NULL)
            return false;
        int numEntries = GetNumEntries();
        ItemData* loopEntry = entries_;
        for (int i = 0; i < numEntries; i++, loopEntry++)
        {
            proc(this, loopEntry);
        }
        return true;
    }

    // writes the initialized bit to the provided data!
    bool Prepare(void* data, bool* pOutcome, Visitor visitor)
    {
        *pOutcome = false;
        if (data == NULL)
            return false;
        memcpy(&header_, data, sizeof(Header));
        entries_ = (ItemData*)((char*)data + sizeof(Header));
        int stringOffset = GetTableSize() + sizeof(Header);
        stringData_ = (char*)data + stringOffset;
        if (IsInitialized())
        {
            *pOutcome = true;
            return true;
        }
        ForEach(visitor);
        MarkInitialized();
        ((ItemDataNAT*)data)->MarkInitialized();
        return true;
    }

    ItemData* BinarySearch(int target, Predicate pred)
    {
        ItemData* entries = entries_;

        if (entries == NULL || (Predicate)pred == NULL)
            return NULL;
        if (GetNumEntries() == 0)
            return NULL;
        
        int searchMin = 0;
        int searchMax = GetNumEntries() - 1;
        while (searchMin <= searchMax)
        {
            int candidateIndex = searchMin + ((searchMax - searchMin + 1) >> 1);
            ItemData* candidateEntry = &entries[candidateIndex];
            int outcome = pred(candidateEntry);
            if (outcome == target)
                return candidateEntry;
            else if (outcome > target)
                searchMax = candidateIndex - 1;
            else
                searchMin = candidateIndex + 1;
        }

        return NULL;
    }

    const ItemData* BinarySearch(int target, Predicate pred) const
    {
        return const_cast<ItemDataNAT*>(this)->BinarySearch(target, pred);
    }

    ItemData* LinearSearch(int target, Predicate pred)
    {
        if (entries_ == NULL || (Predicate)pred == NULL)
            return NULL;

        int numEntries = GetNumEntries();
        if (numEntries == 0)
            return NULL;

        ItemData* loopEntry = entries_;
        for (int i = 0; i < numEntries; i++, loopEntry++)
        {
            if (((Predicate)pred)(loopEntry) == target)
                return loopEntry;
        }
        return NULL;
    }

    static inline void SwapEntries(ItemData* a, ItemData* b)
    {
        ItemData tmp = *a;
        func_020836e4(a, b);
        func_020836e4(b, &tmp);
    }

    // cocktail shaker sort
    void SortEntries(Predicate pred)
    {
        if (this == NULL)
            return;
        int numEntries = ((const ItemDataNAT*)this)->header_.numEntries_;
        if (entries_ == NULL || numEntries == 0)
            return;
        int lowerLimit = 0;
        int upperLimit = numEntries - 1;
        while (true)
        {
            int backIndex = -1;
            ItemData* sortCursor = entries_ + lowerLimit;
            for (int fwdIndex = lowerLimit; fwdIndex < upperLimit; sortCursor++, fwdIndex++)
            {
                if (pred(&sortCursor[0]) > pred(&sortCursor[1]))
                {
                    backIndex = fwdIndex;
                    SwapEntries(sortCursor, sortCursor + 1);
                }
            }
            if (backIndex == -1)
                break;
            upperLimit = backIndex;
            int lastBackSwap = -1;
            ItemData* currentEntry = entries_ + upperLimit;
            while (backIndex > lowerLimit)
            {
                ItemData* nextEntry = currentEntry - 1;
                if (pred(nextEntry) > pred(currentEntry))
                {
                    lastBackSwap = backIndex;
                    SwapEntries(currentEntry, nextEntry);
                }
                currentEntry = nextEntry;
                backIndex--;
            }
            if (lastBackSwap == -1)
                break;
            lowerLimit = lastBackSwap;
        }
    }

    bool FixExtraPointers();
    bool ConfigureDebugItems();

    bool LoadFromOwnedMemory(void* data, unsigned int length);
};

class ItemDataList
{
public:
    ItemDataNAT natBase_;
    bool sorted_;

    ItemDataList();

    void Reset();
    void Destroy();

    bool LoadAllItemData(SafeAllocator* alloc, const void* data, unsigned int length);
    bool LoadItemDataByID(SafeAllocator* alloc, void* data, unsigned int length, short id);
    bool LoadItemDataByID(SafeAllocator* alloc, void* data, unsigned int length,
        const short* ids, unsigned short numIDs);
    bool LoadItemDataByType(SafeAllocator* alloc, void* data, unsigned int length, unsigned char type);
    bool LoadItemDataByType(SafeAllocator* alloc, void* data, unsigned int length,
        const unsigned char* types, short numTypes);

    ItemData* Search(short targetID);
};