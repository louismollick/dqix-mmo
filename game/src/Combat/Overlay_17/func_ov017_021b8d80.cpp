#if defined(jpn)
enum { Enum_ov017_021b8d80_140 = 0x4c };
#else
enum { Enum_ov017_021b8d80_140 = 0x8c };
#endif

#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" int GetMessageWindow_020421a0();
struct QuestDisplay_0208ba54;
extern "C" void ReleaseQuestDisplay_0208ba54(struct QuestDisplay_0208ba54* display);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void DestroyBattleRecords_ov008_021845ac(void* battleRecords);
extern "C" void RestartMapDisplay_020dc2d0(int modeOverride);
struct GameResources;
void SetSubBrightness(GameResources*, int, int);
struct Struct_02061c04_11;
extern "C" void ResetTalkNPCAndReplies_ov017_021b994c(struct Struct_02061c04_11* talkTask);
extern "C" void LoadFileTables_020a0c0c(void);

extern int gMainHeap_02114e20;

// USA: EndTalkTask_ov017_021b8d80
extern "C" ARM void EndTalkTask_ov017_021b8d80(unsigned char* talkTask) {
    GameResources* gameResources = GetGameResources();
    if (*(int*)(talkTask + 0x120) > -1) {
        int loader = (int)BackgroundLoader::GetInstance();
        ((BackgroundLoader*)(loader))->RemoveTask((int)(*(int*)(talkTask + 0x120)));
    }

    if (talkTask[0x137] == 0) {
        *(int*)((char*)GetMessageWindow_020421a0() + Enum_ov017_021b8d80_140) = 0;
        ReleaseQuestDisplay_0208ba54((struct QuestDisplay_0208ba54*)(talkTask + 0x30));
        SafeAllocator* allocator = (SafeAllocator*)(talkTask + 0x8);
        void* allocatorHeader = allocator->GetSignedAllocator();
        if (allocatorHeader) {
            allocator->Destroy();
            func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, allocatorHeader);
        }
    }

    if (talkTask[0x128] != 0) {
        DestroyBattleRecords_ov008_021845ac(*(void**)(talkTask + 0x118));
        SafeAllocator* recordsAllocator = (SafeAllocator*)(talkTask + 0x1c);
        void* recordsAllocatorHeader = recordsAllocator->GetSignedAllocator();
        if (recordsAllocatorHeader) {
            recordsAllocator->Destroy();
            func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, recordsAllocatorHeader);
        }
        *(int*)(talkTask + 0x118) = 0;

        volatile unsigned short* bgControl = (volatile unsigned short*)0x4001008;
        bgControl[0] = (bgControl[0] & ~3) | 1;
        bgControl[1] = (bgControl[1] & ~3) | 2;
        bgControl[2] = bgControl[2] & ~3;

        RestartMapDisplay_020dc2d0(0);
        SetSubBrightness(gameResources, 0, 0xf);
    }

    ResetTalkNPCAndReplies_ov017_021b994c((struct Struct_02061c04_11*)talkTask);
    LoadFileTables_020a0c0c();
}
