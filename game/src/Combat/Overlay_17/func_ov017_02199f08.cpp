#include <globaldefs.h>

#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Graphics/BGLayer.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" void CloseGestureMenu_ov017_02199e98(void* gameResources);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" int GetGestureDirection_02039750(void* object);
extern "C" int IsInPitfall_0203402c(struct Struct_0203402c* gameObject);
extern "C" unsigned char IsControllable_02039820(void* object);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" void* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void UnloadPutMapAwayButton_ov017_021a5bac(unsigned char* gameResources);
extern "C" void ResetGestureMenu_ov017_021996fc(unsigned char* gameResources);
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" void UpdateGestureMenuLoad_ov017_021999fc(unsigned char* gameResources);

struct Struct_ov017_02199684 { unsigned char unknown_0_[0x14]; int unknown_14_; unsigned char unknown_18_[0x20 - 0x18]; };
extern "C" void func_ov017_02199684(Struct_ov017_02199684* arg0, int arg1, int arg2);
extern "C" void func_ov017_021996bc(Struct_ov017_02199684* arg0, int arg1);

struct BGLayer_0204bc74;
struct BGLayer_02020cb8_2;

struct Struct_ov017_02199780 {
    unsigned short priority_0_0_ : 2;
    unsigned short characterBase_0_2_ : 4;
    unsigned short unknown_0_6_ : 1;
    unsigned short colorMode_0_7_ : 1;
    unsigned short screenBase_1_0_ : 5;
    unsigned short extPaletteSlot_1_5_ : 1;
    unsigned short screenSize_1_6_ : 2;
};

// USA: UpdateGestureMenu_ov017_02199f08
extern "C" ARM void UpdateGestureMenu_ov017_02199f08(unsigned char* gameResources) {
#if defined(jpn)
    enum {Enum_ov017_02199f08_16512 = 0x3e60, Enum_ov017_02199f08_15956 = 0x3e54, Enum_ov017_02199f08_15960 = 0x3e58, Enum_ov017_02199f08_180 = 0x294, Enum_ov017_02199f08_15360 = 0x3800, Enum_ov017_02199f08_2704 = 0xa90, Enum_ov017_02199f08_1788 = 0x4ec, Enum_ov017_02199f08_396 = 0x180, Enum_ov017_02199f08_3240 = 0xa88, Enum_ov017_02199f08_3244 = 0xa8c};
#else
    enum {Enum_ov017_02199f08_16512 = 0x4080, Enum_ov017_02199f08_16500 = 0x4074, Enum_ov017_02199f08_16504 = 0x4078, Enum_ov017_02199f08_180 = 0xb4, Enum_ov017_02199f08_15360 = 0x3c00, Enum_ov017_02199f08_3248 = 0xcb0, Enum_ov017_02199f08_1788 = 0x6fc, Enum_ov017_02199f08_396 = 0x18c, Enum_ov017_02199f08_3240 = 0xca8, Enum_ov017_02199f08_3244 = 0xcac};
#endif

    struct QueueNode_02015438;
    if (IsQueueEmpty_02046b08((void**)*(struct QueueNode_02015438***)(gameResources + 0x3000 + Enum_ov017_02199f08_1788)) == 0) {
        CloseGestureMenu_ov017_02199e98(gameResources);
        return;
    }

    GameState* gameState = GameState::GetInstance();
    gameState->GetProtagonist();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    unsigned char* party = (unsigned char*)GetParty_02010828(gameState);
    int gestureDirection = GetGestureDirection_02039750(currentLeader);

    if (gestureDirection == -1) {
        if (IsInPitfall_0203402c((Struct_0203402c*)currentLeader) == 0 &&
            *(int*)(gameResources + Enum_ov017_02199f08_16512) == 0) {
            if (g_keyManager.TestKeysPressed(2) &&
                IsControllable_02039820(currentLeader) &&
                (*(int*)((char*)currentLeader + Enum_ov017_02199f08_396) & 1) == 0 &&
                IsPerformingGesture_020535c8((signed char*)currentLeader) == 0 &&
                *(short*)((char*)currentLeader + 0xac) == 0) {
                DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
                *(unsigned short*)((char*)currentLeader + 0xb2) = 0;
                SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 0x400);
                UnloadPutMapAwayButton_ov017_021a5bac(gameResources);

                volatile unsigned short* bgControl = (volatile unsigned short*)0x400000a;
                volatile short bg1ControlCopy, bg2ControlCopy;
                {
                    unsigned short bg1Control = bgControl[0];
                    *(volatile unsigned short*)(*(Struct_ov017_02199780**)(gameResources + 0x3000 + Enum_ov017_02199f08_3240)) = bg1Control;
                    bg1ControlCopy = bg1Control;
                    bg1ControlCopy;
                }
                {
                    unsigned short bg2Control = bgControl[1];
                    bg2ControlCopy = bg2Control;
                    bg2ControlCopy;
                    *(volatile unsigned short*)(*(Struct_ov017_02199780**)(gameResources + 0x3000 + Enum_ov017_02199f08_3244)) = bg2Control;
                    bg2ControlCopy;
                }
                ResetGestureMenu_ov017_021996fc(gameResources);
                *(int*)(gameResources + Enum_ov017_02199f08_16512) = 1;
            }
            return;
        }
    }

    if (g_keyManager.TestKeysReleased(2) != 0 ||
        *(short*)((char*)currentLeader + 0xac) != 0 ||
        IsInPitfall_0203402c((Struct_0203402c*)currentLeader) != 0) {
        CloseGestureMenu_ov017_02199e98(gameResources);
        return;
    }

    if (gestureDirection != -1) {
        int i = 0;
        while (i < *(unsigned char*)(party + 0xf7c)) {
            unsigned char* partyEntry = party + i;
            GameObject* partyMember = gameState->GetPartyMemberByIndex(partyEntry[0xf78]);
            *(unsigned short*)((char*)partyMember + 0xac) = 0;
            i++;
        }
    }

    if (func_02046708((GlobalFlags_02012de8*)func_020d6c00(), 4) != 0) {
        CloseGestureMenu_ov017_02199e98(gameResources);
        return;
    }

    UpdateGestureMenuLoad_ov017_021999fc(gameResources);

    Struct_ov017_02199684* bgLayer;
    int i;
    if (g_keyManager.TestKeysHeld(2) != 0 && gestureDirection != -1) {
        func_ov017_02199684((Struct_ov017_02199684*)(gameResources + Enum_ov017_02199f08_180 + Enum_ov017_02199f08_15360), 2, 0x800);
        for (i = 0; i < 2; i++) {
            bgLayer = (Struct_ov017_02199684*)(gameResources + Enum_ov017_02199f08_180 + Enum_ov017_02199f08_15360) + i;
            ((BGLayer*)((BGLayer_0204bc74*)bgLayer))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        }
        func_ov017_021996bc((Struct_ov017_02199684*)(gameResources + Enum_ov017_02199f08_180 + Enum_ov017_02199f08_15360), 2);
    }
}
