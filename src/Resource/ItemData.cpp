#include "Resource/ItemData.h"

#ifdef jpn
#define data_020ee794 data_020ee89a

#define func_020da150 func_020dbb58
#define func_020de1d4 func_020dfb50
#endif

extern const short data_020ee794[2];

extern "C"
{
    // allocate and copy a string
    char* func_020da150(SafeAllocator*, const char*);
    
    void func_020de1d4(void*);
}

bool FilterItemsByID(SafeAllocator* alloc, ItemDataNAT* output, const ItemDataNAT* input,
    const short* ids, short numIDs);
bool FilterItemsByTypeSubtype(SafeAllocator* alloc, ItemDataNAT* output, const ItemDataNAT* input,
    const unsigned char* types, short numTypes, const unsigned char* subtypes, short numSubtypes);

bool CopyAndAppendSingleEntry(SafeAllocator* alloc, ItemDataNAT* outputContainer,
    ItemData* outputEntry, ItemDataExtended** ppOutputExtraEntry,
    const ItemDataNAT* inputContainer, const ItemData* inputEntry);
bool CopySingleEntry(ItemDataNAT*, ItemData*, const ItemDataNAT*, const ItemData*);

static inline ItemData* AllocateItemData(SafeAllocator* alloc, int numEntries, int numExtraEntries)
{
#ifdef __MWERKS__
    return (ItemData*)alloc->Allocate((numEntries + numExtraEntries) * sizeof(ItemData));
#else
    // ItemData and ItemDataExtended can be different sizes on other compilers
    return (ItemData*)alloc->Allocate(numEntries * sizeof(ItemData) + numExtraEntries * sizeof(ItemDataExtended));
#endif
}

static int IDPredicate(const ItemData* entry)
{
    return entry->itemID;
}

int ConvertOffsetsToPointers(ItemDataNAT* nat, ItemData* entry)
{
    entry->name = nat->FixStringPointer(entry->name, NULL);
    return true;
}

bool ItemDataNAT::FixExtraPointers()
{
    ItemDataExtended* extraEntries = (ItemDataExtended*)(entries_ + header_.numEntries_);
    ItemData* loopEntry = entries_;
    int numEntries = header_.numEntries_;
    for (int i = 0; i < numEntries; i++)
    {
        ItemDataExtended* loopExtraEntry = NULL;
        if ((int)loopEntry->extra != -1)
        {
            loopExtraEntry = extraEntries + (int)loopEntry->extra;
        }

        loopEntry->extra = loopExtraEntry;
    
        loopEntry++;
    }
    ConfigureDebugItems();

    return true;
}

bool ItemDataNAT::ConfigureDebugItems()
{
    const short* pItemID = data_020ee794;
    for (int i = 0; i < 2; i++, pItemID++)
    {
        ItemData* entry = BinarySearch(*pItemID, &IDPredicate);
        if (entry != NULL)
            entry->unknown_16 = 0xfc;
    }
    return true;
}

bool ItemDataNAT::LoadFromOwnedMemory(void* data, unsigned int length)
{
    if (data == NULL || length == 0)
        return false;

    bool outcome;
    Prepare(data, &outcome, &ConvertOffsetsToPointers);
    if (outcome)
        return true;
    return FixExtraPointers();
}

ItemDataList::ItemDataList()
{
    Reset();
}

void ItemDataList::Reset()
{
    memset(&natBase_, 0, sizeof(ItemDataNAT));
    sorted_ = false;
}

void ItemDataList::Destroy()
{
    Reset();
}

bool ItemDataList::LoadAllItemData(SafeAllocator* alloc, const void* argData, unsigned int length)
{
    const unsigned char* data = (const unsigned char*)argData;
    if (alloc == NULL || data == NULL || length == 0)
        return false;

    if (alloc != NULL && data != NULL)
    {
        memcpy(&natBase_.header_, data, sizeof(ItemDataNAT::Header));
        int tableSize = natBase_.GetTableSize();
        int stringSize = natBase_.header_.stringSectionSize_;

        if (tableSize == 0)
            natBase_.entries_ = NULL;
        else 
            natBase_.entries_ = (ItemData*)alloc->Allocate(tableSize);

        if (stringSize == 0)
            natBase_.stringData_ = NULL;
        else
            natBase_.stringData_ = (char*)alloc->Allocate(stringSize);

        if (natBase_.entries_ != NULL)
            memcpy(natBase_.entries_, data + sizeof(ItemDataNAT::Header), tableSize);

        if (natBase_.stringData_ != NULL)
            memcpy(natBase_.stringData_, data + (natBase_.GetTableSize() + sizeof(ItemDataNAT::Header)), stringSize);

        if ((const void*)&ConvertOffsetsToPointers != NULL)
            natBase_.ForEach(&ConvertOffsetsToPointers);
        
        natBase_.header_.initialized_ = true;
    }

    return natBase_.FixExtraPointers();
}

bool ItemDataList::LoadItemDataByID(SafeAllocator* alloc,
    void* data, unsigned int length, short id)
{
    return LoadItemDataByID(alloc, data, length, &id, 1);
}

bool ItemDataList::LoadItemDataByID(SafeAllocator* alloc, 
    void* data, unsigned int length, const short* ids, unsigned short numIDs)
{
    memset(&natBase_, 0, sizeof(ItemDataNAT));
    if (alloc == NULL || data == NULL || length == 0 || ids == NULL || numIDs == 0)
        return false;
    ItemDataNAT tempNat;
    tempNat.LoadFromOwnedMemory(data, length);
    bool success = FilterItemsByID(alloc, &natBase_, &tempNat, ids, numIDs);
    sorted_ = success && natBase_.header_.numEntries_ > 1;
    return success;
}

bool ItemDataList::LoadItemDataByType(SafeAllocator *alloc,
    void *data, unsigned int length, unsigned char type)
{
    return LoadItemDataByType(alloc, data, length, &type, 1);
}

bool ItemDataList::LoadItemDataByType(SafeAllocator *alloc, void *data,
    unsigned int length, const unsigned char *types, short numTypes)
{
    memset(&natBase_, 0, sizeof(ItemDataNAT));
    if (alloc == NULL || data == NULL || length == 0 || types == NULL || numTypes == 0)
        return false;
    ItemDataNAT tempNat;
    tempNat.LoadFromOwnedMemory(data, length);
    bool success = FilterItemsByTypeSubtype(alloc, &natBase_, &tempNat, types, numTypes, NULL, 0);
    sorted_ = success && natBase_.header_.numEntries_ > 1;
    return success;
}

ItemData* ItemDataList::Search(short targetID)
{
    if (targetID < 0)
        return NULL;

    if (sorted_)
        return natBase_.BinarySearch(targetID, &IDPredicate);
    else
        return natBase_.LinearSearch(targetID, &IDPredicate);
}

bool FilterItemsByID(SafeAllocator* alloc, ItemDataNAT* output, const ItemDataNAT* input,
    const short* ids, short numIDs)
{
    if (output == NULL || input == NULL || ids == NULL || numIDs == 0)
        return false;
    
    ItemData* outEntries = output->entries_;
    if (input->entries_ == NULL)
        return false;

    if (alloc != NULL && outEntries == NULL)
    {
        int copyOfNumIDs = numIDs;
        int numMatchingEntries = 0;
        int numExtraMatchingEntries = 0;
        const short* loopID = ids;
        for (int i = 0; i < copyOfNumIDs; i++, loopID++)
        {
            short currentID = *loopID;
            if (currentID < 0)
                continue;
            const ItemData* result = input->BinarySearch(currentID, &IDPredicate);
            if (result == NULL)
                continue;
            bool isDuplicate = false;
            const short* loopPrevID = ids;
            for (int j = 0; j < i; j++, loopPrevID++)
            {
                if (*loopPrevID == currentID)
                {
                    isDuplicate = true;
                    break;
                }
            }
            if (isDuplicate)
                continue;
            numMatchingEntries++;
            if (result->extra != NULL)
                numExtraMatchingEntries++;
        }

        // bug: we allocate the wrong number (but I think we allocate too many)
        outEntries = AllocateItemData(alloc, numMatchingEntries, copyOfNumIDs);
        output->header_.numEntries_ = numMatchingEntries;
        output->header_.numExtraEntries_ = numExtraMatchingEntries;
        output->entries_ = outEntries;
    }

    if (outEntries == NULL)
        return false;

    int numCopied;
    int lookupPosition;
    int maybeCapacity = numIDs;
    output->header_.unknown_4_ = maybeCapacity;
    output->header_.unknown_6_ = output->header_.numExtraEntries_;
    ItemDataExtended* pOutExtraEntries = (ItemDataExtended*)
        (alloc != NULL ? outEntries + maybeCapacity : NULL);
    output->header_.numExtraEntries_ = 0;
    numCopied = 0;

    const short* loopID = ids;
    for (lookupPosition = 0; lookupPosition < maybeCapacity; lookupPosition++, loopID++)
    {
        short currentID = *loopID;
        const ItemData* result = NULL;
        if (currentID >= 0)
            result = input->BinarySearch(currentID, &IDPredicate);
        if (result == NULL)
        {
            if (alloc == NULL)
            {
                outEntries++;
                numCopied++;
            }
            continue;
        }
        if (alloc != NULL)
        {
            bool isDuplicate = false;
            const short* loopPrevID = ids;
            for (int j = 0; j < lookupPosition; j++, loopPrevID++)
            {
                if (*loopPrevID == currentID)
                {
                    isDuplicate = true;
                    break;
                }
            }
            if (isDuplicate)
                continue;
            CopyAndAppendSingleEntry(alloc, output, outEntries, &pOutExtraEntries, input, result);
        }
        else
        {
            CopySingleEntry(output, outEntries, input, result);
        }

        if (numCopied >= maybeCapacity)
            break;
        outEntries++;
        numCopied++;
    }
    output->header_.numEntries_ = numCopied;
    output->header_.hasExtra58_ = false;

    // cocktail shaker sort
    if (alloc != NULL && output->header_.numEntries_ >= 2)
        output->SortEntries(&IDPredicate);

    int maybeFinalCapacity = output->header_.unknown_4_;
    ItemDataExtended* loopExtra = (ItemDataExtended*)
        (output->entries_ + output->header_.numEntries_);
    for (int i = output->header_.numEntries_; i < maybeFinalCapacity; i++, loopExtra++)
        func_020de1d4(loopExtra);
    return true;
}

bool FilterItemsByTypeSubtype(SafeAllocator* alloc, ItemDataNAT* output, const ItemDataNAT* input,
    const unsigned char* types, short numTypes, const unsigned char* subtypes, short numSubtypes)
{
    if (alloc == NULL || output == NULL || input == NULL ||
        ((types == NULL || numTypes == 0) && (subtypes == NULL || numSubtypes == NULL)))
        return false;

    ItemData* outEntries = output->entries_;
    const ItemData* inEntries = input->entries_;
    if (inEntries == NULL)
        return false;

    unsigned int typeBitmask = 0;
    unsigned int subtypeBitmask[2] = { 0, 0 };

    if (types == NULL)
        typeBitmask = -1;
    else
    {
        const unsigned char* loopType = types;
        for (int i = 0; i < numTypes; loopType++, i++)
            typeBitmask |= 1 << *loopType;
    }

    if (subtypes == NULL)
    {
        subtypeBitmask[0] = -1;
        subtypeBitmask[1] = -1;
    }
    else
    {
        const unsigned char* loopSubtype = subtypes;
        for (int i = 0; i < numSubtypes; i++, loopSubtype++)
            subtypeBitmask[i >> 5] |= 1 << (*loopSubtype & 0x1f);
    }

    int numInputEntries = input->header_.numEntries_;
    int numMatchingEntries;
    if (alloc != NULL && outEntries == NULL)
    {
        numMatchingEntries = 0;
        int numExtraMatchingEntries = 0;
        for (int i = 0; i < numInputEntries; i++, inEntries++)
        {
            if (!(typeBitmask & (1 << inEntries->itemType)))
                continue;
            if (!((1 << (inEntries->itemSubtype & 0x1f)) & subtypeBitmask[0]))
                continue;
            numMatchingEntries++;
            if (inEntries->extra != NULL)   
                numExtraMatchingEntries++;
        }

        inEntries = input->entries_;
        outEntries = AllocateItemData(alloc, numMatchingEntries, numExtraMatchingEntries);
        output->header_.numEntries_ = numMatchingEntries;
        output->header_.numExtraEntries_ = numExtraMatchingEntries;
        output->entries_ = outEntries;
    }

    if (outEntries == NULL)
        return false;

    numMatchingEntries = output->header_.numEntries_;
    output->header_.unknown_4_ = numMatchingEntries;
    output->header_.unknown_6_ = output->header_.numExtraEntries_;

    ItemDataExtended* pOutExtraEntries = (ItemDataExtended*)
        (alloc != NULL ? outEntries + numMatchingEntries : NULL);
    output->header_.numExtraEntries_ = 0;
    int numEntriesWritten = 0;
    for (int i = 0; i < numInputEntries; i++, inEntries++)
    {
        if (!(typeBitmask & (1 << inEntries->itemType)))
            continue;
        if (!((1 << (inEntries->itemSubtype & 0x1f)) & subtypeBitmask[0]))
            continue;
        
        CopyAndAppendSingleEntry(alloc, output, outEntries, &pOutExtraEntries, input, inEntries);
        if (numEntriesWritten >= numMatchingEntries)
            break;
        outEntries++;
        numEntriesWritten++;
    }
    output->header_.numEntries_ = numEntriesWritten;
    output->header_.hasExtra58_ = false;
    return true;
}

bool CopyAndAppendSingleEntry(SafeAllocator* alloc, ItemDataNAT* outputContainer,
    ItemData* outputEntry, ItemDataExtended** ppOutputExtraEntry,
    const ItemDataNAT* inputContainer, const ItemData* inputEntry)
{
    memcpy(outputEntry, inputEntry, sizeof(ItemData));
    if (inputEntry->name != NULL)
        outputEntry->name = func_020da150(alloc, inputEntry->name);
    else
        outputEntry->name = NULL;
    outputEntry->extra = NULL;

    if (inputEntry->extra != NULL)
    {
        ItemDataExtended* outExtraEntry = *ppOutputExtraEntry;
        if (outExtraEntry != NULL)
        {
            outputEntry->extra = outExtraEntry;
            *ppOutputExtraEntry = outExtraEntry + 1;
            memcpy(outputEntry->extra, inputEntry->extra, sizeof(ItemData));
            outputContainer->header_.numExtraEntries_++;
        }
    }

    return true;
}

bool CopySingleEntry(ItemDataNAT* outputContainer, ItemData* outputEntry,
    const ItemDataNAT* inputContainer, const ItemData* inputEntry)
{
    char* oldOutName = outputEntry->name;
    ItemDataExtended* oldOutExtra = outputEntry->extra;
    memcpy(outputEntry, inputEntry, sizeof(ItemData));
    outputEntry->name = oldOutName;
    outputEntry->extra = oldOutExtra;

    const char* inputName = inputEntry->name;
    if (outputEntry->name != NULL)
    {
        if (inputName != NULL)
            strcpy(outputEntry->name, inputName);
        else
            outputEntry->name[0] = 0;
    }

    if (outputEntry->extra != NULL && inputEntry->extra != NULL)
    {
        memcpy(outputEntry->extra, inputEntry->extra, sizeof(ItemDataExtended));
        outputContainer->header_.numExtraEntries_++;
    }

    return true;
}

void fake_function_to_force_emission()
{
    ItemDataNAT nat;
    nat.Prepare(0, 0, 0);
}