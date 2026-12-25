#if defined(jpn)
#define R(j,u) (j)
#define data_ov009_0218ab9c data_ov009_0218bb04
#define func_ov009_02188604 func_ov009_021893c4
#else
#define R(j,u) (u)
#endif
#if defined(jpn)
extern "C" int func_ov009_02185c58(void*);
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"

struct TextWindowManager_0205d81c;
struct Struct_ov009_02184a18;

struct Struct_ov006_02158478 {
    char unknown_0_[0xc5];
    unsigned char unknown_c5_;
};

struct Struct_ov009_02184a18_2 {
    char unknown_0_[4];
    int unknown_4_[0x14];
    int unknown_54_[0x10];
    unsigned char unknown_94_[4];
};

struct Struct_02081870_2 {
    Struct_ov009_02184a18_2 unknown_0_;
    char unknown_98_[0xbc - 0x98];
};

extern "C" void UpdateFollowCamera_020a20d8(void* camera);
extern "C" Struct_ov006_02158478* GetCursorTextWindow_0205d8c4(TextWindowManager_0205d81c* windowManager);
extern "C" int IsTextWindowReady_0204c7cc(unsigned char* textWindow);
extern "C" void SetMenuCursorTouchedIndex_0205bc24(void* cursor, int index);
extern "C" int UpdateTextWindowManager_0205d0e0(Struct_02081870_2* windowManager, unsigned int ticks);
extern "C" void UpdateCharacterModelLoad_ov023_021e5020(void* characterModel);
extern "C" void func_ov009_02188604(void* arg0, unsigned int arg1);
extern "C" void ShowNextCompanionModel_ov009_02188454(void* menu);
extern "C" void func_ov009_021885b8(Struct_ov009_02184a18* arg0);
extern "C" void func_ov009_02184d70(void* arg0);

struct Struct_ov009_021842a0_2 {
    char unknown_0_[R(0x1bc, 0x1f8)];
    Struct_02081870_2 unknown_1f8_[2];
    char unknown_370_[0x7f8 - 0x370];
    void* pShownModel_7f8_;
    void* unknown_7fc_;
    char unknown_800_[0x878 - 0x800];
    Object3D wingsModel_878_;
    char camera_924_[0x2c8];
    char unknown_bec_[0xc58 - 0xbec];
    signed char step_c58_;
    unsigned char unknown_c59_;
    char unknown_c5a_[0xcd8 - 0xc5a];
    Object3D effectModel_cd8_;
    unsigned char unknown_d84_;
    unsigned char unknown_d85_;
    char unknown_d86_[0xd9c - 0xd86];
    unsigned int flags_d9c_;

    void inline_ov009_021842a0();
};

typedef void (Struct_ov009_021842a0_2::*Type_02000c9c_2)();

struct Struct_ov008_0218b340 {
    Type_02000c9c_2 unknown_0_[13];
};

extern const Struct_ov008_0218b340 data_ov009_0218ab9c;
extern const Type_02000c9c_2 gNullMemberFunctionPointer_020e6d5c;

// USA: func_ov009_02184a18
extern "C" ARM int func_ov009_02184a18(Struct_ov009_021842a0_2* arg0)
{
    unsigned int var0 = GameState::GetInstance()->GetTickCount();
    if (var0 == 0)
        var0 = 1;
    if (arg0->step_c58_ != 0)
        UpdateFollowCamera_020a20d8(arg0->camera_924_);
    if (arg0->step_c58_ == 9 && arg0->unknown_c59_ == 2)
    {
        Struct_ov006_02158478* var1 = GetCursorTextWindow_0205d8c4((TextWindowManager_0205d81c*)&arg0->unknown_1f8_[1]);
        if (var1 != NULL && IsTextWindowReady_0204c7cc((unsigned char*)var1) != 0 && !(var1->unknown_c5_ & 2))
            SetMenuCursorTouchedIndex_0205bc24(&arg0->unknown_1f8_[1].unknown_0_.unknown_4_, -1);
    }
    UpdateTextWindowManager_0205d0e0(&arg0->unknown_1f8_[0], var0);
    arg0->unknown_d85_ = UpdateTextWindowManager_0205d0e0(&arg0->unknown_1f8_[1], var0);
    if (arg0->flags_d9c_ & 0x200)
    {
        arg0->wingsModel_878_.AdvanceEffects();
        arg0->effectModel_cd8_.AdvanceEffects();
    }
    if (arg0->pShownModel_7f8_ != NULL)
        UpdateCharacterModelLoad_ov023_021e5020(arg0->pShownModel_7f8_);
    if (arg0->unknown_7fc_ != NULL)
        UpdateCharacterModelLoad_ov023_021e5020(arg0->unknown_7fc_);
    func_ov009_02188604(arg0, var0);
    ShowNextCompanionModel_ov009_02188454(arg0);
    func_ov009_021885b8((Struct_ov009_02184a18*)arg0);

    Struct_ov008_0218b340 var2 = data_ov009_0218ab9c;
    var2.unknown_0_[12] = gNullMemberFunctionPointer_020e6d5c;
    if (var2.unknown_0_[arg0->step_c58_] == 0)
        return 0;
    (arg0->*var2.unknown_0_[arg0->step_c58_])();
    func_ov009_02184d70(arg0);
#if defined(jpn)
    func_ov009_02185c58((char*)arg0 + 0xdc);
#endif
    return arg0->step_c58_ == 12;
}
