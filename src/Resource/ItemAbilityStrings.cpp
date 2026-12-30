#include "Resource/GameStrings.h"
#ifdef usa
#include "Resource/NounList.h"
#endif

#ifdef jpn
#define data_020f2a24 data_020f2ca0
#endif

extern const char* data_020f2a24;
extern const char* data_020f2a3c;

#if defined(usa)
void GetItemName(short id, Noun* outNoun)
{
    if (id <= 0)
        return;
    if (outNoun == NULL)
        return;
    GetNounFromListFile(outNoun, "itemname_<LG>.nat", id, false, true, "data/prm/itemname.gp2");
}
#elif defined(jpn)
void GetItemName(short id, char* outName)
{
    if (id <= 0 || outName == NULL)
        return;
    *outName = 0;
    
    const char* natFilename = "data/prm/itemname.nat";

    StringList unusedList;
    unusedList.Reset();

    GetStringFromNAT(outName, natFilename, id, 0, true);
}
#endif

void GetItemDescription(int id, char* outDesc)
{
    if (id <= 0 || outDesc == NULL)
        return;
    *outDesc = 0;

    const char* natFilename;
#ifdef usa
    const char* gp2Filename = data_020f2a3c;
#endif
    natFilename = data_020f2a24;

    StringList unusedList;
    unusedList.Reset();

#if defined(usa)
    GetStringFromNAT(outDesc, natFilename, id, 0, true, gp2Filename);
#elif defined(jpn)
    GetStringFromNAT(outDesc, natFilename, id, 0, true);
#endif
}

void GetSpellAbilityDescription(int id, char* outDesc)
{
    if (id <= 0 || outDesc == NULL)
        return;
    *outDesc = 0;

#if defined(usa)
    const char* natFilename;
    const char* gp2Filename = "data/prm/actexp.gp2";
    natFilename = "actexp_<LG>.nat";
#elif defined(jpn)
    const char* natFilename = "data/prm/actexp.nat";
#endif

    StringList unusedList;
    unusedList.Reset();

#if defined(usa)
    GetStringFromNAT(outDesc, natFilename, id, 0, true, gp2Filename);
#elif defined(jpn)
    GetStringFromNAT(outDesc, natFilename, id, 0, true);
#endif
}

#ifdef usa
void GetBattleString(eBattleString id, char* outMessage)
{
    if (id < 0 || outMessage == NULL)
        return;
    *outMessage = 0;

    const char* natFilename;
    const char* gp2Filename = "data/bin/strbtl.gp2";
    natFilename = "strbtl_<LG>.nat";
    
    StringList unusedList;
    unusedList.Reset();

    GetStringFromNAT(outMessage, natFilename, id, 0, true, gp2Filename);
}
#endif