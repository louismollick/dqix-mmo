#include <globaldefs.h>
#include "Resource/GameResources.h"

extern "C" void SetCombatantAppearanceFlags_ov017_02191aac(char* gameResources, int isSet, int combatantIndex, unsigned char flags);
extern "C" void SendFieldActionEffect_ov017_021ce014(int actorObjectIndex, unsigned short effectKind, unsigned short effectValue, unsigned short memberIndexOrBits);

// USA: func_02083c48
extern "C" ARM void func_02083c48(char* arg0, int arg1, int arg2) {
    arg0[0x56c] = 0;
    if (arg2) {
        short var0 = *(short*)(arg0 + 0x568);
        SetCombatantAppearanceFlags_ov017_02191aac((char*)GetGameResources(), 0, var0, 2);
    }
    if (arg1) {
        unsigned short var1 = *(unsigned short*)(arg0 + 0x568);
        SendFieldActionEffect_ov017_021ce014(0, 1, 0, var1);
    }
}
