#include "Filesystem/BackgroundLoader.h"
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

#if defined(jpn)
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
extern "C" void func_02073864(void *arg0, void *arg1, const char *arg2, short *arg3, unsigned short arg4, unsigned char arg5);
extern "C" void *func_02053c6c(unsigned char *arg0);
extern "C" void CalculatePartyMemberStats_02083e28(void *memberData, int outStats);
extern "C" void SetSkillEntriesPanelSkill_ov013_0218782c(void *panel, signed char memberIndex, unsigned char skillRow);
extern "C" void UpdateSkillEntriesPanel_ov013_021870c0(void *panel);

// JPN: UpdateSkillPointAllocationScreen_ov002_02168354
extern "C" ARM void UpdateSkillPointAllocationScreen_ov002_02168354(char *arg0) {
    *(unsigned int *) (arg0 + 0x22ac) |= 4;
    if (UpdateSkillPointAllocationWindows_ov013_021847c4(arg0 + 0xc20 + 0x1000, *(int *) (arg0 + 0x1a68)) == 6) {
        GameState *var1 = GameState::GetInstance();
        GetMessageWindow_020421a0();
        *(unsigned int *) (arg0 + 0x22ac) &= ~4;
        if (*(unsigned char *) (arg0 + 0x2289) == 0) {
            char *var2 =
                (char *) GetPartyMemberBaseByIndex_0200ff1c(var1, GetMemberListEntry_ov002_021574d4(arg0, *(short *) (arg0 + 0x1ad0)));
            if (var2 != 0) {
                ApplySkillPointAllocation_ov013_02184c8c(arg0 + 0xc20 + 0x1000, var2);
            }
            if (var2 != 0) {
                ((SafeAllocator *) (arg0 + 0x3c8 + 0x400))->Reset();
                *(void **) (arg0 + 0x2284) = ((SafeAllocator *) (arg0 + 0x3c8 + 0x400))->Allocate(0x6e);
                memset(*(void **) (arg0 + 0x2284), 0, 0x6e);
                *(unsigned char *) (arg0 + 0x2289) =
                    LearnNewSkillEntries_0209a678(arg0 + 0x274 + 0x2000, var2, *(unsigned short **) (arg0 + 0x2284));
                if (IsLocalWirelessOn_0202b7d8((int *) func_0202ae18())) {
                    int var3 = GetMemberListEntry_ov002_021574d4(arg0, *(short *) (arg0 + 0x1ad0));
                    QueuePartyMemberStatusPacket_ov017_021c9e00(var3, 0, 0, 0);
                    QueuePartyMemberSkillPointsPackets_ov017_021ccc34(var3);
                    QueueLearnedSkillEntriesPacket_ov017_021cd0d8(var3, *(unsigned short **) (arg0 + 0x2284), *(unsigned char *) (arg0 + 0x2289));
                }
                if (*(unsigned char *) (arg0 + 0x2289) == 0) {
                    *(int *) (arg0 + 0x1a88) += 1;
                    return;
                }
                *(void **) (arg0 + 0x2280) = ((SafeAllocator *) (arg0 + 0x3c8 + 0x400))->Allocate(8);
                ResetStringList_020727d8(*(StringList_020727d8 **) (arg0 + 0x2280));
                func_02073864(*(void **) (arg0 + 0x2280), arg0 + 0x3c8 + 0x400,
                              ((StringList*)((Struct_0201099c_3 *) (arg0 + 8)))->GetString(0x64), 0, 0, 0);
                CalculatePartyMemberStats_02083e28(func_02053c6c((unsigned char *) var2), 0);
            }
        }
        *(int *) (arg0 + 0x1a88) += 1;
    } else {
        int var4 = *(int *) (arg0 + 0x2204);
        int var5 = GetMemberListEntry_ov002_021574d4(arg0, *(short *) (arg0 + 0x1ad0));
        SetSkillEntriesPanelSkill_ov013_0218782c(arg0 + 0x3c8 + 0x1800, (signed char) var5, (unsigned char) var4);
        UpdateSkillEntriesPanel_ov013_021870c0(arg0 + 0x3c8 + 0x1800);
    }
}
#endif
