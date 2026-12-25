#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif
#define REG_DISPCNT (*(volatile unsigned int*)0x04000000)
struct Struct_02018300_3 { char unknown_0_[0xb2]; short moveSpeed_b2_; };
struct GlobalFlags_02012de8;
struct Queue_02038598_5;
struct Struct_ov017_021a5600 {
    unsigned char isSaved_0_;
    char unknown_1_[3];
    int mainCursorIndex_4_, miscCursorIndex_8_;
};
#if defined(jpn)
enum { Enum_ov017_021a5600_76 = 0x34, Enum_ov017_021a5600_9532 = 0x2364,
       Enum_ov017_021a5600_9552 = 0x2378, Enum_ov017_021a5600_173456 = 0x293b8, Enum_ov017_021a5600_179632 = 0x2abd8 };
#else
enum { Enum_ov017_021a5600_76 = 0x4c, Enum_ov017_021a5600_9532 = 0x253c,
       Enum_ov017_021a5600_9552 = 0x2550, Enum_ov017_021a5600_173456 = 0x2a590, Enum_ov017_021a5600_179632 = 0x2bdb0 };
#endif
struct Struct_ov017_021a5600_2 {
    unsigned char unknown_0_, isFinished_1_;
    char unknown_2_[6];
    int step_8_;
    SafeAllocator allocator_c_;
    unsigned char isItemHandover_20_, isChosenItemRemoved_21_;
    char unknown_22_[2];
    Struct_ov017_021a5600 savedCursors_24_;
};
extern "C" void SetPartyMemberPanelFlags_0202738c(unsigned char*, int, int, int);
extern "C" void HidePartyMemberPanels_02027304(unsigned char*, int);
extern "C" void ReleaseFileTablesForSpace_020a0cc4(int);
extern "C" void LoadFileTables_020a0c0c();
extern "C" void InitFieldMenu_ov002_0215505c(char*);
extern "C" void AllocateFieldMenuBuffers_ov002_02154d40(char*, SafeAllocator*);
extern "C" int UpdateFieldMenu_ov002_02155960(char*, int);
extern "C" void DestroyFieldMenu_ov002_021556fc(char*);
extern "C" void FreeFieldMenuTaskMemory_ov017_021a55b0(Struct_ov017_021a5600_2*);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(GameResources*, int, int, int, int);
extern "C" GlobalFlags_02012de8* func_020d6c00();
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" unsigned char* GetFollowCamera_020100f8(char*);
extern "C" void SetCameraFlags_020a28a0(unsigned char*, unsigned char);
extern "C" void ClearCameraFlags_020a28b0(unsigned char*, int);
extern "C" void ShowPartyMemberPanels_02027288(unsigned char*, int);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void func_020a1df8(int);
extern "C" void PushSubOverlay_020a1ef0(int);
extern "C" void SetFieldMenuItemHandoverFlags_ov002_021556ec(void*, int, int);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
extern "C" void EnablePlayerControl_020397c0(void*);
extern "C" void func_0202ac74();
extern "C" int func_02046708(GlobalFlags_02012de8*, unsigned int);
extern "C" void RequestGuestReloadCheck_ov017_021a01bc(unsigned char*);
extern "C" void ApplyPlayerControlRequest_02039830(void*);
extern "C" void func_ov017_021a5974(char*);
extern AllocatorUnion gMainHeap_02114e20;
extern char* gFieldMenu_ov017_021d83ac;
// USA: UpdateFieldMenuTask_ov017_021a5600
extern "C" ARM void UpdateFieldMenuTask_ov017_021a5600(Struct_ov017_021a5600_2* fieldMenuTask) {
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = GetGameResources();
    Struct_02018300_3* currentLeader = (Struct_02018300_3*)gameState->GetUnknownGameObject();
    GlobalFlags_02012de8* globalFlags = func_020d6c00();
    DisablePlayerControl_020397cc(currentLeader, 1);
    currentLeader->moveSpeed_b2_ = 0;
    SetFlags04(gameResources, 0xc0);
    unsigned char* camera = GetFollowCamera_020100f8((char*)gameState);
    SetCameraFlags_020a28a0(camera, 3);
    int tickCount = gameState->GetTickCount();
    if (tickCount < 0) tickCount = 1;
    if (fieldMenuTask->step_8_ == 0) {
        unsigned char* subScreenDisplay = (unsigned char*)gameResources->unknown_ptr_36d0;
        ShowPartyMemberPanels_02027288(subScreenDisplay, -1);
        SetPartyMemberPanelFlags_0202738c(subScreenDisplay, 1, 2, -1);
        ReleaseFileTablesForSpace_020a0cc4(Enum_ov017_021a5600_179632);
        void* block = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, Enum_ov017_021a5600_173456);
        if (!block) {
            LoadFileTables_020a0c0c();
            fieldMenuTask->isFinished_1_ = 1;
        } else {
            fieldMenuTask->allocator_c_.CreateTypeA(block, Enum_ov017_021a5600_173456);
            fieldMenuTask->allocator_c_.Reset();
            func_020a1df8(2);
            PushSubOverlay_020a1ef0(1);
            gFieldMenu_ov017_021d83ac = (char*)fieldMenuTask->allocator_c_.Allocate(Enum_ov017_021a5600_9552);
            InitFieldMenu_ov002_0215505c(gFieldMenu_ov017_021d83ac);
            SetFieldMenuItemHandoverFlags_ov002_021556ec(gFieldMenu_ov017_021d83ac, fieldMenuTask->isItemHandover_20_, fieldMenuTask->isChosenItemRemoved_21_);
            AllocateFieldMenuBuffers_ov002_02154d40(gFieldMenu_ov017_021d83ac, &fieldMenuTask->allocator_c_);
            Struct_ov017_021a5600 savedCursors = fieldMenuTask->savedCursors_24_;
            char* menu = gFieldMenu_ov017_021d83ac;
            *reinterpret_cast<unsigned char*>(menu + Enum_ov017_021a5600_9532) = savedCursors.isSaved_0_;
            *reinterpret_cast<int*>(menu + Enum_ov017_021a5600_9532 + 4) = savedCursors.mainCursorIndex_4_;
            *reinterpret_cast<int*>(menu + Enum_ov017_021a5600_9532 + 8) = savedCursors.miscCursorIndex_8_;
            ++fieldMenuTask->step_8_;
        }
    } else if (fieldMenuTask->step_8_ == 1) {
        if (UpdateFieldMenu_ov002_02155960(gFieldMenu_ov017_021d83ac, tickCount)) ++fieldMenuTask->step_8_;
    } else if (fieldMenuTask->step_8_ == 2) {
        DestroyFieldMenu_ov002_021556fc(gFieldMenu_ov017_021d83ac);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(fontLoader);
        CancelFontLoad_02094ab0(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 5000, 0x6f, 1, 1);
        ++fieldMenuTask->step_8_;
    } else if (fieldMenuTask->step_8_ == 3) {
        unsigned int savedLayerBits = *reinterpret_cast<unsigned int*>(gFieldMenu_ov017_021d83ac + Enum_ov017_021a5600_76);
        REG_DISPCNT = (savedLayerBits << 8) | (REG_DISPCNT & ~0x1f00);
        gFieldMenu_ov017_021d83ac = 0;
        FreeFieldMenuTaskMemory_ov017_021a55b0(fieldMenuTask);
        int isReturningToField = 1;
        Queue_02038598_5* queue = (Queue_02038598_5*)gameResources->unknown_ptr_array_36fc[0];
        if (queue && (IsTypeInQueue_02046b60(queue, 2) || IsTypeInQueue_02046b60(queue, 47))) isReturningToField = 0;
        if (isReturningToField) {
            ClearCameraFlags_020a28b0(camera, 3);
            ClearFlags04(gameResources, 0xc0);
            EnablePlayerControl_020397c0(currentLeader);
        }
        RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 0, 1);
        func_0202ac74();
        LoadFileTables_020a0c0c();
        if (!func_02046708(globalFlags, 0x100000)) {
            unsigned char* subScreenDisplay = (unsigned char*)gameResources->unknown_ptr_36d0;
            SetPartyMemberPanelFlags_0202738c(subScreenDisplay, 0, 2, -1);
            HidePartyMemberPanels_02027304(subScreenDisplay, -1);
        }
        RequestGuestReloadCheck_ov017_021a01bc((unsigned char*)gameResources);
        EnablePlayerControl_020397c0(currentLeader);
        ApplyPlayerControlRequest_02039830(currentLeader);
        fieldMenuTask->isFinished_1_ = 1;
        func_ov017_021a5974((char*)fieldMenuTask);
    }
}
