#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202b2f0 func_0202aea0
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" void* func_0202ae24(void);
extern "C" void* GetWirelessLockTable_020e2ff8(void);
extern "C" void* GetJoinLock_020e3580(void);
extern "C" int StartLocalWireless_0202b000(void* wireless);
extern "C" void EndLocalWirelessSession_ov017_021c37a4(void);
extern "C" void func_0202c778(unsigned char* arg0);
extern "C" int func_0202b7ec(void* arg0);
extern "C" void ResetLocalWirelessPacketQueue_0205e22c(void* packetQueue);
struct Struct_020e3004;
extern "C" void func_020e3004(struct Struct_020e3004* arg0);
struct Struct_020e358c;
extern "C" void func_020e358c(struct Struct_020e358c* arg0);
extern "C" void ClearJoinRecord_ov017_02195748(unsigned char* gameResources);
extern "C" int func_02053c6c(unsigned char* arg0);
extern "C" void SetLocalWirelessPlayerName_0202c360(void* wireless, int name);
extern "C" void func_0202b2f0(void* arg0);
extern "C" void func_0202b828(unsigned char* arg0);
extern "C" void func_020d84dc(void);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(int, int, int, int, int);
extern "C" void RebuildPartyOrders_ov017_02191234(int gameResources);
extern "C" void UpdateLocalWirelessPlayerCount_0202c288(void* wireless);
extern "C" ARM void func_ov017_021972cc(char* arg0);
extern "C" void func_ov017_02195520(void* arg0);

// USA: StartLocalWirelessHosting_ov017_021c35ac
extern "C" ARM void StartLocalWirelessHosting_ov017_021c35ac(void) {
    GameState* gameState = GameState::GetInstance();
    int gameResources = ((int)GetGameResources());
    void* wireless = func_0202ae18();
    void* packetQueue = func_0202ae24();
    void* lockTable = GetWirelessLockTable_020e2ff8();
    void* joinLock = GetJoinLock_020e3580();

    if (StartLocalWireless_0202b000(wireless) != 0) {
        EndLocalWirelessSession_ov017_021c37a4();
        return;
    }

#if defined(jpn)

#else
    func_0202c778((unsigned char*)wireless);
#endif

    func_0202b7ec(wireless);
    ResetLocalWirelessPacketQueue_0205e22c(packetQueue);
    func_020e3004((struct Struct_020e3004*)lockTable);
    func_020e358c((struct Struct_020e358c*)joinLock);
    ClearJoinRecord_ov017_02195748((unsigned char*)gameResources);

    GameObject* protagonist = gameState->GetProtagonist();
    func_02053c6c((unsigned char*)protagonist);
    int name = *(int*)((char*)protagonist + 0x134);
    SetLocalWirelessPlayerName_0202c360(wireless, name);
    func_0202b2f0(wireless);
    func_0202b828((unsigned char*)wireless);
    ClearFlags00((GameResources*)gameResources, 2);
    func_020d84dc();
    RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
    RebuildPartyOrders_ov017_02191234(gameResources);
    UpdateLocalWirelessPlayerCount_0202c288(wireless);
    func_ov017_021972cc((char*)gameResources);
    func_ov017_02195520((void*)gameResources);
}
