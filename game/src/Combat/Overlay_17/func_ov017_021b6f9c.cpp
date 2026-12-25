#if defined(jpn)
enum { Enum_ov017_021b6f9c_17408 = 0x4100, Enum_ov017_021b6f9c_174 = 0xfe, Enum_ov017_021b6f9c_1788 = 0x4ec, Enum_ov017_021b6f9c_2908 = 0x93c };
#else
enum { Enum_ov017_021b6f9c_17408 = 0x4400, Enum_ov017_021b6f9c_174 = 0xae, Enum_ov017_021b6f9c_1788 = 0x6fc, Enum_ov017_021b6f9c_2908 = 0xb5c };
#endif

#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_020a1e54 func_020a3bcc
#endif

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_ov000_021604f0(void);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void func_020a1e54(int arg0);
extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);
extern "C" void EnablePlayerControl_020397c0(void* object);
struct PartyMember_02053f7c_3;
extern "C" void SetPartyMemberBattleId_02053f7c(PartyMember_02053f7c_3* member, unsigned short battleId, int isForced);
extern "C" ARM void func_ov017_021c3f70(unsigned short arg0);
extern "C" void LoadFileTables_020a0c0c(void);
struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5* queue, int type);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void RequestBMDJEntryVisibilityRestore_02017d68(void* zone);
extern "C" void* func_020d6c00(void);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);
struct Struct_020a3578;
extern "C" void func_020a3578(Struct_020a3578* arg0);

extern AllocatorUnion gMainHeap_02114e20;

// USA: TearDownBattle_ov017_021b6f9c
extern "C" ARM void TearDownBattle_ov017_021b6f9c(char* battleManager) {
    char* gameResources = (char*)GetGameResources();
    unsigned short battleFlags = *(unsigned short*)(battleManager + 0x600 + 0xb6);
    int scriptedBattleId = *(int*)(battleManager + 0x28);
    unsigned int isPartyWipedOut = battleFlags & 0x2000;

    unsigned short pendingBattleId = *(unsigned short*)(gameResources + Enum_ov017_021b6f9c_17408 + Enum_ov017_021b6f9c_174);
    unsigned short* pendingBattle = (unsigned short*)(gameResources + Enum_ov017_021b6f9c_174 + Enum_ov017_021b6f9c_17408);
    if (pendingBattleId == *(unsigned short*)(battleManager + 0x24)) {
        pendingBattle[0] = 0;
        pendingBattle[1] = 0;
    }

    if (*(int*)(battleManager + 0x6ac) != 0) {
        func_ov000_021604f0();
    }

    SafeAllocator* allocator = (SafeAllocator*)(battleManager + 0x8);
    void* block = allocator->GetSignedAllocator();
    if (block) {
        allocator->Destroy();
        func_02012da4(&gMainHeap_02114e20, block);
    }

    if (*(unsigned short*)(battleManager + 0x600 + 0xb6) & 0x800) {
        func_020a1e54(1);
        PopSubOverlay_020a1f4c(1);
    }

    GameObject* currentLeader = GameState::GetInstance()->GetUnknownGameObject();
    EnablePlayerControl_020397c0(currentLeader);
    SetPartyMemberBattleId_02053f7c((PartyMember_02053f7c_3*)currentLeader, 0, 0);
    func_ov017_021c3f70(0);

    allocator->ResetAllocatorPointer();
    func_020a3578((Struct_020a3578*)(battleManager + 0x1c));

    *(int*)(battleManager + 0x6ac) = 0;
    *(int*)(battleManager + 0x6b0) = 0;
    *(unsigned short*)(battleManager + 0x600 + 0xb4) = 1;
    *(unsigned short*)(battleManager + 0x600 + 0xb6) = 0;
    *(int*)(battleManager + 0x6b8) = 0;

    ClearFlags00((GameResources*)gameResources, 0x800);
    LoadFileTables_020a0c0c();

    int* queue = *(int**)(gameResources + 0x3000 + Enum_ov017_021b6f9c_1788);
    char* battleTransitionTask = *(char**)(gameResources + 0x3000 + Enum_ov017_021b6f9c_2908);
    int isVisibilityRestoreAllowed;
    if (scriptedBattleId < 0 || IsTypeInQueue_02046b60((Queue_02038598_5*)queue, 4) == 0) {
        isVisibilityRestoreAllowed = 1;
    } else {
        isVisibilityRestoreAllowed = 0;
    }

    void* zone = GetZone3D_02012fe4();
    if (isVisibilityRestoreAllowed != 0 && isPartyWipedOut == 0 && *(unsigned char*)(battleTransitionTask + 8) != 0) {
        RequestBMDJEntryVisibilityRestore_02017d68(zone);
    }

    ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x40000);
}
