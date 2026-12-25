#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Filesystem/BackgroundLoader.h"
extern unsigned char g_fileScratchSpace[0x30000];
#include "Filesystem/FileIO.h"
#include "Util/Random.h"
#include "Combat/ResourceScriptEntry.h"
#include "std_library_functions.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct Struct_0201099c_12 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_0201099c_19 {
    short itemIds_0_[10];
    unsigned char gender_14_0_ : 1;
    unsigned char skinColor_14_1_ : 3;
    unsigned char eyeColor_14_4_ : 4;
    unsigned char hairColor_15_0_ : 4;
    short armModelId_16_;
    short widthScale_18_;
    short heightScale_1a_;
};

struct PattyMember_0201099c_20 {
    signed char id_0_0_ : 6;
    unsigned char unknown_0_6_ : 1;
    unsigned char isJoiningParty_0_7_ : 1;
    unsigned char color_1_0_ : 4;
    unsigned char unknown_1_4_ : 1;
    unsigned char unknown_1_5_ : 3;
    unsigned char levels_2_[13];
    unsigned char unknown_f_[13];
    int experience_1c_[13];
    int unknown_50_;
    unsigned short unknown_54_;
    char unknown_56_[2];
    Struct_0201099c_12 unknown_58_[13][3];
    unsigned short remainingSkillPoints_f4_;
    unsigned char unknown_f6_[27];
    unsigned char unknown_111_[9];
    unsigned char unknown_11a_[36];
    unsigned char unknown_13e_;
    unsigned char unknown_13f_0_ : 3;
    unsigned char unknown_13f_3_ : 5;
    unsigned char name_140_[12];
    Struct_0201099c_12 stats_14c_[4];
    unsigned int defense_15c_0_ : 10;
    unsigned int style_15d_2_ : 10;
    unsigned int unknown_15e_4_ : 12;
    Struct_0201099c_19 appearance_160_;
    unsigned char unknown_17c_[0xc0];
};

struct Struct_0201099c_4 {
#if defined(jpn)
    unsigned char unknown_0_[0x3724];
#else
    unsigned char unknown1_0_[0x3984];
#endif
    PattyMember_0201099c_20 pattyMembers_3984_[13];
    unsigned char pattyMemberCount_5690_;
};

struct Struct_0201099c_5 {
    unsigned char unknown_0_[8];
    unsigned char gender_8_;
    unsigned char unknown_9_;
    short armModelId_a_;
    unsigned char unknown_c_[0x10];
    short equipmentItemIds_1c_[10];
    unsigned char levels_30_[13];
    unsigned char vocation_3d_;
    unsigned char color_3e_;
};

struct Struct_0201099c_6 {
    Struct_0201099c_5* unknown_0_;
    short count_4_;
    short capacity_6_;
    short version_8_;
    char unknown_a_[2];
#if defined(jpn)
    const char** unknown_c_;
#else
    int unknown1_c_;
#endif
    short maleNameCount_10_;
    char unknown_12_[2];
#if defined(jpn)
    const char** unknown_14_;
#else
    int unknown1_14_;
#endif
    short femaleNameCount_18_;
};

struct Struct_0201099c_7 {
    unsigned short spellId_0_;
    unsigned short requiredLevel_2_;
};

struct Struct_0201099c_8 {
    unsigned char unknown_0_[0x10c];
    Struct_0201099c_7 listEntries_10c_[13][20];
    unsigned char unknown_51c_[0x34];
};

struct ItemData_0201099c_9 {
    unsigned int unknown_0_[8];
};

struct ItemTable_0201099c_10 {
    unsigned short unknown_0_;
    unsigned char unknown_2_[10];
    ItemData_0201099c_9* pItems_c_;
    unsigned char unknown_10_[4];
    unsigned char isSorted_14_;
};

struct Struct_0201099c_11 {
    char unknown_0_[0x30];
    unsigned short unknown_30_;
    unsigned short unknown_32_;
    unsigned short unknown_34_;
    unsigned short unknown_36_;
};

struct Struct_0201099c_13 {
    Struct_0201099c_12 stats_0_[4];
    unsigned char unknown_10_[0x2c];
    Struct_0201099c_11 unknown_3c_;
    unsigned char unknown_74_[0x120];
    ItemData_0201099c_9 equipment_194_[8];
#if defined(jpn)
    unsigned char unknown_294_[0x638];
#else
    unsigned char unknown1_294_[0x6d0];
#endif
};

struct Struct_020e6d98 {
    short widthScale_0_;
    short heightScale_2_;
};

struct Struct_020e6d64 {
    short stringIds_0_[2];
};

struct Struct_020e6d74 {
    unsigned char appearanceSlot_0_;
    unsigned char equipmentSlot_1_;
};

struct Struct_0201099c_3;
struct Struct_0201099c_15;
struct PattyMember_0201099c_16;
struct Struct_0201099c_17;
struct SpellTable_0201099c_18 {
    int unknown_0_;
};

extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void ClearPresetTable_02089db4(Struct_0201099c_6* table);
extern "C" void ResetPresetTable_02089ddc(Struct_0201099c_6* table);
extern "C" void LoadPresetTable_02089de8(void* table, void* allocator, const char* path);
extern "C" void* GetPresetEntryByIndex_0208a018(unsigned char* table, int index);
extern "C" void InitPattyMember_02086404(PattyMember_0201099c_20* pattyMember);
extern "C" void SetPattyMemberVocation_02086598(Struct_0201099c_15* pattyMember, int vocation);
extern "C" void __clear(void* arg0, unsigned int arg1);
extern "C" int func_020426bc(void* arg0, void* arg1, int arg2);
extern "C" void ClearSpellTable_0209a804(int* table);
extern "C" void LoadSpellTable_0209a810(SpellTable_0201099c_18* table, void* block);
extern "C" int GetPattyMemberVocation_020865b0(PattyMember_0201099c_16* pattyMember);
extern "C" void LearnPattyMemberSpell_020865b8(Struct_0201099c_17* pattyMember, int spellId);
extern "C" void InitItemTable_020de824(void* itemTable);
extern "C" void func_020de848(void* arg0);
extern "C" int LoadItemTableByCategories_020dea64(void* itemTable, void* allocator, void* fileData, unsigned int fileSize, const void* categories, short categoryCount);
extern "C" void* ClearLevelEntries_0208247c(void* levelEntries);
extern "C" void InitPartyMemberData_02082828(Struct_0201099c_13* memberData);
extern "C" void SetLevelStats_02083cbc(void* memberData, void* levelEntry, void* arg2);
extern "C" ItemData_0201099c_9* FindItemData_020dedd0(ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void CalculatePartyMemberStats_02083e28(void* memberData, int outStats);

extern AllocatorUnion gMainHeap_02114e20;
extern char data_020ef08c[];
extern char data_020ef0a5[];
extern const Struct_020e6d64 data_020e6d64;
extern const Struct_020e6d98 data_020e6d98[];
extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;
extern const char data_020e6d6c[];
extern const char data_020ef0b5[];
extern const Struct_020e6d74 data_020e6d74[];
#if defined(jpn)
extern const Struct_020e6d98 data_020e763c[];
extern const Struct_020e6d74 data_020e7618[];
extern unsigned char data_020e7610[];
extern const char data_020eeff3[];
extern "C" int func_020e052c(void*, void*, const char*, void*, short, unsigned char);
extern "C" int func_020d2ff0(const char*);
#endif

static inline const Struct_020e6d98* inline_0201099c(int arg0) {
#if defined(jpn)
    return &data_020e763c[arg0];
#else
    return &data_020e6d98[arg0];
#endif
}

static inline const Struct_020e6d74* inline_0201099c_2(int arg0) {
#if defined(jpn)
    return &data_020e7618[arg0];
#else
    return &data_020e6d74[arg0];
#endif
}

static inline unsigned short inline_0201099c_3(const Struct_0201099c_11* arg0) { SDK_NULL_ASSERT(arg0); return arg0->unknown_30_; }

static inline unsigned short inline_0201099c_4(const Struct_0201099c_11* arg0) { SDK_NULL_ASSERT(arg0); return arg0->unknown_32_; }

static inline unsigned short inline_0201099c_5(const Struct_0201099c_11* arg0) { SDK_NULL_ASSERT(arg0); return arg0->unknown_34_; }

static inline unsigned short inline_0201099c_6(const Struct_0201099c_11* arg0) { SDK_NULL_ASSERT(arg0); return arg0->unknown_36_; }

// USA: CreateStartingPattyMembers_0201099c
extern "C" ARM void CreateStartingPattyMembers_0201099c(Struct_0201099c_4* gameState) {
    Struct_0201099c_8 block;
    LevelEntries_0201099c_2 levelEntries;
    Random* random = GetBTRandom();
    Struct_0201099c_5* presetEntry;
    PattyMember_0201099c_20* pattyMember;
    long i;
    int id;
    unsigned char indices[3];
    indices[0] = NextRandomMax(random, 4);
    indices[1] = NextRandomMax(random, 2) + 4;
    unsigned char femaleCount = indices[0] % 2 + indices[1] % 2;
    if (femaleCount == 0) {
        indices[2] = 7;
    } else if (femaleCount == 2) {
        indices[2] = 6;
    } else {
        indices[2] = NextRandomMax(random, 2) + 6;
    }

#if !defined(jpn)
    SafeAllocator stringAllocator;
    stringAllocator.ResetAllocatorPointer();
    stringAllocator.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x5000), 0x5000);
    StringList stringList;
    stringList.Reset();
    BackgroundLoader::AddLockGlobal();
    unsigned int stringFileSize = 0;
    void* stringFileData = ExtractFileFromGP2((const char*)(data_020ef08c), (const char*)(data_020ef0a5), (unsigned int*)(&stringFileSize));
    if (stringFileData != NULL) {
        stringList.LoadFromMemory((SafeAllocator*)(&stringAllocator), (const void*)(stringFileData), stringFileSize);
    }
    BackgroundLoader::RemoveLockGlobal();

    Struct_020e6d64 usedStringIds = data_020e6d64;
#endif
    Struct_0201099c_6 presetTable;
    SafeAllocator presetAllocator;
#if defined(jpn)
    presetAllocator.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x1400), 0x1400);
#else
    presetAllocator.ResetAllocatorPointer();
    presetAllocator.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x800), 0x800);
#endif
    ClearPresetTable_02089db4(&presetTable);
    LoadPresetTable_02089de8(&presetTable, &presetAllocator, NULL);
    int presetCount = presetTable.count_4_;

    for (i = 0; i < 3; i++) {
        presetEntry = (Struct_0201099c_5*)GetPresetEntryByIndex_0208a018((unsigned char*)&presetTable, indices[i]);
        if (presetEntry == NULL) {
            break;
        }
        id = -1;
        if (presetEntry->vocation_3d_ == 1) {
            id = 0;
        } else if (presetEntry->vocation_3d_ == 4) {
            id = 0;
        } else if (presetEntry->vocation_3d_ == 2) {
            id = 1;
        } else if (presetEntry->vocation_3d_ == 3) {
            id = 2;
        }
        if (id < 0) {
            continue;
        }
        pattyMember = &gameState->pattyMembers_3984_[id];
        InitPattyMember_02086404(pattyMember);
        pattyMember->id_0_0_ = id;
        pattyMember->unknown_0_6_ = 0;
        pattyMember->isJoiningParty_0_7_ = 0;
        pattyMember->color_1_0_ = presetEntry->color_3e_;
        Struct_0201099c_19* appearance = &pattyMember->appearance_160_;
        appearance->armModelId_16_ = presetEntry->armModelId_a_;
        appearance->skinColor_14_1_ = NextRandomMax(random, 8);
        appearance->eyeColor_14_4_ = NextRandomMax(random, 8);
        appearance->hairColor_15_0_ = NextRandomMax(random, 10);
        appearance->gender_14_0_ = presetEntry->gender_8_;
        int scaleIndex = appearance->gender_14_0_ * 5 + NextRandomMax(random, 5);
        appearance->widthScale_18_ = inline_0201099c(scaleIndex)->widthScale_0_;
        appearance->heightScale_1a_ = inline_0201099c(scaleIndex)->heightScale_2_;
        SetPattyMemberVocation_02086598((Struct_0201099c_15*)pattyMember, presetEntry->vocation_3d_);
        for (int j = 0; j < 13; j++) {
            pattyMember->levels_2_[j] = presetEntry->levels_30_[j];
        }
#if defined(jpn)
        const char** var20 = appearance->gender_14_0_ == 0 ? presetTable.unknown_c_ : presetTable.unknown_14_;
        unsigned char var21 = GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember);
        if (var21 == 1) {
            var20 += NextRandomMax(random, 5);
        } else if (var21 == 4) {
            var20 += NextRandomMax(random, 5) + 5;
        } else if (var21 == 2) {
            var20 += NextRandomMax(random, 5) + 10;
        } else if (var21 == 3) {
            var20 += NextRandomMax(random, 5) + 15;
        } else {
            var20 += NextRandomMax(random, 5);
        }
        memcpy(pattyMember->name_140_, *var20, func_020d2ff0(*var20));
#else
        short firstStringId = 20000;
        if (appearance->gender_14_0_ == 1) {
            firstStringId += 1000;
        }
        short stringId;
        int isDuplicate;
        do {
            isDuplicate = 0;
            stringId = firstStringId + NextRandomMax(random, 101);
            for (int j = i - 1; j >= 0; j--) {
                if (stringId == usedStringIds.stringIds_0_[j]) {
                    isDuplicate = 1;
                }
            }
        } while (isDuplicate);
        usedStringIds.stringIds_0_[i] = stringId;
        char* name = ((char*)stringList.GetString(stringId));
        unsigned char nameGlyphs[12];
        __clear(nameGlyphs, sizeof(nameGlyphs));
        func_020426bc(name, nameGlyphs, 1);
        memcpy(pattyMember->name_140_, nameGlyphs, sizeof(nameGlyphs));
#endif
        short* itemIds = pattyMember->appearance_160_.itemIds_0_;
        for (int j = 0; j < 10; j++) {
            if (j == 2) {
                itemIds[j] = NextRandomMax(random, 10) + 0x233c;
            } else if (j == 3) {
                itemIds[j] = NextRandomMax(random, 10) + 0x2328;
            } else {
                itemIds[j] = presetEntry->equipmentItemIds_1c_[j];
            }
        }
        gameState->pattyMemberCount_5690_++;
    }

    ResetPresetTable_02089ddc(&presetTable);
    SignedAllocatorHeader* presetAllocatorHeader = presetAllocator.GetSignedAllocator();
    presetAllocator.Destroy();
    func_02012da4(&gMainHeap_02114e20, presetAllocatorHeader);
#if !defined(jpn)
    stringList.Destroy();
    SignedAllocatorHeader* stringAllocatorHeader = stringAllocator.GetSignedAllocator();
    if (stringAllocatorHeader != NULL) {
        stringAllocator.Destroy();
        func_02012da4(&gMainHeap_02114e20, stringAllocatorHeader);
    }

#endif

    if (presetCount > 0) {
        Struct_0201099c_13 memberData;
        SpellTable_0201099c_18 spellTable;
        ClearSpellTable_0209a804(&spellTable.unknown_0_);
        LoadSpellTable_0209a810(&spellTable, &block);
        for (int i = 0; i < gameState->pattyMemberCount_5690_; i++) {
            pattyMember = &gameState->pattyMembers_3984_[i];
            unsigned char vocation = GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember);
            unsigned char level = pattyMember->levels_2_[vocation];
            Struct_0201099c_7* vocationSpells = block.listEntries_10c_[vocation];
            for (int j = 0; j < 20; j++) {
                if (level >= vocationSpells[j].requiredLevel_2_ && vocationSpells[j].requiredLevel_2_ != 0) {
                    LearnPattyMemberSpell_020865b8((Struct_0201099c_17*)pattyMember, vocationSpells[j].spellId_0_);
                }
            }
        }

        SafeAllocator itemAllocator;
        itemAllocator.ResetAllocatorPointer();
#if defined(jpn)
        itemAllocator.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x12c00), 0x12c00);
#else
        itemAllocator.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x13800), 0x13800);
#endif
        itemAllocator.Reset();
        ItemTable_0201099c_10 itemTable;
        InitItemTable_020de824(&itemTable);
        func_020de848(&itemTable);
#if defined(jpn)
        func_020e052c(&itemTable, &itemAllocator, gItemDataPath_020f2a38, data_020e7610, 8, 1);
#else
        BackgroundLoader::AddLockGlobal();
        unsigned int fileSize = 0;
        void* fileData = ExtractFileFromGP2((const char*)(gItemDataPath_020f2a38), (const char*)(data_020f2a30), (unsigned int*)(&fileSize));
        if (fileData != NULL) {
            LoadItemTableByCategories_020dea64(&itemTable, &itemAllocator, fileData, fileSize, data_020e6d6c, 8);
        }
        BackgroundLoader::RemoveLockGlobal();
#endif
        BackgroundLoader::AddLockGlobal();
        Struct_0201099c_13* matchedMemberData;
        for (int i = 0; i < 13; i++) {
            char path[0x19];
            unsigned int scriptSize;
#if defined(jpn)
            sprintf(path, data_020eeff3, i);
#else
            sprintf(path, data_020ef0b5, i);
#endif
            if (LoadFileIntoMemory(path, g_fileScratchSpace, &scriptSize) != NULL) {
                LevelEntries_0201099c_2* memberLevelEntries = &levelEntries;
                for (int j = 0; j < gameState->pattyMemberCount_5690_; j++) {
                    pattyMember = &gameState->pattyMembers_3984_[j];
                    ClearLevelEntries_0208247c(memberLevelEntries);
                    ReadLevelEntries_02082490(memberLevelEntries, g_fileScratchSpace, scriptSize, pattyMember->levels_2_[i], 0);
                    pattyMember->experience_1c_[i] = memberLevelEntries->requestedLevelEntry_0_.requiredExperience_0_0_;
                    pattyMember->remainingSkillPoints_f4_ += memberLevelEntries->requestedLevelEntry_0_.skillPoints_4_7_;
                    if (i == GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember)) {
                        matchedMemberData = &memberData;
                        Struct_0201099c_11* calculatedStats = &matchedMemberData->unknown_3c_;
                        InitPartyMemberData_02082828(matchedMemberData);
                        SetLevelStats_02083cbc(matchedMemberData, &levelEntries, levelEntries.attributeSusceptibilities_3c_);
                        short* itemIds = pattyMember->appearance_160_.itemIds_0_;
                        for (int k = 0; k < 8; k++) {
                            ItemData_0201099c_9* itemData = FindItemData_020dedd0(&itemTable, itemIds[inline_0201099c_2(k)->appearanceSlot_0_]);
                            if (itemData != NULL) {
                                memcpy(&memberData.equipment_194_[inline_0201099c_2(k)->equipmentSlot_1_], itemData, sizeof(ItemData_0201099c_9));
                            }
                        }
                        CalculatePartyMemberStats_02083e28(&memberData, 0);
                        pattyMember->stats_14c_[0].unknown_0_0_ = matchedMemberData->stats_0_[0].unknown_0_0_;
                        pattyMember->stats_14c_[0].unknown_1_2_ = matchedMemberData->stats_0_[0].unknown_1_2_;
                        pattyMember->stats_14c_[0].unknown_2_4_ = matchedMemberData->stats_0_[0].unknown_2_4_;
                        pattyMember->stats_14c_[1].unknown_0_0_ = matchedMemberData->stats_0_[1].unknown_0_0_;
                        pattyMember->stats_14c_[1].unknown_1_2_ = matchedMemberData->stats_0_[1].unknown_1_2_;
                        pattyMember->stats_14c_[1].unknown_2_4_ = matchedMemberData->stats_0_[1].unknown_2_4_;
                        pattyMember->stats_14c_[2].unknown_0_0_ = matchedMemberData->stats_0_[2].unknown_0_0_;
                        pattyMember->stats_14c_[2].unknown_1_2_ = inline_0201099c_3(calculatedStats);
                        pattyMember->stats_14c_[2].unknown_2_4_ = inline_0201099c_4(calculatedStats);
                        Struct_0201099c_12* statsEntry = &pattyMember->stats_14c_[3];
                        statsEntry->unknown_0_0_ = inline_0201099c_3(calculatedStats);
                        statsEntry->unknown_1_2_ = inline_0201099c_4(calculatedStats);
                        statsEntry->unknown_2_4_ = inline_0201099c_5(calculatedStats);
                        pattyMember->defense_15c_0_ = inline_0201099c_6(calculatedStats);
                        pattyMember->style_15d_2_ = matchedMemberData->stats_0_[3].unknown_0_0_;
                    }
                }
            }
        }
        BackgroundLoader::RemoveLockGlobal();
        SignedAllocatorHeader* itemAllocatorHeader = itemAllocator.GetSignedAllocator();
        itemAllocator.Destroy();
        func_02012da4(&gMainHeap_02114e20, itemAllocatorHeader);
    }
}
