#include <globaldefs.h>
#include "Resource/GameResources.h"

extern "C" void* GetCombatantSlots_ov000_02163524(void* battleScene);
extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void AimBattleCameraAtObjects_ov000_0216dbf0(void* camera, int objectIndices, int objectCount, int isHighView);
extern "C" void SetObjectsVisibleBySelector_ov000_021626a0(void* battleScene, int selector, int isVisible);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" void* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
struct Struct_ov025_021d8a40;
extern "C" void func_ov025_021d8a40(void* arg0, struct Struct_ov025_021d8a40* arg1);
extern "C" void AdvanceToNextBattleAction_ov025_021def30(unsigned char* battleScene);

struct Struct_ov025_021dbe10 {
    int unknown_0_;
    unsigned short stateTimer_4_;
    unsigned short reflectTimer_6_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
};
extern "C" struct Struct_ov025_021dbe10 _ZZ21inline_ov025_021dcf14vE1s;

// USA: func_ov025_021dc880
extern "C" ARM void func_ov025_021dc880(unsigned char* arg0) {
    GetGameResources();
    GetCombatantSlots_ov000_02163524(arg0);
    void* var0 = GetMessageWindow_020421a0();

    if (_ZZ21inline_ov025_021dcf14vE1s.unknown_8_ == 0) {
#if defined(jpn)
        AimBattleCameraAtObjects_ov000_0216dbf0(arg0 + 0xb94, 0, 0, 0);
#else
        AimBattleCameraAtObjects_ov000_0216dbf0(arg0 + 0xc18, 0, 0, 0);
#endif
        SetObjectsVisibleBySelector_ov000_021626a0(arg0, 4, 1);
        CloseMessageWindow_02043124(var0);
        _ZZ21inline_ov025_021dcf14vE1s.unknown_8_ = 1;
    }

    if (_ZZ21inline_ov025_021dcf14vE1s.unknown_8_ != 1) {
        return;
    }

    if (++_ZZ21inline_ov025_021dcf14vE1s.unknown_10_ == 15) {
        func_ov025_021d8a40(arg0, (struct Struct_ov025_021d8a40*)GetCurrentBattleAction_ov000_02160f20(arg0));
    }
    if (_ZZ21inline_ov025_021dcf14vE1s.unknown_10_ == 60) {
        AdvanceToNextBattleAction_ov025_021def30(arg0);
    }
}
