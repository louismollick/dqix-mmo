#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void SendNPCCompanion_ov017_021ce400(unsigned char npcCompanionKind, unsigned short zoneId);

// USA: func_ov017_021ce4e0
extern "C" ARM void func_ov017_021ce4e0(void) {
    if (IsLocalWirelessGuest_0202c540(func_0202ae18())) return;
    GameState* var0 = GameState::GetInstance();
    unsigned char* var1 = (unsigned char*)GetParty_02010828(var0);
    if (var1[0xf7d] == 0) return;
    unsigned short* var2 = (unsigned short*)GetZone3D_02012fe4();
    SendNPCCompanion_ov017_021ce400(var1[0xf7d], *var2);
}
