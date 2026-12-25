// USA: func_ov009_02184d70
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/CharacterCreationUI.h"
#include "Resource/StringList.h"


extern "C" ARM void func_ov009_02184d70(void* arg0) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    if (!(var0->flags_d9c_ & 0x80) || var0->loadState_d94_ == 2)
        return;
    BackgroundLoader* var1 = BackgroundLoader::GetInstance();
    unsigned char var2 = var0->loadState_d94_;
#if !defined(jpn)
    int var3 = var0->step_c58_;
#endif
    if (var2 == 0) {
#if defined(jpn)
        int var3 = var0->step_c58_;
#endif
        short var4 = var3;
        if ((var3 == 3) | ((var3 == 2) | (var3 == 5)))
            var4 = var0->gender_da3_ * 100 + var4;
#if defined(jpn)
        const char* var5 = (const char*)((int)((StringList*)(&var0->stringList_e0_))->GetString(var4));
        var0->loadTaskId_d90_ = var1->QueueLoadFile(var5, 0);
#else
        const char* var6 = (const char*)((int)((StringList*)(&var0->stringList_e0_))->GetString((short)(var4 + 50)));
        const char* var7 = (const char*)((int)((StringList*)(&var0->stringList_e0_))->GetString(var4));
        var0->loadTaskId_d90_ = var1->QueueLoadFileInGP2(var7, var6, 0);
#endif
        var0->loadState_d94_ = 1;
    } else if (var2 == 1) {
        if (var1->GetTaskStatus(var0->loadTaskId_d90_) != 0)
            var0->loadState_d94_ = 2;
    }
}
