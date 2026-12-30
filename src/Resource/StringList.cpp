#include "Resource/StringList.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include <globaldefs.h>
#include <asmhacks.h>

#if defined(jpn)
#define func_02072aa8 func_02073c38
#define func_020da150 func_020dbb58
#endif

extern "C"
{
    void func_02072aa8(void*, void*, int);
    // allocate & copy string
    char* func_020da150(SafeAllocator*, const char*);
}

#if defined(jpn)
void* GetNAT(const char* natFilename, unsigned int* outLength, short unused);
bool CopyAndReplaceFilename(char* dst, const char* src, short unused);
#else
void* GetNAT(const char* natFilename, unsigned int* outLength, short unused, const char* gp2Filename);
bool CopyAndReplaceFilename(char* dst, const char* src, short unused);
#endif

static int IDPredicate(const StringList::TableEntry* entry)
{
    return entry->id;
}

static int ConvertOffsetsToPointers(NAT<StringList::TableEntry>* nat, StringList::TableEntry* entry)
{
    entry->string = nat->FixStringPointer(entry->string, NULL);
    return true;
}

StringList::StringList()
{
    Reset();
}

void StringList::Reset()
{
    memset(&natBase_, 0, sizeof(NATBase));
    targetID_ = -1;
    loaderTaskID_ = -1;
    StopLoad();
}

void StringList::Destroy()
{
    StopLoad();
    Reset();
}

void StringList::LoadFromFileEXT(SafeAllocator* alloc, const char* filename,
    const char* innerFilename, short fileNumber, short target)
{
    StopLoad();
    Reset();
    allocator_ = alloc;
    targetID_ = target;
    unknown_e_ = 1;
    if (fileNumber >= 0)
    {
        char replacedFilename[64];
        CopyAndReplaceFilename(replacedFilename, filename, fileNumber);
        if (innerFilename != NULL)
        {
            char replacedInnerName[32];
            CopyAndReplaceFilename(replacedInnerName, innerFilename, fileNumber);
            LoadFromFile(replacedFilename, replacedInnerName);
        }
        else
            LoadFromFile(replacedFilename, NULL);
    }
    else
    {
        if (innerFilename != NULL)
            LoadFromFile(filename, innerFilename);
        else
            LoadFromFile(filename, NULL);
    }
}

bool StringList::LoadFromFile(const char* filename, const char* innerFilename)
{
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    switch (unknown_e_)
    {
    case 1:
        if (filename == NULL)
        {
            StopLoad();
            return true;
        }
        loaderTaskID_ = (innerFilename != NULL) ?
            loader->QueueLoadFileInGP2(filename, innerFilename, NULL) :
            loader->QueueLoadFile(filename, NULL);
        unknown_e_ = 2;
        return LoadFromFile(NULL, NULL);
    case 2:
        if (loader->GetTaskStatus(loaderTaskID_) == 0)
            return false;
        unknown_e_ = 3;
        return LoadFromFile(NULL, NULL);
    case 3:
    {
        void* fileData = NULL;
        unsigned int fileSize = 0;
        loader->GetLoadedFileByID(loaderTaskID_, &fileData, &fileSize);
        if (targetID_ < 0)
        {
            LoadFromMemory(allocator_, fileData, fileSize);
        }
        else
        {
            short searchIndex = targetID_;
            LoadSubsetFromMemory(allocator_, fileData, fileSize, &searchIndex, 1);
        }
        StopLoad();
        return true;
    }
    }
    return true;
}

bool StringList::StopLoad()
{
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (loaderTaskID_ >= 0)
    {
        loader->RemoveTask(loaderTaskID_);
        loaderTaskID_ = -1;
    }
    unknown_e_ = 0;
    allocator_ = NULL;
    return true;
}

bool StringList::LoadFromMemory(SafeAllocator* alloc, const void* data, unsigned int length)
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
    Visitor fixPtrs = (Visitor)&ConvertOffsetsToPointers;
    if (fixPtrs != NULL)
        natBase_.ForEach(fixPtrs);

    natBase_.MarkInitialized();
    return true;
}

static inline void CopyEntry(StringList::TableEntry* dst, StringList::TableEntry* src)
{
    dst->id = src->id;
    dst->string = src->string;
}

static inline void SwapEntries(StringList::TableEntry* a, StringList::TableEntry* b)
{
    StringList::TableEntry tmp = *a;
    CopyEntry(a, b);
    CopyEntry(b, &tmp);
}

bool StringList::LoadSubsetFromMemory(SafeAllocator* alloc, void* data,
    unsigned int length, const short* validIndices, unsigned short numValidIndices)
{
    if (alloc == NULL || data == NULL || length == 0 || validIndices == NULL || numValidIndices == 0)
        return false;
    memset(&natBase_, 0, sizeof(NATBase));
    
    NATBase natCopy;
    bool outcome;
    memset(&natCopy, 0, sizeof(NATBase));
    natCopy.Prepare(data, &outcome, NULL);

    const short* pSearchTarget = validIndices;
    int numMatching = 0;
    TableEntry* writeDst;
    int searchIdx;
    int searchEnd = numValidIndices;
    for (searchIdx = 0; searchIdx < searchEnd; searchIdx++, pSearchTarget++)
    {
        if (natCopy.BinarySearch(*pSearchTarget, &IDPredicate) != NULL)
            numMatching++;
    }

    natBase_.entries_ = (TableEntry*)alloc->Allocate(numMatching * sizeof(TableEntry));
    if (natBase_.entries_ != NULL)
    {
        natBase_.SetNumEntries(numMatching);
        pSearchTarget = validIndices;
        writeDst = natBase_.entries_;
        for (searchIdx = 0; searchIdx < searchEnd; searchIdx++, pSearchTarget++)
        {
            const TableEntry* found = natCopy.BinarySearch(*pSearchTarget, &IDPredicate);
            if (found == NULL)
                continue;
            const char* name = natCopy.FixStringPointer(found->string, NULL);
            writeDst->id = found->id;
            writeDst->string = func_020da150(alloc, name);
            writeDst++;
        }
    }

    // cocktail shaker sort?!
    if (numMatching >= 2 && this != NULL)
    {
        int numEntries = natBase_.GetNumEntries();
        if (natBase_.entries_ != NULL && numEntries != 0)
        {
            int fwdIndex;
            int backIndex;
            int upperLimit = numEntries - 1;
            int lowerLimit = 0;
            while (true)
            {
                backIndex = -1;
                TableEntry* sortCursor = natBase_.entries_ + lowerLimit;
                for (fwdIndex = lowerLimit; fwdIndex < upperLimit; sortCursor++, fwdIndex++)
                {
                    if (sortCursor[0].id > sortCursor[1].id)
                    {
                        TableEntry* otherEntry = sortCursor + 1;
                        backIndex = fwdIndex;
                        SwapEntries(sortCursor, otherEntry);
                    }
                }
                if (backIndex == -1)
                    break;
                upperLimit = backIndex;
                TableEntry* nextEntry;
                TableEntry* currentEntry = natBase_.entries_ + upperLimit;
                int lastBackSwap = -1;
                while (backIndex > lowerLimit)
                {
                    nextEntry = currentEntry - 1;
                    if (nextEntry->id > currentEntry->id)
                    {
                        lastBackSwap = backIndex;
                        TableEntry temp = *currentEntry;
                        CopyEntry(currentEntry, nextEntry);
                        CopyEntry(nextEntry, &temp);
                    }
                    currentEntry = nextEntry;
                    backIndex--;
                }
                if (lastBackSwap == -1)
                    break;
                lowerLimit = lastBackSwap;
            }
        }
    }

    return true;
}

bool StringList::LoadFromOwnedMemory(void* data, unsigned int length)
{
    if (data == NULL || length == 0)
        return false;
    bool outcome;
    natBase_.Prepare(data, &outcome, &ConvertOffsetsToPointers);
    return true;
}

bool StringList::VerifySize(const void* argData, unsigned int predictedLength)
{
    NATBase* data = (NATBase*)argData;
    if (data == NULL || predictedLength == 0)
        return false;
    unsigned int trueLength = 4 + data->GetNumEntries() * 8 + data->GetStringSectionSize();
    return trueLength == predictedLength;
}

#ifdef jpn
bool StringList::LoadSubsetFromFile(SafeAllocator* alloc, const char* natFilename,
    const short* searchIndices, unsigned short numSearchIndices, short fileNumber, bool requireLock)
{
    if (requireLock)
        BackgroundLoader::AddLockGlobal();
    
    unsigned int natLength;
    void* nat = GetNAT(natFilename, &natLength, fileNumber);
    bool success = LoadSubsetFromMemory(alloc, nat, natLength, searchIndices, numSearchIndices);

    if (requireLock)
        BackgroundLoader::RemoveLockGlobal();
    return success;
}
#endif

bool StringList::UnknownFunction_020e03f0(void* ptr)
{
    if (ptr == NULL)
        return false;
    func_02072aa8(ptr, natBase_.entries_, GetNumEntries());
    return true;
}

int StringList::GetNumEntries() const
{
    return natBase_.GetNumEntries();
}

const char* StringListNATGetString(const NAT<StringList::TableEntry>* nat, int idx);

const char* StringList::GetString(int idx) const
{
    return StringListNATGetString(&natBase_, idx);
}

char* StringList::GetAndCopyString(char* buffer, int idx) const
{
    if (buffer == NULL)
        return NULL;
    const char* src = StringListNATGetString(&natBase_, idx);
    if (src == NULL)
    {
        *buffer = '\0';
        return NULL;
    }
    strcpy(buffer, src);
    return buffer;
}

const char* StringListNATGetString(const NAT<StringList::TableEntry>* nat, int idx)
{
    if (nat == NULL)
        return NULL;
    const StringList::TableEntry* result = nat->BinarySearch(idx, &IDPredicate);
    if (result != NULL)
        return result->string;
    return NULL;
}

char* GetStringFromNAT(char* buffer, void* nat, unsigned int natLength, int idx)
{
    if (buffer == NULL || nat == NULL || natLength == 0 || idx < 0)
        return NULL;
    NAT<StringList::TableEntry> natHandle;
    memset(&natHandle, 0, sizeof(NAT<StringList::TableEntry>));
    bool outcome;
    natHandle.Prepare(nat, &outcome, &ConvertOffsetsToPointers);
    const char* result = StringListNATGetString(&natHandle, idx);
    if (result == NULL)
    {
        *buffer = '\0'; // write out empty string
        return NULL;
    }
    strcpy(buffer, result);
    return buffer;
}

char* GetStringFromNAT(char* buffer, const char* natFilename, int idx,
    short number, bool requireLock
#if !defined(jpn)
    , const char* gp2Filename
#endif
){
    if (buffer == NULL || natFilename == NULL || idx < 0)
        return NULL;
    if (requireLock)
        BackgroundLoader::AddLockGlobal();
    unsigned int natLength;
#if defined(jpn)
    GetNAT(natFilename, &natLength, number);
    char* result = GetStringFromNAT(buffer, g_fileScratchSpace, natLength, idx);
#else
    void* nat = GetNAT(natFilename, &natLength, number, gp2Filename);
    char* result = GetStringFromNAT(buffer, nat, natLength, idx);
#endif
    if (requireLock)
        BackgroundLoader::RemoveLockGlobal();
    return result;
}

void* GetNAT(const char* natFilename, unsigned int* outLength, short number
#ifdef usa
    , const char* gp2Filename
#endif
){
    if (natFilename == NULL)
        return NULL;
    *outLength = 0;
    char replacedNatName[64];
    CopyAndReplaceFilename(replacedNatName, natFilename, number);
#ifdef usa
    if (gp2Filename == NULL)
    {
#endif
        LoadFileIntoMemory(replacedNatName, g_fileScratchSpace, outLength);
        if (*outLength != 0)
            return g_fileScratchSpace;
#ifdef usa
    }
    else
    {
        void* extraction = ExtractFileFromGP2(gp2Filename, replacedNatName, outLength);
        if (extraction != NULL)
            return extraction;
    }
#endif
    return NULL;
}

bool CopyAndReplaceFilename(char* dst, const char* src, short number)
{
    if (dst == NULL || src == NULL)
        return false;
    
    sprintf(dst, src, number);
    char* extension = strstr(dst, ".bin");
    if (extension != NULL)
        strcpy(extension, ".nat");
    return true;
}