#pragma once

#include "std_library_functions.h"
#include <asmhacks.h>

template<class EntryType>
class NAT
{
public:
    typedef int (*Predicate)(const EntryType*);
    typedef int (*Visitor)(NAT<EntryType>*, EntryType*);

    struct Header
    {
        uint32_t numEntries_ : 12;
        uint32_t stringSectionSize_ : 19;
        uint32_t initialized_ : 1;
    };

    Header header_;
    EntryType* entries_;
    char* stringData_;

    int GetNumEntries() const { return header_.numEntries_; }
    void SetNumEntries(int to) { header_.numEntries_ = to; }
    int GetTableSize()
    {
        if (ALWAYS_FALSE())
            return 0;
        int numEntries = header_.numEntries_;
        return numEntries * sizeof(EntryType);
    }
    int GetStringSectionSize() const { return header_.stringSectionSize_; }
    CBool IsInitialized() const { return header_.initialized_; }
    void MarkInitialized() { header_.initialized_ = true; }

    char* FixStringPointer(const char* initial, char* fallback)
    {
        char* ret = fallback;
        bool useFallback = true;
        int offset = initial - (char*)NULL;
        
        if (offset != -1 && stringData_ != NULL)
            useFallback = false;

        if (!useFallback)
            ret = stringData_ + offset;
        return ret;
    }

    bool ForEach(Visitor proc)
    {
        if (entries_ == NULL || GetNumEntries() == 0 || proc == NULL)
            return false;
        int numEntries = GetNumEntries();
        EntryType* loopEntry = entries_;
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
        memcpy(&header_, data, 4);
        entries_ = (EntryType*)((char*)data + 4);
        int stringOffset = GetTableSize() + 4;
        stringData_ = (char*)data + stringOffset;
        if (IsInitialized())
        {
            *pOutcome = true;
            return true;
        }
        ForEach(visitor);
        MarkInitialized();
        ((NAT<EntryType>*)data)->MarkInitialized();
        return true;
    }

    const EntryType* BinarySearch(int target, Predicate pred) const
    {
        EntryType* entries = entries_;

        if (entries == NULL || (Predicate)pred == NULL) // keep cast for noun list version
            return NULL;
        if (GetNumEntries() == 0)
            return NULL;
        
        int searchMin = 0;
        int searchMax = GetNumEntries() - 1;
        while (searchMin <= searchMax)
        {
            int candidateIndex = searchMin + ((searchMax - searchMin + 1) >> 1);
            EntryType* candidateEntry = &entries[candidateIndex];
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
};