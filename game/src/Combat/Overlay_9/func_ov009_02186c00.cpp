#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"


extern "C" void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetStepCursorLayout_ov009_02188d9c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0* menu, int index);
extern "C" void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex);
extern "C" int func_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0* arg0);
#if defined(jpn)
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char*, int);
#else
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);
#endif
extern "C" void EaseCameraEyeTo_0202ee38(char* camera, int destination, int stepDivisor);
extern "C" void EaseCameraTargetTo_0202ee58(char* camera, int destination, int stepDivisor);

#if defined(jpn)
#define data_ov009_0218a9f8 data_ov009_0218b9d4
#endif
extern const Vector3fix data_ov009_0218a9f8;
#if defined(jpn)
#define data_ov009_0218aa04 data_ov009_0218b9e0
#endif
extern const Vector3fix data_ov009_0218aa04;
#if defined(jpn)
#define data_ov009_0218aa10 data_ov009_0218b9ec
#endif
extern const Vector3fix data_ov009_0218aa10;
#if defined(jpn)
#define data_ov009_0218aa1c data_ov009_0218b9f8
#endif
extern const Vector3fix data_ov009_0218aa1c;

// USA: func_ov009_02186c00
extern "C" ARM void func_ov009_02186c00(CompanionCreationMenu_ov009_021842a0* arg0)
{
    if (arg0->subStep_c59_ == 0)
    {
        ConfigureStepCursor_ov009_02188c2c(arg0);
        SetStepCursorLayout_ov009_02188d9c(arg0);
        SetCursorRectToItem_ov009_02188e70(arg0, arg0->eyeColors_da8_[arg0->gender_da3_]);
        Vector3fix var0 = data_ov009_0218a9f8;
        Vector3fix var1 = data_ov009_0218aa04;
        EaseCameraEyeTo_0202ee38((char*)arg0->camera_924_, (int)&var0, 0x1e000);
        EaseCameraTargetTo_0202ee58((char*)arg0->camera_924_, (int)&var1, 0x1e000);
        arg0->targetFacing_804_ = 0x1eb;
        arg0->flags_d9c_ = (arg0->flags_d9c_ | 8) & ~1;
        arg0->subStep_c59_++;
    }
    else if (arg0->subStep_c59_ == 1)
    {
        if (arg0->flags_d9c_ & 0x80)
            return;
        ApplyCompanionCreationPick_ov009_02188944(arg0, arg0->eyeColors_da8_[arg0->gender_da3_]);
        arg0->subStep_c59_++;
    }
    else if (arg0->subStep_c59_ == 2)
    {
        if (!(arg0->flags_d9c_ & 1) && !(arg0->flags_d9c_ & 8))
            arg0->flags_d9c_ |= 1;
        int var2 = func_ov009_02188ee8(arg0);
        int var3 = 0;
        if (var2 == -2)
        {
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 8);
            var3 = 1;
        }
        else if (var2 == -3)
        {
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 6);
            var3 = 1;
        }
        else if (var2 >= 101 && var2 <= 108)
        {
            int var4 = var2 - 100;
            if (var4 <= arg0->furthestSteps_da0_[arg0->gender_da3_] && var4 != arg0->step_c58_)
            {
                SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, (unsigned char)var4);
                var3 = 1;
            }
        }
        if (var3)
        {
            Vector3fix var5 = data_ov009_0218aa10;
            Vector3fix var6 = data_ov009_0218aa1c;
            EaseCameraEyeTo_0202ee38((char*)arg0->camera_924_, (int)&var5, 0x1e000);
            EaseCameraTargetTo_0202ee58((char*)arg0->camera_924_, (int)&var6, 0x1e000);
        }
    }
}
