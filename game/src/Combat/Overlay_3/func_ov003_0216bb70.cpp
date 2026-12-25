#include <globaldefs.h>
#if defined(jpn)
#define REGION_LAYOUT(j,u) j
#else
#define REGION_LAYOUT(j,u) u
#endif
#include <GameState/GameState.h>
#include <Memory/SafeAllocator.h>
#include <NitroSDK/Graphics.h>
#include <NitroSDK/Memory.h>
#include <std_library_functions.h>

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct Struct_ov000_0217636c_2 {
    char unknown_0_[REGION_LAYOUT(0x28, 0x5c)];
    void* pTextBuffer_5c_;
    char unknown_60_[REGION_LAYOUT(0x868, 0x998) - REGION_LAYOUT(0x2c, 0x60)];
    int isOpen_998_;
};

struct Struct_02000c9c_87;

struct Struct_ov003_0216bb70 {
    int unknown_0_;
    short state_4_;
    short step_6_;
    short fontLoadStep_8_;
    short entryMode_a_;
    char unknown_c_[0x14 - 0xc];
    char inn_14_[REGION_LAYOUT(0x41c, 0x404) - 0x14];
    unsigned char isQuestersRest_404_;
    unsigned char isReturningToReception_405_;
    char unknown_406_[REGION_LAYOUT(0x1164, 0x12d4) - REGION_LAYOUT(0x41e, 0x406)];
    SafeAllocator serviceAllocator_12d4_;
    char unknown_12e8_[REGION_LAYOUT(0x127c, 0x13ec) - REGION_LAYOUT(0x1178, 0x12e8)];
    unsigned char flags_13ec_;
};

extern "C" Struct_ov000_0217636c_2* GetMessageWindow_020421a0();
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern AllocatorUnion gMainHeap_02114e20;

extern "C" void ResetInn_ov003_0215c650(void* inn);
extern "C" void CreateInnAllocators_ov003_0215c568(void* inn, SafeAllocator* allocator);
extern "C" int UpdateInn_ov003_0215c924(void* inn, unsigned int ticks);
extern "C" void CloseInn_ov003_0215c800(void* inn);
#if defined(jpn)
extern "C" void func_ov003_0216d8d4(Struct_ov003_0216bb70* arg0, int arg1);
#else
extern "C" void func_ov003_0216d8d4(Struct_ov003_0216bb70* arg0, int arg1, int arg2, int arg3, int arg4);
#endif

// USA: UpdateInnReceptionStay_ov003_0216bb70
extern "C" ARM void UpdateInnReceptionStay_ov003_0216bb70(Struct_ov003_0216bb70* reception)
{
    GameState* gameState = GameState::GetInstance();

    if (reception->step_6_ == 0) {
        memset(GetMessageWindow_020421a0()->pTextBuffer_5c_, 0, REGION_LAYOUT(0x800, 0x960));
        void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x10000);
        VectorizedMemset(bufferStart, 0, 0x10000);
        reception->serviceAllocator_12d4_.CreateTypeA(bufferStart, 0x10000);
        reception->serviceAllocator_12d4_.Reset();
        ResetInn_ov003_0215c650(reception->inn_14_);
        CreateInnAllocators_ov003_0215c568(reception->inn_14_, &reception->serviceAllocator_12d4_);
        reception->isQuestersRest_404_ = 1;
        reception->step_6_ = 1;
    }
    if (reception->step_6_ == 1) {
        if (UpdateInn_ov003_0215c924(reception->inn_14_, gameState->GetTickCount())) {
            reception->step_6_ = 2;
        }
    }
    if (reception->step_6_ == 2) {
        unsigned char isReturningToReception = reception->isReturningToReception_405_;
        CloseInn_ov003_0215c800(reception->inn_14_);
        SignedAllocatorHeader* allocatorBlock = reception->serviceAllocator_12d4_.GetSignedAllocator();
        if (allocatorBlock != NULL) {
            reception->serviceAllocator_12d4_.Destroy();
            func_02012da4(&gMainHeap_02114e20, allocatorBlock);
        }
        if (isReturningToReception == 0) {
            reception->state_4_ = 7;
            reception->step_6_ = 0;
            return;
        }
        DISPCNT = (DISPCNT & ~0x1f00) | 0x1700;
        reception->entryMode_a_ = 3;
        GetMessageWindow_020421a0()->isOpen_998_ = 1;
#if defined(jpn)
        func_ov003_0216d8d4(reception, 0x29);
#else
        func_ov003_0216d8d4(reception, 0x29, -1, -1, -1);
#endif
        reception->state_4_ = 1;
        reception->step_6_ = 0;
        reception->fontLoadStep_8_ = 0;
        reception->flags_13ec_ |= 1;
    }
}
