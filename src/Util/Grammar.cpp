#ifdef usa

#include "Util/Grammar.h"
#include "GameState/GameState.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Resource/GameResources.h"
#include "Combat/Main/BattleList.h"
#include "Resource/GameStrings.h"

extern "C"
{
    int func_0200fb08(GameState*);
    int func_020d2ff0(const char*);
}

static inline CBool DoesArticleNeedSpaceSuffix(const char* text)
{
    if (text != NULL)
    {
        int length = func_020d2ff0(text);
        // returns 0 (false) only if we have a match i.e. ends in "<1>"
        if (length > 3)
            return memcmp(text + (length - 3), "<1>", 3);
    }
    // put a space by default
    return true;
}

static char* CombineArticleAndNoun(char* output, const char* article, const char* name, Noun* unused_noun)
{
    if (article != NULL && *article != 0)
    {
        output += sprintf(output, "%s", article);

        if (DoesArticleNeedSpaceSuffix(article))
            output += sprintf(output, " ");
    }

    output += sprintf(output, name);
    return output;
}

void Noun::Reset()
{
    memset(this, 0, sizeof(Noun));
}

static char* CreateNounString_SingularNoArticle(char* output, Noun* noun)
{
    if (noun->singularName_ != NULL)
        output += sprintf(output, noun->singularName_);
    return output;
}

static char* CreateNounString_SingularIndefinite(char* output, Noun* noun)
{
    if (noun->singularName_ != NULL)
    {
        const char* article = GetArticleTemplate(noun->indefiniteSingularOffset_ + 100);
        output = CombineArticleAndNoun(output, article, noun->singularName_, NULL);
    }
    return output;
}

static char* CreateNounString_SingularDefinite(char* output, Noun* noun)
{
    if (noun->singularName_ != NULL)
    {
        const char* article = GetArticleTemplate(noun->definiteSingularOffset_);
        output = CombineArticleAndNoun(output, article, noun->singularName_, NULL);
    }
    return output;
}

static char* CreateNounString_PluralNoArticle(char* output, Noun* noun)
{
    if (noun->pluralName_ != NULL)
        output += sprintf(output, noun->pluralName_);
    return output;
}

static char* CreateNounString_PluralIndefinite(char* output, Noun* noun)
{
    if (noun->pluralName_ != NULL)
    {
        const char* article = GetArticleTemplate(noun->indefinitePluralOffset_ + 300);
        output = CombineArticleAndNoun(output, article, noun->pluralName_, noun);
    }
    return output;
}

static char* CreateNounString_PluralDefinite(char* output, Noun* noun)
{
    if (noun->pluralName_ != NULL)
    {
        const char* article = GetArticleTemplate(noun->definitePluralOffset_ + 200);
        output = CombineArticleAndNoun(output, article, noun->pluralName_, noun);
    }
    return output;
}

// these tables are declared in a slightly stupid order, it's the best match
// I could find

typedef char Article[6];
struct ArticleRule
{
    char articleIndexByCase[4];
    const char* tag;
    char tagLength;
};

static const ArticleRule s_germanArticleRuleLookup[] =
{ 
    { { 0, 1, 2, 3 }, "defm]", 5 },
    { { 4, 0, 0, 4 }, "deff]", 5 },
    { { 5, 1, 2, 5 }, "defn]", 5 },
    { { 4, 0, 3, 4 }, "defplr]", 7 },
    { { 6, 7, 8, 9 }, "indefm]", 7 },
    { { 10, 11, 11, 10 }, "indeff]", 7 },
    { { 6, 7, 8, 6 }, "indefn]", 7 },
    { { -1, -1, -1, -1 }, 0, 0 }
};

typedef char* (*NounStringCreationProc)(char*, Noun*);
static const NounStringCreationProc s_nounCreationProcs[] =
{
    &CreateNounString_SingularNoArticle,
    &CreateNounString_SingularIndefinite,
    &CreateNounString_SingularDefinite,
    &CreateNounString_PluralNoArticle,
    &CreateNounString_PluralIndefinite,
    &CreateNounString_PluralDefinite
};

static const Article s_germanArticleLookup[] =
{
    "der", "des", "dem", "den", "die", "das",
    "ein", "eines", "einem", "einen", "eine", "einer"
};

void ProcessGermanDeclension(const char* input, char* output, int indefinite, int article, int plural, int grammarCase)
{
    while (true)
    {
        if (*input == 0)
            break;

        if (*input == '[')
        {
            typedef char DeclensionSuffix[3];
            static const DeclensionSuffix declensionSuffixLookup[8] =
            {
                "", "'", "en", "es", "s", "n", "r", ""
            };

            typedef char DeclensionRule[8];
            static const DeclensionRule declensionRuleLookup[13] =
            {
                { 0, 0, 1, 1, 0, 0, 0, 0 },
                { 0, 0, 2, 2, 0, 0, 0, 0 },
                { 0, 0, 3, 3, 0, 0, 0, 0 },
                { 0, 0, 4, 4, 0, 0, 0, 0 },
                { 0, 0, 5, 5, 5, 5, 5, 5 },
                { 0, 0, 2, 2, 2, 2, 2, 2 },
                { 0, 0, 4, 4, 2, 2, 2, 2 },
                { 0, 6, 5, 5, 5, 5, 5, 5 },
                { 0, 4, 5, 5, 5, 5, 0, 4 },
                { 0, 0, 5, 5, 5, 5, 0, 0 },
                { 5, 0, 5, 6, 5, 5, 5, 0 },
                { 0, 0, 0, 5, 5, 5, 0, 0 },
                { 0, 0, 0, 0, 5, 5, 0, 0 }
            };

            typedef char DeclensionRuleName[11];
            static union
            {
                int dumbAlignmentHack; // force emits 2 bytes padding before / after
                DeclensionRuleName rules[14];
            } declensionRuleNameLookup = { .rules =
            {
                "g']", "gen]", "ges]", "gs]", 
                "sgl_inf_1]", "sgl_inf_2]", "sgl_inf_3]",
                "adjm]", "adjn]", "adjf]", "adjp]",
                "plr_inf_1]", "dn]", ""
            }};

            bool matchedRule = false;
            for (int i = 0; true; i++)
            {
                if (declensionRuleNameLookup.rules[i][0] == 0)
                    break;
                int ruleLength = func_020d2ff0(declensionRuleNameLookup.rules[i]);
                if (memcmp(input + 1, declensionRuleNameLookup.rules[i], ruleLength) == 0)
                {
                    if (indefinite >= 0 && grammarCase >= 0)
                    {
                        int appendageIndex = declensionRuleLookup[i][2 * grammarCase + indefinite];
                        int appendageLength = func_020d2ff0(declensionSuffixLookup[appendageIndex]);
                        memcpy(output, declensionSuffixLookup[appendageIndex], appendageLength);
                        output += appendageLength;
                    }
                    matchedRule = true;
                    input += ruleLength + 1;
                    break;
                }
            }

            if (matchedRule)
                continue;
        }
        
        *output = *input;
        output++;
        input++;
    }
    *output = *input;
}

char* AddArticleAndDeclineNoun(char** ppOutput, Noun* noun, int indefinite, int hasArticle, int plural, int grammarCase)
{
    char buffer1[256] = {0};
    int definiteIndex = 1 - indefinite;
    unsigned int adjustedPlural = plural;
    if (indefinite == -1)
        definiteIndex = 0;
    if (adjustedPlural == -1)
        adjustedPlural = 0;
    adjustedPlural *= 3;
    // at this point, the array order is
    // singular no article, singular indefinite, singular definite,
    // plural no article, plural indefinite, plural definite 
    s_nounCreationProcs[definiteIndex + hasArticle + adjustedPlural](buffer1, noun);
    definiteIndex = 1 - definiteIndex;
    char buffer2[256] = {0};

    if (grammarCase == -1 && func_0200fb08(GameState::GetInstance()) == 3) // german
        grammarCase = GrammarCase_Nominative;

    char* ptrA;
    char* ptrB = buffer2;
    ptrA = buffer1;

    while (true)
    {
        if (*ptrA == 0)
            break;

        if (*ptrA == '[')
        {
            bool matchedRule = false;
            for (const ArticleRule* rule = s_germanArticleRuleLookup; rule->tagLength != 0; rule++)
            {
                int tagLength = rule->tagLength;
                if (memcmp(ptrA + 1, rule->tag, tagLength) != 0)
                    continue;
                
                if (grammarCase != -1)
                {
                    int articleIndex = rule->articleIndexByCase[grammarCase];
                    int articleLength = sprintf(ptrB, s_germanArticleLookup[articleIndex]);
                    ptrB += articleLength;
                    
                    ptrA += rule->tagLength + 1;
                    if (*ptrA != ' ')
                        ptrB += sprintf(ptrB, " ");
                }
                else
                {
                    ptrA += tagLength + 1;
                    if (*ptrA == ' ')
                        ptrA++;
                }
                matchedRule = true;
                break;
            }

            if (matchedRule)
                continue;
        }

        *ptrB = *ptrA;
        ptrA++;
        ptrB++;
    }

    *ptrB = *ptrA;
    memset(buffer1, 0, sizeof(buffer1));
    ProcessGermanDeclension(buffer2, buffer1, definiteIndex, hasArticle, adjustedPlural, grammarCase);
    int finalLength = func_020d2ff0(buffer1);
    memcpy(*ppOutput, buffer1, finalLength);
    *ppOutput += finalLength;
    return *ppOutput;
}

void Noun::Populate(char *singularName, char *pluralName, unsigned char indefSingOffset,
    unsigned char indefPluralOffset, unsigned char defSingOffset, unsigned char defPluralOffset,
    unsigned char gender, unsigned char pluraleTantum, unsigned char isPerson,
    unsigned char startsWithVowel, unsigned char specialVowelBehavior)
{
    Reset();
    singularName_ = singularName;
    pluralName_ = pluralName;

    indefiniteSingularOffset_ = indefSingOffset;
    indefinitePluralOffset_ = indefPluralOffset;
    definiteSingularOffset_ = defSingOffset;
    definitePluralOffset_ = defPluralOffset;
    gender_ = gender;
    pluraleTantum_ = pluraleTantum;
    isPerson_ = isPerson;
    startsWithVowel_ = startsWithVowel;
    specialVowelBehavior_ = specialVowelBehavior;
}

void Noun::PopulateFromPartyMember(int index)
{
    Reset();
    PartyMember* member = GameState::GetInstance()->GetPartyMemberByIndex(index);
    if (member == NULL)
        return;
    Populate(member->baseStats_->name, member->baseStats_->name,
        0, 0, 0, 0,
        member->partyMemberStats_->gender_,
        false, // not plurale tantum
        true,  // is a person
        false, // doesn't (automatically!) start with a vowel
        true); // special vowel behavior, need to actually read the name
}

void Noun::PopulateFromPartyMember(PartyMember* member)
{
    Reset();
    if (member == NULL)
        return;
    Populate(member->baseStats_->name, member->baseStats_->name,
        0, 0, 0, 0,
        member->partyMemberStats_->gender_,
        false, // not plurale tantum
        true,  // is a person
        false, // doesn't (automatically!) start with a vowel
        true); // special vowel behavior, need to actually read the name
}

static inline char GetMonsterIndexFromName(const char* name)
{
    int nameLength = func_020d2ff0(name);
    if (nameLength != 0)
    {
        if (name[nameLength - 1] >= 'A' && name[nameLength - 1] <= 'Z')
            return name[nameLength - 1];
    }
    return 0;
}

void Noun::PopulateFromEnemy(CombatEnemy *enemy, int unknown)
{
    Reset();
    if (enemy == NULL)
        return;
    EnemyNamingData* namingData = enemy->namingData_;
    char* individual = enemy->individualName_;
    Populate(individual, namingData->pluralName, 
        namingData->indefiniteSingularOffset_, namingData->indefinitePluralOffset_,
        namingData->definiteSingularOffset_, namingData->definitePluralOffset_,
        namingData->gender_, namingData->pluraleTantum_, namingData->isPerson_,
        namingData->startsWithVowel_, false); // no special vowel behavior

    char monsterIndex = GetMonsterIndexFromName(individual);

    if (monsterIndex != 0 && unknown)
    {
        int language = func_0200fb08(GameState::GetInstance());
        if (language == 1) // english
        {
            definiteSingularOffset_ = 0; // "slime A" instead of "the slime A"
            indefiniteSingularOffset_ = 0; // "slime A" instead of "a slime A"
        }
        bit_31 = true;
    }
}

void Noun::PopulateFromAction(const void *action)
{
    Reset();
    if (action == NULL)
        return;

    struct ActionInfo
    {
        char* singularName;
        char unk_4[0x30];
        char* pluralName;
        unsigned int indefiniteSingularOffset : 6;
        unsigned int indefinitePluralOffset : 6;
        unsigned int definiteSingularOffset : 6;
        unsigned int definitePluralOffset : 6;
        unsigned int gender : 2;
        unsigned int pluraleTantum : 1;
        unsigned int isPerson : 1;
        unsigned int startsWithVowel : 1;
    };

    const ActionInfo* actionInfo = (const ActionInfo*)action;
    Populate(actionInfo->singularName, actionInfo->pluralName,
        actionInfo->indefiniteSingularOffset, actionInfo->indefinitePluralOffset,
        actionInfo->definiteSingularOffset, actionInfo->definitePluralOffset,
        actionInfo->gender, actionInfo->pluraleTantum,
        actionInfo->isPerson, actionInfo->startsWithVowel, false);
}

void Noun::CopyTo(Noun* output, int flags)
{
    if (this == NULL || output == NULL)
        return;
    if (flags & 1)
    {
        char* destIndividual = output->singularName_;
        char* destPlural = output->pluralName_;
        sprintf(destIndividual, singularName_);
        sprintf(destPlural, pluralName_);
    }

    if (flags & 2)
    {
        output->indefiniteSingularOffset_ = indefiniteSingularOffset_;
        output->indefinitePluralOffset_ = indefinitePluralOffset_;
        output->definiteSingularOffset_ = definiteSingularOffset_;
        output->definitePluralOffset_ = definitePluralOffset_;        
    }

    output->gender_ = gender_;
    output->pluraleTantum_ = pluraleTantum_;
    output->isPerson_ = isPerson_;
    output->startsWithVowel_ = startsWithVowel_;
    output->bit_31 = bit_31;
}

#endif