
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct YesNoWindow_020e28dc;
struct YesNoWindow_020e25e8;
struct GlobalFlags_02012de8;
struct GlobalFlags_02038598_4;

extern "C" int GetResources_0200fb8c(int *);
extern "C" char *GetMessageWindow_020421a0();
extern "C" void ResetMessageWindow_02043204(char *);
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc *);
extern "C" void CloseYesNoWindow_020e25e8(struct YesNoWindow_020e25e8 *);
void SetSubBrightness(GameResources *, int, int);
int IsSubBrightnessTransitionActive(GameResources *);
extern "C" void CloseItemInfoPanel_ov023_021dca88(char *);
extern "C" void RestartMapDisplay_020dc2d0(int);
extern "C" void ClosePlayerInfoPanel_ov023_021e7340(char *);
extern "C" void RequestAccoladeDisplayClose_ov023_021eb414(char *);
extern "C" void DestroyAccoladeDisplay_ov023_021eb26c(char *);
extern "C" void DestroySkillEntriesPanel_ov013_02186fa0(char *);
extern "C" void DestroySkillPointAllocationWindows_ov013_021846a0(char *);
extern "C" void *func_020d6c00();
extern "C" int func_02046708(struct GlobalFlags_02012de8 *, unsigned int);
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4 *, unsigned int);
extern "C" void PopSubOverlay_020a1f4c(int);

#define S32(o) (*(int *) (arg0 + (o)))

#if defined(jpn)
enum { Enum_ov002_0216c654_0 = -0x138, Enum_ov002_0216c654_0_2 = -0x13c, Enum_ov002_0216c654_0_3 = -0x1d0, Enum_ov002_0216c654_0_4 = -0x1cc, Enum_ov002_0216c654_0_5 = -0x18,
       Enum_ov002_0216c654_0_6 = -0x9c, Enum_ov002_0216c654_0_7 = -0x150, Enum_ov002_0216c654_43 = 0x2e };
#else
enum { Enum_ov002_0216c654_0 = 0, Enum_ov002_0216c654_0_2 = 0, Enum_ov002_0216c654_0_3 = 0, Enum_ov002_0216c654_0_4 = 0, Enum_ov002_0216c654_0_5 = 0, Enum_ov002_0216c654_0_6 = 0,
       Enum_ov002_0216c654_0_7 = 0, Enum_ov002_0216c654_43 = 0x2b };
#endif

// USA: func_ov002_0216c654
extern "C" ARM void func_ov002_0216c654(char *arg0) {
    GameResources *var0 = (GameResources *) GetResources_0200fb8c((int *) GameState::GetInstance());
    int var1          = S32(0x1bc0 + Enum_ov002_0216c654_0);
    if (var1 == 0) {
        ResetMessageWindow_02043204(GetMessageWindow_020421a0());
        if (S32(4) != 0 && IsYesNoWindowOpen_020e28dc((struct YesNoWindow_020e28dc *) S32(4))) {
            CloseYesNoWindow_020e25e8((struct YesNoWindow_020e25e8 *) S32(4));
        }
        *(short *) (arg0 + 0x1c14 + Enum_ov002_0216c654_0) = 0;
        if ((S32(0x247c + Enum_ov002_0216c654_0_3) & 1) || *(unsigned char *) (arg0 + 0x1cc3 + Enum_ov002_0216c654_0_2) != 0 || *(unsigned char *) (arg0 + 0x2472 + Enum_ov002_0216c654_0_3) != 0) {
            SetSubBrightness(var0, -16, 0);
        }
        S32(0x1bc0 + Enum_ov002_0216c654_0) = 1;
    } else if (var1 == 1) {
        if (S32(0x247c + Enum_ov002_0216c654_0_3) & 1) {
            CloseItemInfoPanel_ov023_021dca88(arg0 + 0x50 + Enum_ov002_0216c654_0_5);
        }
        if (*(unsigned char *) (arg0 + 0x1cc3 + Enum_ov002_0216c654_0_2) != 0 || *(unsigned char *) (arg0 + 0x2472 + Enum_ov002_0216c654_0_3) != 0 ||
            *(unsigned char *) (arg0 + 0x2456 + Enum_ov002_0216c654_0_4) != 0)
        {
            SetSubBrightness(var0, -16, 0);
            if (*(unsigned char *) (arg0 + 0x1cc3 + Enum_ov002_0216c654_0_2) != 0) S32(0x1bc0 + Enum_ov002_0216c654_0) = 2;
            if (*(unsigned char *) (arg0 + 0x2472 + Enum_ov002_0216c654_0_3) != 0) S32(0x1bc0 + Enum_ov002_0216c654_0) = 3;
            if (*(unsigned char *) (arg0 + 0x2456 + Enum_ov002_0216c654_0_4) != 0) S32(0x1bc0 + Enum_ov002_0216c654_0) = 6;
        } else {
            S32(0x1bc0 + Enum_ov002_0216c654_0) = 7;
        }
    } else if (var1 == 2) {
        if (IsSubBrightnessTransitionActive(var0)) return;
        RestartMapDisplay_020dc2d0(0);
        ClosePlayerInfoPanel_ov023_021e7340(arg0 + 0xb4 + 0x800 + Enum_ov002_0216c654_0_6);
        *(unsigned char *) (arg0 + 0x1cc3 + Enum_ov002_0216c654_0_2) = 0;
        S32(0x1bc0 + Enum_ov002_0216c654_0)                        = 7;
    } else if (var1 == 3) {
        if (IsSubBrightnessTransitionActive(var0)) return;
        S32(0x1bc0 + Enum_ov002_0216c654_0) = 5;
        if (S32(0x2468 + Enum_ov002_0216c654_0_3) == 0) return;
        RequestAccoladeDisplayClose_ov023_021eb414((char *) S32(0x2468 + Enum_ov002_0216c654_0_3));
        S32(0x1bc0 + Enum_ov002_0216c654_0) = 4;
    } else if (var1 == 4) {
        if (*(unsigned short *) (S32(0x2468 + Enum_ov002_0216c654_0_3) + 0x400 + 0x38) & 4) {
            S32(0x1bc0 + Enum_ov002_0216c654_0) = 5;
        }
    } else if (var1 == 5) {
        if (S32(0x2468 + Enum_ov002_0216c654_0_3) != 0) {
            DestroyAccoladeDisplay_ov023_021eb26c((char *) S32(0x2468 + Enum_ov002_0216c654_0_3));
            ((SafeAllocator *) (arg0 + 0x28 + 0x800 + Enum_ov002_0216c654_0_6))->Reset();
            ((SafeAllocator *) (arg0 + 0x64 + 0x800 + Enum_ov002_0216c654_0_6))->Reset();
            S32(0x2468 + Enum_ov002_0216c654_0_3) = 0;
            S32(0x246c + Enum_ov002_0216c654_0_3) = 0;
        }
        *(unsigned char *) (arg0 + 0x2470 + Enum_ov002_0216c654_0_3) = 0;
        *(unsigned char *) (arg0 + 0x2471 + Enum_ov002_0216c654_0_3) = 0;
        S32(0x1bc0 + Enum_ov002_0216c654_0)                        = 7;
    } else if (var1 == 6) {
        if (IsSubBrightnessTransitionActive(var0)) return;
        DestroySkillEntriesPanel_ov013_02186fa0(arg0 + 0x104 + 0x1c00 + Enum_ov002_0216c654_0_2);
        ((SafeAllocator *) (arg0 + 0x850 + Enum_ov002_0216c654_0_6))->Reset();
        DestroySkillPointAllocationWindows_ov013_021846a0(arg0 + 0xd70 + 0x1000 + Enum_ov002_0216c654_0_7);
        S32(0x1bc0 + Enum_ov002_0216c654_0) = 7;
    } else if (var1 == 7) {
        void *var2 = func_020d6c00();
        if (func_02046708((struct GlobalFlags_02012de8 *) var2, 1) ||
            !IsSubBrightnessTransitionActive(var0))
        {
            ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4 *) var2, 1);
            RestartMapDisplay_020dc2d0(0);
        }
        if (*(unsigned char *) (arg0 + 0x1c33 + Enum_ov002_0216c654_0) != 0) {
            PopSubOverlay_020a1f4c(1);
            *(unsigned char *) (arg0 + 0x1c33 + Enum_ov002_0216c654_0) = 0;
        }
        S32(0x1bb8 + Enum_ov002_0216c654_0) = Enum_ov002_0216c654_43;
        S32(0x1bc0 + Enum_ov002_0216c654_0) = 0;
    }
}
