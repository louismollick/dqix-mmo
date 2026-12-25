#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/OverlayId.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct StringList_020727d8;
struct LocalWireless_0202b2f0;
struct SkillTable_0200f3a4_8;
struct SkillTable_0209a470;
struct SpellTable_02086f24_6;
struct Struct_02013fb4;
struct Struct_ov023_021eeaac_2;

extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void ResetStringList_020727d8(StringList_020727d8* stringList);
extern "C" void LoadStringList_020728ac(void* stringList, void* allocator, int scriptData, int scriptSize, int idFilter, int idFilterCount, int skippedStringCount);
extern "C" void func_ov000_0215fa84(void* arg0, short* arg1, short* arg2, short* arg3);
extern "C" int func_ov023_021ed92c();
extern "C" void func_020de848(void* arg0);
extern "C" int LoadItemTableByIds_020de9a4(void* itemTable, void* allocator, void* fileData, unsigned int fileSize, void* itemIds, unsigned short itemIdCount);
extern "C" void* InitItemTable_020de824(void* itemTable);
extern "C" void ResetItemContext_0207cbe8(char* itemContext);
extern "C" int AddItem_0207d300(void* itemContext, int itemId, int count, int isAliveRequired);
extern "C" int AddItemToPartyMember_0207ccf0(void* itemContext, int itemId, int count, int memberIndex, int isBagAllowed, int isOverflowToHeldItems, int arg6);

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void ClearSkillTable_0209a338(SkillTable_0200f3a4_8* table);
extern "C" void BuildSkillTable_0209a470(SkillTable_0209a470* table, SafeAllocator* allocator, Struct_02013fb4* scriptData, int scriptSize);
extern "C" void ClearSpellTable_0209a804(int* table);
extern "C" void BuildSpellTable_0209a8b4(SpellTable_02086f24_6* table, SafeAllocator* allocator, Struct_02013fb4* scriptData, int scriptSize);
extern "C" void ResetBattleEndPhaseState_ov023_021eefac(Struct_ov023_021eeaac_2* phaseState);

extern "C" int* _ZZ21inline_ov023_021f4c04vE1s;
extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;
extern char data_ov023_021fe1d8;
extern char data_ov023_021fe1ee;
extern char data_ov023_021fe200;
extern char data_ov023_021fe218;
#if defined(jpn)
extern char data_ov023_021fd49e[];
#endif

struct Struct_ov023_021eeaac {
    short itemId_0_;
    unsigned short monsterId_2_;
    char unknown_4_;
    signed char memberIndex_5_;
};

static inline SafeAllocator* inline_ov000_02166804(GameResources* arg0, int arg1) {
    return &arg0->allocator_array_38[arg1];
}

// USA: UpdateBattleEndLoadPhase_ov023_021eeaac
extern "C" ARM int UpdateBattleEndLoadPhase_ov023_021eeaac(char* battleScene) {
#if defined(jpn)
 enum {Enum_ov023_021eeaac_3756=0xe28, Enum_ov023_021eeaac_22788=0x5af4, Enum_ov023_021eeaac_22784=0x5af0, Enum_ov023_021eeaac_22736=0x5ac0, Enum_ov023_021eeaac_668=0x218, Enum_ov023_021eeaac_22796=0x5afc, Enum_ov023_021eeaac_22785=0x5af1};
#else
 enum {Enum_ov023_021eeaac_3756=0xeac, Enum_ov023_021eeaac_22788=0x5904, Enum_ov023_021eeaac_22784=0x5900, Enum_ov023_021eeaac_22736=0x58d0, Enum_ov023_021eeaac_668=0x29c, Enum_ov023_021eeaac_22796=0x590c, Enum_ov023_021eeaac_22785=0x5901};
#endif
    GameResources* gameResources = GetGameResources();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int* phaseState = _ZZ21inline_ov023_021f4c04vE1s;
    SafeAllocator* allocator = inline_ov000_02166804(gameResources, 5);
    if (phaseState[0] == 0) {
        LoadOverlay_020a1940(OVERLAY_ID(13));
#if defined(jpn)
        phaseState[1] = backgroundLoader->QueueLoadFile(data_ov023_021fd49e, NULL);
#else
        phaseState[1] = backgroundLoader->QueueLoadFileInGP2(&data_ov023_021fe1d8, &data_ov023_021fe1ee, NULL);
#endif

        phaseState[0]++;
    } else if (phaseState[0] == 1) {
        if (backgroundLoader->GetTaskStatus(phaseState[1]) == 0) {
            return *(int*)(battleScene + Enum_ov023_021eeaac_3756);
        }
        unsigned int scriptSize;
        void* scriptData;
        backgroundLoader->GetLoadedFileByID(phaseState[1], &scriptData, &scriptSize);
        ResetStringList_020727d8((StringList_020727d8*)(battleScene + Enum_ov023_021eeaac_22788));
        LoadStringList_020728ac(battleScene + Enum_ov023_021eeaac_22788, allocator, (int)scriptData, scriptSize, 0, 0, 0);
        backgroundLoader->RemoveTask(phaseState[1]);
#if defined(jpn)
        phaseState[1] = backgroundLoader->QueueLoadGP1(gItemDataPath_020f2a38, NULL);
#else
        phaseState[1] = backgroundLoader->QueueLoadFileInGP2(gItemDataPath_020f2a38, data_020f2a30, NULL);
#endif

        phaseState[0]++;
    } else if (phaseState[0] == 2) {
        int memberIndex;
        unsigned int fileSize;
        void* fileData;
        int itemIdCount;
        short itemIds[10];
        short* itemIdSlot;
        unsigned short* dropItemId;
        int i;
        int orderIndex;
        short stealQuestId;
        short stolenItemId;
        short stealMonsterId;
        char stolenItemContext[0x38];
        void* itemTable;
        Struct_ov023_021eeaac* drop;
        int dropRecipientMask;
        GameState* gameState;
        char* party;
        int hasRecipient;
        char dropItemContext[0x38];
        int result;
        int dropIndex;
        int protagonistObjectIndex;
        if (backgroundLoader->GetTaskStatus(phaseState[1]) == 0) {
            return *(int*)(battleScene + Enum_ov023_021eeaac_3756);
        }
        backgroundLoader->GetLoadedFileByID(phaseState[1], &fileData, &fileSize);
        itemIdCount = *(unsigned char*)(battleScene + Enum_ov023_021eeaac_22784);
        if (itemIdCount > 8) {
            itemIdCount = 8;
        }
        itemIdSlot = itemIds;
        dropItemId = (unsigned short*)(battleScene + Enum_ov023_021eeaac_22736);
        for (i = 0; i < itemIdCount; i++) {
            *itemIdSlot = *dropItemId;
            itemIdSlot++;
            dropItemId += 3;
        }
        if (*(short*)(*(char**)(battleScene + Enum_ov023_021eeaac_668) + 0x8e4a) > 0) {
            func_ov000_0215fa84(*(void**)(battleScene + Enum_ov023_021eeaac_668), &stealQuestId, &stealMonsterId, &stolenItemId);
            itemIds[itemIdCount] = stolenItemId;
            itemIdCount++;
            if (stealQuestId == 0x18 && func_ov023_021ed92c()) {
                *(unsigned char*)(*(char**)(battleScene + Enum_ov023_021eeaac_668) + 0x8e97) = 1;
            }
        }
        *(void**)(battleScene + Enum_ov023_021eeaac_22796) = allocator->Allocate(0x18);
        func_020de848(*(void**)(battleScene + Enum_ov023_021eeaac_22796));
        LoadItemTableByIds_020de9a4(*(void**)(battleScene + Enum_ov023_021eeaac_22796), allocator, fileData, fileSize, itemIds, itemIdCount);
        backgroundLoader->RemoveTask(phaseState[1]);
        if (*(short*)(*(char**)(battleScene + Enum_ov023_021eeaac_668) + 0x8e4a) > 0) {
            itemIdCount--;
            ((SafeAllocator*)stolenItemContext)->ResetAllocatorPointer();
            InitItemTable_020de824(stolenItemContext + 0x14);
            ResetItemContext_0207cbe8(stolenItemContext);
            ResetItemContext_0207cbe8(stolenItemContext);
            *(void**)(stolenItemContext + 0x2c) = *(void**)(battleScene + Enum_ov023_021eeaac_22796);
            AddItem_0207d300(stolenItemContext, itemIds[itemIdCount], 1, 0);
        }
        itemTable = *(void**)(battleScene + Enum_ov023_021eeaac_22796);
        drop = (Struct_ov023_021eeaac*)(battleScene + Enum_ov023_021eeaac_22736);
        dropRecipientMask = *(signed char*)(battleScene + Enum_ov023_021eeaac_22785);
        gameState = GameState::GetInstance();
        party = (char*)GetParty_02010828(gameState);
        hasRecipient = 0;
        for (orderIndex = 0; orderIndex < *(unsigned char*)(party + 0xf7c); orderIndex++) {
            if (dropRecipientMask & (1 << *(unsigned char*)(party + orderIndex + 0xf78))) {
                hasRecipient = 1;
                break;
            }
        }
        if (hasRecipient) {
            protagonistObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
            for (dropIndex = 0; dropIndex < itemIdCount; dropIndex++, drop++) {
                ((SafeAllocator*)dropItemContext)->ResetAllocatorPointer();
                InitItemTable_020de824(dropItemContext + 0x14);
                ResetItemContext_0207cbe8(dropItemContext);
                ResetItemContext_0207cbe8(dropItemContext);
                *(void**)(dropItemContext + 0x2c) = itemTable;
                memberIndex = drop->memberIndex_5_;
                if (memberIndex < 0) {
                    result = AddItem_0207d300(dropItemContext, drop->itemId_0_, 1, 1);
                } else {
                    if (protagonistObjectIndex != memberIndex && (IsLocalWirelessPlayerJoined_0202c1c0(func_0202ae18(), memberIndex) != 0 || protagonistObjectIndex != 0)) {
                        if (dropRecipientMask & (1 << protagonistObjectIndex)) {
                            memberIndex = protagonistObjectIndex;
                        }
                    }
                    result = AddItemToPartyMember_0207ccf0(dropItemContext, drop->itemId_0_, 1, memberIndex, 1, 0, 1);
                }
                drop->monsterId_2_ &= ~0x8000;
                if (result == 2) {
                    drop->monsterId_2_ |= 0x8000;
                }
            }
        }
        phaseState[1] = backgroundLoader->QueueLoadFile(&data_ov023_021fe200, NULL);
        phaseState[0]++;
    } else if (phaseState[0] == 3) {
        if (backgroundLoader->GetTaskStatus(phaseState[1]) == 0) {
            return *(int*)(battleScene + Enum_ov023_021eeaac_3756);
        }
        unsigned int scriptSize;
        void* scriptData;
        backgroundLoader->GetLoadedFileByID(phaseState[1], &scriptData, &scriptSize);
        ClearSkillTable_0209a338((SkillTable_0200f3a4_8*)(phaseState + 0xe8 / 4));
        BuildSkillTable_0209a470((SkillTable_0209a470*)(phaseState + 0xe8 / 4), allocator, (Struct_02013fb4*)scriptData, scriptSize);
        backgroundLoader->RemoveTask(phaseState[1]);
        phaseState[1] = backgroundLoader->QueueLoadFile(&data_ov023_021fe218, NULL);
        phaseState[0]++;
    } else if (phaseState[0] == 4) {
        if (backgroundLoader->GetTaskStatus(phaseState[1]) == 0) {
            return *(int*)(battleScene + Enum_ov023_021eeaac_3756);
        }
        unsigned int scriptSize;
        void* scriptData;
        backgroundLoader->GetLoadedFileByID(phaseState[1], &scriptData, &scriptSize);
        ClearSpellTable_0209a804(phaseState + 0xf0 / 4);
        BuildSpellTable_0209a8b4((SpellTable_02086f24_6*)(phaseState + 0xf0 / 4), allocator, (Struct_02013fb4*)scriptData, scriptSize);
        backgroundLoader->RemoveTask(phaseState[1]);
        ResetBattleEndPhaseState_ov023_021eefac((Struct_ov023_021eeaac_2*)phaseState);
        return 3;
    }
    return *(int*)(battleScene + Enum_ov023_021eeaac_3756);
}
