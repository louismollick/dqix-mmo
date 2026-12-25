#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_0201099c_3;
struct StringList_020727d8;

extern "C" unsigned char UpdateSkillPointAllocationWindows_ov013_021847c4(void *allocationWindows, int ticks);
extern "C" char *GetMessageWindow_020421a0();
extern "C" int GetMemberListEntry_ov002_021574d4(void *menu, int listIndex);
extern "C" void ApplySkillPointAllocation_ov013_02184c8c(void *allocationWindows, void *member);
extern "C" void *memset(void *arg0, int arg1, unsigned int arg2);
extern "C" unsigned char LearnNewSkillEntries_0209a678(char *skillTable, void *partyMember, unsigned short *outLearnedSkillEntryIds);
extern "C" void *func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" void QueuePartyMemberSkillPointsPackets_ov017_021ccc34(int memberIndex);
extern "C" void QueueLearnedSkillEntriesPacket_ov017_021cd0d8(int memberIndex, unsigned short *learnedSkillEntryIds, int learnedSkillEntryCount);
extern "C" void ResetStringList_020727d8(StringList_020727d8 *stringList);
extern "C" void LoadStringList_020728ac(void *stringList, void *allocator, void *scriptData, unsigned int scriptSize, int idFilter, int idFilterCount, int skippedStringCount);
extern "C" void InitNounTable_020e526c(void *nounTable);
extern "C" void LoadNounTable_020e5604(void *nounTable, void *allocator, void *fileData, unsigned int fileSize);
extern "C" void *func_02053c6c(unsigned char *arg0);
extern "C" void CalculatePartyMemberStats_02083e28(void *memberData, int outStats);

extern "C" const char data_ov002_0216d300[];
extern "C" const char data_ov002_0216d315[];

// USA: UpdateSkillPointAllocationScreen_ov002_02168354
extern "C" ARM void UpdateSkillPointAllocationScreen_ov002_02168354(char *menu) {
    unsigned int fileSize;
    *(unsigned int *) (menu + 0x247c) |= 4;
    if (UpdateSkillPointAllocationWindows_ov013_021847c4(menu + 0xd70 + 0x1000, *(int *) (menu + 0x1ba0)) != 6) {
        return;
    }
    GameState *gameState = GameState::GetInstance();
    GetMessageWindow_020421a0();
    *(unsigned int *) (menu + 0x247c) &= ~4;
    if (*(unsigned char *) (menu + 0x2455) == 0) {
        char *member =
            (char *) GetPartyMemberBaseByIndex_0200ff1c(gameState, GetMemberListEntry_ov002_021574d4(menu, *(short *) (menu + 0x1c08)));
        if (member != 0) {
            ApplySkillPointAllocation_ov013_02184c8c(menu + 0xd70 + 0x1000, member);
        }
        if (member != 0) {
            ((SafeAllocator *) (menu + 0x64 + 0x800))->Reset();
            *(void **) (menu + 0x2450) = ((SafeAllocator *) (menu + 0x64 + 0x800))->Allocate(0x6e);
            memset(*(void **) (menu + 0x2450), 0, 0x6e);
            *(unsigned char *) (menu + 0x2455) =
                LearnNewSkillEntries_0209a678(menu + 0x3c + 0x2400, member, *(unsigned short **) (menu + 0x2450));
            if (IsLocalWirelessOn_0202b7d8((int *) func_0202ae18())) {
                int memberIndex = GetMemberListEntry_ov002_021574d4(menu, *(short *) (menu + 0x1c08));
                QueuePartyMemberStatusPacket_ov017_021c9e00(memberIndex, 0, 0, 0);
                QueuePartyMemberSkillPointsPackets_ov017_021ccc34(memberIndex);
                QueueLearnedSkillEntriesPacket_ov017_021cd0d8(memberIndex, *(unsigned short **) (menu + 0x2450), *(unsigned char *) (menu + 0x2455));
            }
            if (*(unsigned char *) (menu + 0x2455) == 0) {
                *(int *) (menu + 0x1bc0) += 1;
                return;
            }
            BackgroundLoader::AddLockGlobal();
            BackgroundLoader::FreeAllocationsGlobal();
            const char *fileName = ((StringList*)((Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x65);
            void *file        = ExtractFileFromGP2((const char*)(((StringList*)((Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x64)), (const char*)(fileName), (unsigned int*)(&fileSize));
            *(void **) (menu + 0x2448) = ((SafeAllocator *) (menu + 0x64 + 0x800))->Allocate(8);
            ResetStringList_020727d8(*(StringList_020727d8 **) (menu + 0x2448));
            if (file != 0) {
                LoadStringList_020728ac(*(void **) (menu + 0x2448), menu + 0x64 + 0x800, file, fileSize, 0, 0, 0);
            }
            file                       = ExtractFileFromGP2((const char*)(data_ov002_0216d300), (const char*)(data_ov002_0216d315), (unsigned int*)(&fileSize));
            *(void **) (menu + 0x244c) = ((SafeAllocator *) (menu + 0x64 + 0x800))->Allocate(0xc);
            InitNounTable_020e526c(*(void **) (menu + 0x244c));
            if (file != 0) {
                LoadNounTable_020e5604(*(void **) (menu + 0x244c), menu + 0x64 + 0x800, file, fileSize);
            }
            BackgroundLoader::RemoveLockGlobal();
            CalculatePartyMemberStats_02083e28(func_02053c6c((unsigned char *) member), 0);
        }
    }
    *(int *) (menu + 0x1bc0) += 1;
}
