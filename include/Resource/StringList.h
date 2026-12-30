#pragma once

#include "../Memory/SafeAllocator.h"
#include "NAT.h"

// sizeof == 0x18
// instances exist at 02153694, 021536ac (usa)
// stores a list of strings for a particular purpose, e.g. menu strings
// or yes/no etc
class StringList
{
public:
    struct TableEntry
    {
        short id;
        const char* string;
    };

    typedef NAT<TableEntry> NATBase;

    typedef int (*Predicate)(const TableEntry*);
    typedef int (*Visitor)(NATBase*, TableEntry*);
    
    /* 0x00 */ NAT<TableEntry> natBase_;
    /* 0x0c */ short targetID_;
    /* 0x0e */ short unknown_e_;
    /* 0x10 */ int loaderTaskID_;
    /* 0x14 */ SafeAllocator* allocator_;    

public:
    StringList();

    void Reset();
    void Destroy();

    void LoadFromFileEXT(SafeAllocator* alloc, const char* filename, const char* innerFilename,
        short fileNumber, short target);
    // to load from a gp2, pass (gp2, file in gp2)
    // to load directly from a nat, pass (nat, NULL)
    bool LoadFromFile(const char* filename, const char* innerFilename);
    bool StopLoad();

    bool LoadFromMemory(SafeAllocator* alloc, const void* data, unsigned int length);

    // only loads the strings whose ID is in the specified subset
    bool LoadSubsetFromMemory(SafeAllocator* alloc, void* data, unsigned int length,
        const short* subset, unsigned short subsetSize);

    bool LoadFromOwnedMemory(void* data, unsigned int length);
    bool VerifySize(const void* data, unsigned int predictedLength);
    
    // jpn exclusive
    // only loads the strings whose ID is in the specified subset
    bool LoadSubsetFromFile(SafeAllocator* alloc, const char* natFilename, const short* subset,
        unsigned short subsetSize, short fileNumber, bool requireLock);

    // no idea what this does, only called in one place
    bool UnknownFunction_020e03f0(void* ptr);

    // usa/eur-exclusive
    int GetNumEntries() const;
    const char* GetString(int idx) const;
    // jpn-exclusive
    char* GetAndCopyString(char* buffer, int idx) const;

};

char* GetStringFromNAT(char* buffer, void* nat, unsigned int natLength, int idx);

#if defined(usa)
// fileNumber: in theory, you can put a single %d in the filename (nat / gp2 / both)
// and it will be replaced by this. In practice it doesn't ever seem to be used
char* GetStringFromNAT(char* buffer, const char* natFilename, int idx,
    short fileNumber, bool requireLock, const char* gp2Filename);

#elif defined(jpn)

char* GetStringFromNAT(char* buffer, const char* natFilename, int idx,
    short fileNumber, bool requireLock);

#endif
