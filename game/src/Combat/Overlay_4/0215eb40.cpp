#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov004_0215eb40_2 {
    unsigned short skillEntryIds_0_[7];
    unsigned char requiredSkillPoints_e_[7];
    unsigned char entryCount_15_;
};

struct Struct_ov004_02170b90 {
    struct Struct_ov004_0215eb40_2 skillSets_0_[26];
    unsigned char unknown_23c_;
    unsigned char skillSetCount_23d_;
    unsigned char highestSkill_23e_;
    unsigned char pageCount_23f_;
};

struct Struct_0209a348 { void* pEntries_0_; void* unknown_4_; };
struct SkillTable_0200f3a4_8 { int unknown_0_; int unknown_4_; };
struct Struct_0209a670 { char unknown_0_[4]; int unknown_4_; };

struct Struct_ov004_0215eb40_4 {
#if defined(jpn)
    unsigned short id_0_0_ : 12;
    unsigned short unknown_1_4_ : 4;
#else
    unsigned short id_0_0_ : 11;
    unsigned short unknown_1_3_ : 5;
#endif
    unsigned short actionId_2_;
    unsigned int skill_4_0_ : 5;
    unsigned int requiredSkillPoints_4_5_ : 7;
    unsigned int unknown_5_4_ : 20;
    unsigned int unknown_8_;
};

struct Struct_0209a654_2 { struct Struct_ov004_0215eb40_4* pEntries_0_; int count_4_; };

struct ItemData_0201099c_9 {
    unsigned int unknown_0_;
    unsigned int pName_4_;
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 5;
    unsigned int unknown_9_1_ : 23;
    unsigned char unknown_c_[8];
    unsigned short unknown_14_;
};

struct ItemTable_0201099c_10;

class Struct_ov004_0215eb40 {
public:
    virtual void inline_ov004_0215eb40(); virtual void inline_ov004_0215eb40_2(); virtual void inline_ov004_0215eb40_3(); virtual void inline_ov004_0215eb40_4();
    virtual void inline_ov004_0215eb40_5(); virtual void inline_ov004_0215eb40_6(); virtual void inline_ov004_0215eb40_7(); virtual void inline_ov004_0215eb40_8();
    virtual void inline_ov004_0215eb40_9(); virtual void inline_ov004_0215eb40_10(); virtual void inline_ov004_0215eb40_11(); virtual void inline_ov004_0215eb40_12();
    virtual void inline_ov004_0215eb40_13(); virtual void inline_ov004_0215eb40_14(); virtual void inline_ov004_0215eb40_15(); virtual void inline_ov004_0215eb40_16();
    virtual void inline_ov004_0215eb40_17(); virtual void inline_ov004_0215eb40_18(); virtual void inline_ov004_0215eb40_19(); virtual void inline_ov004_0215eb40_20();
    virtual void inline_ov004_0215eb40_21(); virtual void inline_ov004_0215eb40_22(); virtual void inline_ov004_0215eb40_23(); virtual void inline_ov004_0215eb40_24();
    virtual void inline_ov004_0215eb40_25(); virtual void inline_ov004_0215eb40_26(); virtual void inline_ov004_0215eb40_27(); virtual void inline_ov004_0215eb40_28();
    virtual void inline_ov004_0215eb40_29(); virtual void inline_ov004_0215eb40_30(); virtual void inline_ov004_0215eb40_31(); virtual void inline_ov004_0215eb40_32();
    virtual void inline_ov004_0215eb40_33(); virtual void inline_ov004_0215eb40_34(); virtual void inline_ov004_0215eb40_35(); virtual void inline_ov004_0215eb40_36();
    virtual void inline_ov004_0215eb40_37(); virtual void inline_ov004_0215eb40_38(); virtual void inline_ov004_0215eb40_39(); virtual void inline_ov004_0215eb40_40();
    virtual void inline_ov004_0215eb40_41(); virtual void inline_ov004_0215eb40_42(); virtual void inline_ov004_0215eb40_43(); virtual void inline_ov004_0215eb40_44();
    virtual void inline_ov004_0215eb40_45(); virtual void inline_ov004_0215eb40_46(); virtual void inline_ov004_0215eb40_47(); virtual void inline_ov004_0215eb40_48();
    virtual void inline_ov004_0215eb40_49(); virtual void inline_ov004_0215eb40_50(); virtual void inline_ov004_0215eb40_51(); virtual void inline_ov004_0215eb40_52();
    virtual void inline_ov004_0215eb40_53(); virtual void inline_ov004_0215eb40_54(); virtual void inline_ov004_0215eb40_55(); virtual void inline_ov004_0215eb40_56();
    virtual void inline_ov004_0215eb40_57(); virtual void inline_ov004_0215eb40_58();
    virtual ItemTable_0201099c_10* inline_ov004_0215eb40_59();
};

struct Struct_ov004_0215eb40_3 { unsigned char unknown_0_[0x454]; short heldItems_454_[8]; };
struct Struct_0209a678_2 { unsigned char unknown_0_[0x464]; unsigned char skillPoints_464_[0x20]; };

extern struct Struct_ov004_02170b90 data_ov004_02170b90[] __attribute__((aligned(4)));
extern unsigned char data_ov004_021707e8;
extern unsigned char data_ov004_0216fdd0[];
extern char data_0212633c[];

extern "C" void ClearSkillTable_0209a338(struct SkillTable_0200f3a4_8*);
extern "C" void LoadSkillTable_0209a348(struct Struct_0209a348*, void*);
extern "C" int func_0209a670(struct Struct_0209a670*);
extern "C" struct Struct_ov004_0215eb40_4* GetSkillTableEntry_0209a654(struct Struct_0209a654_2*, unsigned int);
extern "C" void LearnSkillEntry_02083acc(unsigned char*, int);
extern "C" void ClearLearnedSkillEntry_02083b28(unsigned char*, int);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char*, int);
extern "C" void* func_02053c6c(unsigned char*);
extern "C" struct ItemData_0201099c_9* FindItemData_020dedd0(struct ItemTable_0201099c_10*, int);
extern "C" void* FindMenuObject_ov004_0215e47c(void*, int);
extern "C" void func_ov004_0215ee90(void*);

// USA: BuildLearnedSkillLists_ov004_0215eb40
extern "C" ARM void BuildLearnedSkillLists_ov004_0215eb40(void* menu) {
    struct Struct_0209a348 skillTable;
    GameState* gameState;
    unsigned char* member;
    unsigned char* memberData;
    BackgroundLoader* loader;
    struct ItemTable_0201099c_10* itemTable;
    int itemId;
    int isHeld;
    short* heldItems;
    int i;
    int entryCount;
    int entryIndex;
    struct Struct_ov004_0215eb40_4* skillEntry;
    unsigned char lastSkillIndices[2];

    func_ov004_0215ee90(data_ov004_02170b90);
    gameState = GameState::GetInstance();
    member = (unsigned char*)(void*)GetPartyMemberBaseByIndex_0200ff1c(gameState, *(int*)((char*)&data_ov004_021707e8 + 0x1c));
    memberData = (unsigned char*)func_02053c6c(member);
    if (member == 0 || memberData == 0) {
        return;
    }
    loader = BackgroundLoader::GetInstance();
    loader->MaybeWaitIdle();
    char* entries = data_0212633c;
    ClearSkillTable_0209a338((struct SkillTable_0200f3a4_8*)&skillTable);
    LoadSkillTable_0209a348(&skillTable, entries);
    GetParty_02010828(gameState);

    itemTable = 0;
    {
        Struct_ov004_0215eb40* itemTableObject = (Struct_ov004_0215eb40*)FindMenuObject_ov004_0215e47c(menu, 0x8d);
        if (itemTableObject != 0) {
            itemTable = itemTableObject->inline_ov004_0215eb40_59();
        }
    }
    if (itemTable == 0) {
        goto afterSlots;
    }

    for (itemId = 0x56f9; itemId <= 0x5712; itemId++) {
        isHeld = 0;
        heldItems = ((struct Struct_ov004_0215eb40_3*)*(void**)((char*)member
#if defined(jpn)
            + 0x144))->heldItems_454_;
#else
            + 0x150))->heldItems_454_;
#endif
        for (i = 0; i < 8; i++) {
            if (heldItems[i] == itemId) {
                isHeld = 1;
                break;
            }
        }
        struct ItemData_0201099c_9* itemData = FindItemData_020dedd0(itemTable, (short)itemId);
        if (itemData == 0) {
            continue;
        }
        if (itemData->unknown_8_4_ != 0x1f) {
            continue;
        }
        if (isHeld) {
            LearnSkillEntry_02083acc(memberData, itemData->unknown_14_);
        } else {
            ClearLearnedSkillEntry_02083b28(memberData, itemData->unknown_14_);
        }
    }

afterSlots:
    lastSkillIndices[0] = data_ov004_0216fdd0[0];
    lastSkillIndices[1] = data_ov004_0216fdd0[1];
    entryCount = func_0209a670((struct Struct_0209a670*)&skillTable);
    skillEntry = GetSkillTableEntry_0209a654((struct Struct_0209a654_2*)&skillTable, 0);
    for (entryIndex = 0; entryIndex < entryCount; skillEntry++, entryIndex++) {
        signed char skill = skillEntry->skill_4_0_;
        int skillIndex = (signed char)(skill - 1);
        if (skillIndex < 0) {
            continue;
        }
        unsigned short skillEntryId = skillEntry->id_0_0_;
        bool isLearned = HasLearnedSkillEntry_02083b00(memberData, skillEntryId);
        if (!isLearned) {
            continue;
        }
        unsigned char requiredSkillPoints = skillEntry->requiredSkillPoints_4_5_;
        unsigned char skillPoints = ((struct Struct_0209a678_2*)memberData)->skillPoints_464_[skill];
        int listIndex = -1;
        if ((int)skillEntry->actionId_2_ > 0) {
            listIndex = 0;
        } else if (skillEntry->actionId_2_ == 0) {
            if (skillPoints >= requiredSkillPoints) {
                listIndex = 1;
            }
        }
        if (listIndex == -1) {
            continue;
        }

        struct Struct_ov004_02170b90* skillList = &data_ov004_02170b90[listIndex];
        unsigned char sortSkillPoints = requiredSkillPoints ? requiredSkillPoints : 0x6e;
        struct Struct_ov004_0215eb40_2* skillSet = &skillList->skillSets_0_[skillIndex];
        unsigned short* insertedId = skillSet->skillEntryIds_0_;
        unsigned char* insertedSkillPoints = skillSet->requiredSkillPoints_e_;
        unsigned char setEntryCount = skillSet->entryCount_15_;
        int insertIndex = 0;
        while (insertIndex < setEntryCount) {
            if (sortSkillPoints < *insertedSkillPoints) {
                break;
            }
            insertIndex++;
            insertedId++;
            insertedSkillPoints++;
        }
        int movedCount = setEntryCount - insertIndex;
        if (movedCount > 0) {
            memmove(insertedId + 1, insertedId, movedCount * sizeof(*insertedId));
            memmove(insertedSkillPoints + 1, insertedSkillPoints, movedCount);
        }
        *insertedId = skillEntryId;
        *insertedSkillPoints = sortSkillPoints;
        skillSet->entryCount_15_ = skillSet->entryCount_15_ + 1;
        if ((signed char)lastSkillIndices[listIndex] == skillIndex) {
            continue;
        }
        lastSkillIndices[listIndex] = skillIndex;
        skillList->skillSetCount_23d_ = skillList->skillSetCount_23d_ + 1;
        if (skillList->skillSetCount_23d_ & 1) {
            skillList->pageCount_23f_ = skillList->pageCount_23f_ + 1;
        }
        if (skillList->highestSkill_23e_ < skill) {
            skillList->highestSkill_23e_ = skill;
        }
    }

    loader->RemoveLock();
}
