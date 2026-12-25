#include <globaldefs.h>

#include "Combat/Main/BattleList.h"
#include "Combat/ResourceScriptEntry.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
enum { Enum_020897b4_2384 = 0x8b8 };
#else
enum { Enum_020897b4_2384 = 0x950 };
#endif

struct Struct_02013fb4;
struct SpellTable_02086f24_6 { void* pBlock_0_; };

extern char data_020f1019[];
extern char data_020f102e[];

extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void* ClearLevelEntries_0208247c(void* levelEntries);
extern "C" int func_0208274c(void* arg0, Struct_02013fb4* arg1, int arg2, int arg3);
extern "C" void SetLevelStats_02083cbc(void* memberData, void* levelEntry, void* arg2);
extern "C" void CalculatePartyMemberStats_02083e28(void* memberData, int outStats);
extern "C" void LearnSpells_02083b8c(unsigned char* memberData, unsigned char* spellIds, unsigned int spellCount);
extern "C" void ClearSpellTable_0209a804(int* table);
extern "C" void BuildSpellTable_0209a8b4(SpellTable_02086f24_6* table, SafeAllocator* allocator, Struct_02013fb4* scriptData, int scriptSize);
extern "C" int LearnVocationSpellsAboveLevel_0209aa54(void* table, unsigned char* partyMemberBase, unsigned char* learnedSpellIds, int previousLevel);
extern "C" void func_ov017_021ce614(unsigned char arg0, unsigned char arg1, unsigned char arg2);

struct Struct_020897b4 {
    unsigned char unknown_0_[0x138];
    unsigned int experience_138_[13];
    unsigned short levels_16c_[13];
    unsigned char unknown_186_[0x564 - 0x186];
    unsigned short remainingSkillPoints_564_;
    unsigned char unknown_566_[Enum_020897b4_2384 - 0x566];
    int vocation_950_;
    unsigned short takenVocations_954_;
};

struct Struct_020897b4_2 {
    unsigned int unknown_0_;
    unsigned short currHP_4_;
    unsigned short currMP_6_;
};

struct Struct_020897b4_3 {
    unsigned char unknown_0_[0x130];
    Struct_020897b4_2* pStatus_130_;
};

// USA: SetVocationLevel_020897b4
extern "C" ARM void SetVocationLevel_020897b4(unsigned char memberIndex, unsigned char level, int vocation, unsigned char isSentToOtherConsoles,
                                 unsigned char isFullRestore, void* levelFileData, unsigned int levelFileSize, void* spellTableFileData, unsigned int spellTableFileSize) {
    char path[0x50];
    LevelEntries_0201099c_2 levelEntries;
    char allocatorBuffer[0x600];
    unsigned int fileSize;
    SpellTable_02086f24_6 spellTable;

    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), memberIndex);
    if (member == 0) {
        return;
    }
    BackgroundLoader::AddLockGlobal();

    if (levelFileData == 0) {
        sprintf(path, data_020f1019, vocation);
        if (LoadFileIntoMemory(path, &g_fileScratchSpace, &fileSize) == 0) {
            BackgroundLoader::RemoveLockGlobal();
            return;
        }
        levelFileData = &g_fileScratchSpace;
        levelFileSize = fileSize;
    }

    ClearLevelEntries_0208247c(&levelEntries);
    func_0208274c(&levelEntries, (Struct_02013fb4*)levelFileData, levelFileSize, level);

    LevelEntries_0201099c_2* const memberLevelEntries = &levelEntries;
    Struct_020897b4* memberData = reinterpret_cast<Struct_020897b4*>(func_02053c6c((unsigned char*)member));
    memberData->takenVocations_954_ |= 1 << vocation;
    memberData->vocation_950_ = vocation;
    memberData->levels_16c_[vocation] = level;
    memberData->experience_138_[vocation] = memberLevelEntries->requestedLevelEntry_0_.requiredExperience_0_0_;
    memberData->remainingSkillPoints_564_ = memberLevelEntries->requestedLevelEntry_0_.skillPoints_4_7_;
    SetLevelStats_02083cbc(memberData, memberLevelEntries, levelEntries.attributeSusceptibilities_3c_);

    if (isFullRestore != 0) {
        CalculatePartyMemberStats_02083e28(memberData, 0);
        Struct_020897b4_3* memberWithStatus = reinterpret_cast<Struct_020897b4_3*>(member);
        memberWithStatus->pStatus_130_->currHP_4_ = member->baseStats_->primaryStats.maxHP;
        memberWithStatus->pStatus_130_->currMP_6_ = member->baseStats_->primaryStats.maxMP;
    }

    if (spellTableFileData == 0) {
        if (LoadFileIntoMemory(data_020f102e, &g_fileScratchSpace, &fileSize) != 0) {
            spellTableFileData = &g_fileScratchSpace;
            spellTableFileSize = fileSize;
        }
    }

    if (spellTableFileData != 0) {
        SafeAllocator allocator;
        unsigned char learnedSpellIds[0x14];
        allocator.CreateTypeA(allocatorBuffer, 0x600);
        ClearSpellTable_0209a804((int*)&spellTable);
        BuildSpellTable_0209a8b4(&spellTable, &allocator, (Struct_02013fb4*)spellTableFileData, spellTableFileSize);
        unsigned int learnedSpellCount = LearnVocationSpellsAboveLevel_0209aa54(&spellTable, (unsigned char*)member, learnedSpellIds, 0);
        LearnSpells_02083b8c(reinterpret_cast<unsigned char*>(memberData), learnedSpellIds, learnedSpellCount);
        allocator.Destroy();
    }

    if (isSentToOtherConsoles != 0) {
        func_ov017_021ce614(memberIndex, level, isFullRestore);
    }

    BackgroundLoader::RemoveLockGlobal();
}
