#ifdef usa

#include "Resource/NounList.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"

bool ReplaceBinFilename(char* output, const char* input, bool);
void* GetFileOrArchiveFile(const char* file, unsigned int* pOutLength, bool unknown, const char* archiveName);
Noun* PopulateNoun(Noun* into, void* file, unsigned int fileLength, short id);

const NounList::TableEntry* NounListBinarySearch(const NounList::NATBase* nat, int id);

static int IDPredicate(const NounList::TableEntry* entry)
{
    if (ALWAYS_FALSE())
        return 0;
    return entry->id;
}

static int ConvertOffsetsToPointers(NounList::NATBase* nat, NounList::TableEntry* entry)
{
    entry->noun.singularName_ = nat->FixStringPointer(entry->noun.singularName_, NULL);
    entry->noun.pluralName_ = nat->FixStringPointer(entry->noun.pluralName_, NULL);
    return true;
}

void NounList::Reset()
{
    memset(&natBase_.header_, 0, sizeof(natBase_.header_));
}

void NounList::Destroy()
{
    Reset();
}

const Noun* NounList::FindByID(unsigned short id) const
{
    return &NounListBinarySearch(&natBase_, id)->noun;
}

const NounList::TableEntry* NounListBinarySearch(const NounList::NATBase* nat, int id)
{
    if (nat == NULL)
        return NULL;
    const NounList::TableEntry* entry = nat->BinarySearch(id, &IDPredicate);
    if (entry == NULL)
        return NULL;
    return entry;
}

Noun* PopulateNoun(Noun* into, void* file, unsigned int fileLength, short id)
{
    if (into == NULL || file == NULL || fileLength == 0 || id < 0)
        return NULL;
    NounList::NATBase nat;
    memset(&nat, 0, sizeof(NounList::NATBase));
    bool outcome;
    nat.Prepare(file, &outcome, &ConvertOffsetsToPointers);
    const NounList::TableEntry* entry = NounListBinarySearch(&nat, id);
    if (entry == NULL)
        return NULL;
    memcpy(into, &entry->noun, sizeof(Noun));
    return into;
}

Noun* GetNounFromListFile(Noun* noun, const char* file, short id, bool unknown, bool lock, const char* archiveName)
{
    if (noun == NULL || file == NULL || id < 0)
        return NULL;
    if (lock)
        BackgroundLoader::AddLockGlobal();

    unsigned int fileLength;
    void* fileData = GetFileOrArchiveFile(file, &fileLength, unknown, archiveName);
    Noun* ret = PopulateNoun(noun, fileData, fileLength, id);

    if (lock)
        BackgroundLoader::RemoveLockGlobal();
    return ret;
}

void* GetFileOrArchiveFile(const char* filename, unsigned int* pOutLength, bool unknown, const char* archiveName)
{
    if (filename == NULL)
        return NULL;

    *pOutLength = 0;
    char replacedFilename[64];
    ReplaceBinFilename(replacedFilename, filename, unknown);

    if (archiveName == NULL)
    {
        LoadFileIntoMemory(replacedFilename, g_fileScratchSpace, pOutLength);
        if (*pOutLength != 0)
            return g_fileScratchSpace;
    }
    else
    {
        void* data = ExtractFileFromGP2(archiveName, replacedFilename, pOutLength);
        if (data != NULL)
            return data;
    }

    return NULL;
}

bool ReplaceBinFilename(char* output, const char* input, bool)
{
    if (output == NULL || input == NULL)
        return false;

    sprintf(output, input);
    char* extension = strstr(output, ".bin");
    if (extension != NULL)
        strcpy(extension, ".nat");
    return true;
}

bool NounList::LoadFromMemory(SafeAllocator* alloc, const void* data, unsigned int length)
{
    if (alloc == NULL || data == NULL || length == 0)
        return false;

    if (alloc == NULL || data == NULL) // ...
        return false;

    memcpy(&natBase_.header_, data, 4);
    int tableSize = natBase_.GetTableSize();
    int bufferSize = natBase_.GetStringSectionSize();

    if (tableSize != 0)
        natBase_.entries_ = (TableEntry*)alloc->Allocate(tableSize);
    else
        natBase_.entries_ = NULL;

    if (bufferSize != 0)
        natBase_.stringData_ = (char*)alloc->Allocate(bufferSize);
    else 
        natBase_.stringData_ = NULL;

    if (natBase_.entries_ != NULL)
        memcpy(natBase_.entries_, (const char*)data + 4, tableSize);

    if (natBase_.stringData_ != NULL)
        memcpy(natBase_.stringData_, (const char*)data + (natBase_.GetTableSize() + 4), bufferSize);
    
    // cast ensures the null check isn't optimized out
    NounList::NATBase::Visitor fixPtrs = (NounList::NATBase::Visitor)&ConvertOffsetsToPointers;
    if (fixPtrs != NULL)
        natBase_.ForEach(fixPtrs);

    natBase_.MarkInitialized();
    return true;
}

bool NounList::LoadFromOwnedMemory(void* data, unsigned int length) 
{
    if (data == NULL || length == 0)
        return false;
    bool outcome;
    natBase_.Prepare(data, &outcome, &ConvertOffsetsToPointers);
    return true;
}

#endif