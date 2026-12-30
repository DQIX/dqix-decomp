#include "GameState/ItemHandle.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "UI/Text.h"
#include "Resource/GameStrings.h"

#ifdef jpn
#define data_02114e20 data_02114ac0
#define func_02012d88 func_02012b50
#define func_02012da4 func_02012b6c
#define func_02053c6c func_02054fe4
#define func_0205ec34 func_0205ff20
#define func_02061bd8 func_02062ec0
#define func_0206df6c func_0206f0c0
#define func_0206dfb0 func_0206f104
#define func_020a0494 func_020a220c
#define func_020a04c8 func_020a2240
#define func_020ac494 func_020adf60
#define func_020ac4c0 func_020adf8c
#endif

extern AllocatorUnion data_02114e20;
#ifdef usa
extern const char* data_020f2a30;
extern const char* data_020f2a38;
#endif

#ifdef jpn
extern const char* data_020f2c98;
#endif

// will be in a header at a later date, holds things like
// number of items/equipment seen
struct BattleRecordsData { char unk[0xb0]; };

extern "C"
{
#ifdef usa
    int func_020100b0(GameState*); // id of party leader
#endif

    void* func_02012d88(AllocatorUnion*, unsigned long);
    void func_02012da4(AllocatorUnion*, const void*);

    // get party member stats
    PartyMemberStats* func_02053c6c(PartyMember*);

    // game flag manager instance
    char* func_0205ec34();

    // some test for automatic npc? returns true on ivor
    bool func_02061bd8(PartyMember*);

    // set game flag
    void func_0206df6c(void*, void*, int, bool);
    // get game flag
    bool func_0206dfb0(void*, void*, int);

    // increase #items acquired
    void func_020a0494(BattleRecordsData*, int);
    // increase #equipment acquired
    void func_020a04c8(BattleRecordsData*, int);

    // save provided battle records data to GameState
    void func_020ac494(const BattleRecordsData*);
    // load battle records data from GameState
    void func_020ac4c0(BattleRecordsData*);

#ifdef jpn
    void func_020e0484(ItemDataList*, SafeAllocator*, const char*, const short*, unsigned short, bool);
#endif
}

static inline CBool IsItemTypeWeapon(unsigned int type)
{
    return type <= 7;
}

// everyday or important
static inline CBool IsItemTypeItem(unsigned int type)
{
    return type >= 8 && type <= 9;
}

void ItemHandle::Reset()
{
    list_.Reset();
    pList_ = NULL;
    name_ = NULL;
    unknown_34_ = 0;
}

void ItemHandle::Destroy()
{
    Reset();
}

void ItemHandle::MarkItemAcquired(const ItemData* item)
{
    if (item == NULL)
        return;

    char* flagMgr = func_0205ec34();

    int flagOffset = (unsigned short)item->flagIDOffset;
    if (flagOffset <= 0)
        return;
    int flagID = flagOffset + 3190;
    if (func_0206dfb0(flagMgr, flagMgr + 0x8c, flagID))
        return;
    
    func_0206df6c(flagMgr, flagMgr + 0x8c, flagID, true);
    BattleRecordsData records;
    func_020ac4c0(&records);

    unsigned char itemType = item->itemType;
    if (IsItemTypeWeapon(itemType))
        func_020a04c8(&records, 1);
    else if (IsItemTypeItem(itemType))
    {
        func_020a0494(&records, 1);
    }
    func_020ac494(&records);
}

int ItemHandle::AcquireEverydayItemByPartyMember(short id, short count,
    int memberID, bool inventoryOverflow, bool bagOverflow, bool preferBag)
{
    bool allocatedHere = false;
    if (pList_ == NULL)
    {
        LoadItemDataByID(&id, 1);
        allocatedHere = true;
    }

    int result = -1;

    const ItemData* itemData = pList_->Search(id);
    if (itemData != NULL)
    {
        PartyMember* member = (PartyMember*)GameState::GetInstance()->GetObject100(memberID);
        if (member == NULL)
            return result;
        if (func_02061bd8(member))
            return result;

        PartyMemberStats* stats = func_02053c6c(member);
        short* inventory = stats->inventory_;
        short numberDone = 0;
        if (inventoryOverflow && preferBag && itemData->unknown_8_25)
        {
            if (AcquireEverydayItemInBag(id, count, bagOverflow))
            {
                result = 1;
                numberDone = count;
            }
        }
        else if (itemData->itemType == 8)
        {
            for (int i = 0; i < 8; i++)
            {
                if (inventory[i] > 0)
                    continue;
                inventory[i] = id;
                result = 0;
                numberDone++;
                MarkItemAcquired(itemData);
                name_ = itemData->name;
                unknown_34_ = member->baseStats_;
                if (numberDone == count)
                    break;
            }
        }

        if ((result == 0 && numberDone < count) || inventoryOverflow)
        {
            short numRemaining = count - numberDone;
            unsigned int itemType = itemData->itemType;
            if (IsItemTypeWeapon(itemType))
            {
                if (AcquireEquipment(id, (char)numRemaining))
                    result = 1;
            }
            else if (itemType == 9)
            {
                if (AcquireImportantItem(id, (char)numRemaining))
                    result = 1;
            }
            else
            {
                if (AcquireEverydayItemInBag(id, numRemaining, bagOverflow))
                    result = 1;
            }
        }
    }
    else
        result = -2;

    if (allocatedHere)
    {
        SignedAllocatorHeader* signedAlloc = alloc_.GetSignedAllocator();
        alloc_.Destroy();
        func_02012da4(&data_02114e20, signedAlloc);
        pList_ = NULL;
    }
    return result;
}

CBool ItemHandle::AcquireEverydayItemInBag(short id, short count, bool overflow)
{
    bool allocatedHere = false;
    if (pList_ == NULL)
    {
        LoadItemDataByID(&id, 1);
        allocatedHere = true;
    }

    CBool success = false;

    const ItemData* itemData = pList_->Search(id);
    if (itemData != NULL)
    {
        GameState* gs = GameState::GetInstance();
        PartyState* partyState = gs->GetPartyState();
        short numberToGoInMainBag = count;
        short numberDone = 0;
        if (overflow)
        {
            int bound = 99 - gs->GetPartyState()->everydayItems_.GetItemCount(id);
            if (bound > count)
                bound = count;
            numberToGoInMainBag = bound;
        }
        success = partyState->everydayItems_.AddItem(id, numberToGoInMainBag);
        numberDone += numberToGoInMainBag;
        if (success)
        {
            MarkItemAcquired(itemData);
            name_ = itemData->name;
            unknown_34_ = gs->GetCartridgeProtagonist()->baseStats_;
        }
        if (numberDone < count && overflow)
        {
            PartyState* partyState = gs->GetPartyState();
            for (int i = 0; i < partyState->partySize_; i++)
            {
                PartyMember* member = 
                    (PartyMember*)gs->GetObject100(partyState->partyObjectIndices_[i]);
                if (member == NULL)
                    continue;
                if (func_02061bd8(member))
                    continue;
                PartyMemberStats* stats = func_02053c6c(member);
                if (stats == NULL)
                    continue;
                for (int j = 0; j < 8; j++)
                {
                    if (stats->inventory_[j] > 0)
                        continue;
                    stats->inventory_[j] = id;
                    MarkItemAcquired(itemData);
                    numberDone++;
                    if (numberDone == count)
                        break;
                }
                if (numberDone == count)
                    break;
            }
        }
    }

    if (allocatedHere)
    {
        SignedAllocatorHeader* signedAlloc = alloc_.GetSignedAllocator();
        alloc_.Destroy();
        func_02012da4(&data_02114e20, signedAlloc);
        pList_ = NULL;
    }
    return success;
}

bool ItemHandle::AcquireEquipment(short id, char count)
{
    bool allocatedHere = false;
    if (pList_ == NULL)
    {
        LoadItemDataByID(&id, 1);
        allocatedHere = true;
    }
    bool success = false;

    const ItemData* itemData = pList_->Search(id);
    if (itemData != NULL)
    {
        PartyState* partyState = GameState::GetInstance()->GetPartyState();
        success = partyState->equipment_.AddItems(id, count, itemData->itemType);
        if (success)
        {
            MarkItemAcquired(itemData);
            name_ = itemData->name;
        }
    }

    if (allocatedHere)
    {
        SignedAllocatorHeader* signedAlloc = alloc_.GetSignedAllocator();
        alloc_.Destroy();
        func_02012da4(&data_02114e20, signedAlloc);
        pList_ = NULL;
    }

    return success;
}

bool ItemHandle::AcquireImportantItem(short id, char count)
{
    bool allocatedHere = false;
    if (pList_ == NULL)
    {
        LoadItemDataByID(&id, 1);
        allocatedHere = true;
    }
    bool success = false;

    const ItemData* itemData = pList_->Search(id);
    if (itemData != NULL)
    {
        PartyState* partyState = GameState::GetInstance()->GetPartyState();
        success = partyState->importantItems_.AddItem(id, count);
        if (success)
        {
            MarkItemAcquired(itemData);
            name_ = itemData->name;
        }
    }

    if (allocatedHere)
    {
        SignedAllocatorHeader* signedAlloc = alloc_.GetSignedAllocator();
        alloc_.Destroy();
        func_02012da4(&data_02114e20, signedAlloc);
        pList_ = NULL;
    }

    return success;
}

bool ItemHandle::AcquireGold(int amountAcquired)
{
    if (amountAcquired < 0)
        return false;

    PartyState* partyState = GameState::GetInstance()->GetPartyState();

    if (9999999 - amountAcquired >= partyState->gold_)
        partyState->gold_ += amountAcquired;
    else 
        partyState->gold_ = 9999999;

    return true;
}

int ItemHandle::AcquireItem(short id, char count, bool a4)
{
    bool allocatedHere = false;
    if (pList_ == NULL)
    {
        LoadItemDataByID(&id, 1);
        allocatedHere = true;
    }
    int result = -1;

    const ItemData* itemData = pList_->Search(id);
    if (itemData == NULL)
        result = -2;
    else
    {
        unsigned int itemType = itemData->itemType;
        if (IsItemTypeWeapon(itemType))
        {
            AcquireEquipment(id, count);
            result = 3;
        }
        else if (itemType == 9)
        {
            AcquireImportantItem(id, count);
            result = 5;
        }
        else if (itemData->unknown_8_25)
        {
            if (AcquireEverydayItemInBag(id, count, false))
                result = 2;
        }
        else
        {
            GameState* gs = GameState::GetInstance();
            PartyState* partyState = gs->GetPartyState();
            short remaining = count;
            for (unsigned char i = 0; i < partyState->partySize_; i++)
            {
                char memberID = partyState->partyObjectIndices_[i];
                PartyMember* member = (PartyMember*)gs->GetObject100(memberID);
                if (member == NULL)
                    continue;
                if (func_02061bd8(member))
                    continue;
                if (a4)
                {
                    int unknownValue = *(unsigned short*)((char*)member->unknown_ptr_130 + 4);
                    if (unknownValue <= 0)
                        continue;
                    if (member->currentStats_ != NULL && member->currentStats_->primaryStats.currHP == 0)
                        continue;
                }
                PartyMemberStats* stats = func_02053c6c(member);
                if (stats == NULL)
                    continue;
                while (remaining != 0)
                {
                    if (stats->GetNumHeldItems() == 8)
                        break;
                    result = AcquireEverydayItemByPartyMember(id, 1, memberID, false, false, false);
                    if (result != 0)
                        break;
                    remaining--;
                }
            }
            if (remaining > 0)
            {
                if (AcquireEverydayItemInBag(id, remaining, false))
                    result = 2;
            }
        }
    }

    if (allocatedHere)
    {
        SignedAllocatorHeader* signedAlloc = alloc_.GetSignedAllocator();
        alloc_.Destroy();
        func_02012da4(&data_02114e20, signedAlloc);
        pList_ = NULL;
    }

    return result;
}

#if defined(usa)
bool ItemHandle::AcquireLootAndGetMessage(int type, int idOrAmount, char* outMessage)
#elif defined(jpn)
bool ItemHandle::AcquireLootAndGetMessage(int type, int idOrAmount, char* outMessage, bool fetchName)
#endif
{
    if (type == 2)
    {
        short id = idOrAmount;
        int result = AcquireItem(id, 1, false);
        switch (result)
        {
        case -1:
            return false;
        case 0:
        case 1:
        case 2:
        case 3:
        case 5:
        {
#if defined(usa)
            TextManager* text = TextManager::GetInstance();
            text->ClearCachedData();
            Noun partyLeaderNoun;
            partyLeaderNoun.PopulateFromPartyMember(func_020100b0(GameState::GetInstance()));
            text->actors_[0] = &partyLeaderNoun;
            char singular[0x80] = {0};
            char plural[0x80] = {0};
            Noun itemNoun;
            itemNoun.Reset();
            itemNoun.singularName_ = singular;
            itemNoun.pluralName_ = plural;
            GetItemName(id, &itemNoun);
            text->items_[0] = &itemNoun;
            const char* acquisitionString = GetGameString(GameString_AcquireItem);
            text->ProcessMarkup(12, acquisitionString, outMessage, 227, 0, 1);
            break;
#elif defined(jpn)
            if (fetchName)
            {
                char itemName[0x30] = {0};
                GetItemName(id, itemName);
                sprintf(outMessage, "\n%sを　[手/て]に[入/い]れた！", itemName);
            }
            else
                sprintf(outMessage, "\n%sを　[手/て]に[入/い]れた！", name_);
            break;
#endif
        }
        }
        if (result == -2)
            return false;
        else
            return true;
    }
    else if (type == 1)
    {
        AcquireGold(idOrAmount);
#if defined(usa)
        TextManager* text = TextManager::GetInstance();
        text->ClearCachedData();
        text->StoreCustomNumber(0, idOrAmount);
        const char* acquisitionString = GetGameString(GameString_AcquireGold);
        text->ProcessMarkup(12, acquisitionString, outMessage, 227, 0, 1);
#elif defined(jpn)
        sprintf(outMessage, "\n%dゴールドを　[手/て]に[入/い]れた。", idOrAmount);
#endif
        return true;
    }
    else
    {
#if defined(usa)
        sprintf(outMessage, GetGameString(GameString_ChestEmpty));
#elif defined(jpn)
        sprintf(outMessage, "\n[宝箱/たからばこ]は　からっぽだった……。");
#endif
        return false;
    }
}

void ItemHandle::LoadItemDataByID(const short* ids, int numIDs)
{
    void* rawBytes = func_02012d88(&data_02114e20, numIDs * 256);
    alloc_.CreateTypeA(rawBytes, numIDs * 256);
    alloc_.Reset();
    list_.Reset();
#if defined(usa)
    BackgroundLoader::AddLockGlobal();

    unsigned int itemdtFilesize = 0;
    void* itemdt = ExtractFileFromGP2(data_020f2a38, data_020f2a30, &itemdtFilesize);

    if (itemdt != NULL)
    {
        list_.LoadItemDataByID(&alloc_, itemdt, itemdtFilesize, ids, numIDs);
    }

    BackgroundLoader::RemoveLockGlobal();
#elif defined(jpn)
    func_020e0484(&list_, &alloc_, data_020f2c98, ids, numIDs, true);
#endif
    pList_ = &list_;
}