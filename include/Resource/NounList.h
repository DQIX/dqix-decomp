#pragma once

#include "../Util/Grammar.h"
#include "NAT.h"

#ifdef usa

// sizeof == 0xc.
// Dictionary for custom nouns with a specified singular name and plural
// name. Used by (files in) itemname.gp2 in international versions.
class NounList
{
public:
    struct TableEntry
    {
        /* 0x00 */ Noun noun;
        /* 0x0c */ unsigned short id;
    };

    typedef NAT<TableEntry> NATBase;

    NAT<TableEntry> natBase_;

public:
    void Reset();
    void Destroy();

    const Noun* FindByID(unsigned short id) const;

    bool LoadFromOwnedMemory(void* data, unsigned int length);
    bool LoadFromMemory(SafeAllocator* alloc, const void* data, unsigned int length);
};

Noun* GetNounFromListFile(Noun* noun, const char* file, short id, bool unknown,
    bool lock, const char* archiveName);

#endif