#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202b2f0 func_0202aea0
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
enum { Enum_ov003_02171550_1840 = 0x62c };
enum { Enum_ov003_02171550_1836 = 0x628 };
enum { Enum_ov003_02171550_1828 = 0x618 };
enum { Enum_ov003_02171550_1820 = 0x61c };
#else
enum { Enum_ov003_02171550_1840 = 0x730 };
enum { Enum_ov003_02171550_1836 = 0x72c };
enum { Enum_ov003_02171550_1828 = 0x724 };
enum { Enum_ov003_02171550_1820 = 0x71c };
#endif

struct LocalWireless_0202b2f0;
struct Struct_ov003_02171550 {
    unsigned char state_0_;
    char unknown_1_[Enum_ov003_02171550_1840 - 1];
    unsigned char flags_730_;
};

extern "C" void* func_0202ae18(void);
extern "C" int StartLocalWireless_0202b000(void* wireless);
extern "C" void StopLocalWireless_0202b0f4(void* wireless);
extern "C" int func_0202b7ec(void* arg0);
extern "C" void SetLocalWirelessPlayerName_0202c360(void* wireless, int name);
extern "C" void func_0202b2f0(void* arg0);
extern "C" void func_0202c410(void* arg0);
extern "C" void func_0202b828(unsigned char* arg0);
extern "C" void RemoveLocalWirelessPlayer_0202c21c(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void SetLocalWirelessPlayerJoined_0202c1e8(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void UpdateLocalWirelessPlayerCount_0202c288(void* wireless);

// USA: StartTagModeHosting_ov003_02171550
extern "C" ARM void StartTagModeHosting_ov003_02171550(struct Struct_ov003_02171550* tagMode) {
    if (!(tagMode->flags_730_ & 1)) {
        tagMode->state_0_ = 8;
        return;
    }

    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    GameObject* protagonist = gameState->GetProtagonist();

    int startStatus = StartLocalWireless_0202b000(wireless);
    if (startStatus != 0) {
        if (startStatus == 3) return;
        StopLocalWireless_0202b0f4(wireless);
        tagMode->state_0_ = 0xa;
        return;
    }

    func_0202b7ec(wireless);
    SetLocalWirelessPlayerName_0202c360(wireless, *(int*)((char*)protagonist + 0x134));
    func_0202b2f0(wireless);
    func_0202c410(wireless);
    func_0202b828((unsigned char*)wireless);
    RemoveLocalWirelessPlayer_0202c21c((struct LocalWireless_0202b2f0*)wireless, 0xf);
    SetLocalWirelessPlayerJoined_0202c1e8((struct LocalWireless_0202b2f0*)wireless, 0);
    UpdateLocalWirelessPlayerCount_0202c288(wireless);

    *(int*)((char*)tagMode + 4) = (rand() % 4 + 2) * 500;

    *(int*)((char*)tagMode + Enum_ov003_02171550_1836) = 0;
    *(int*)((char*)tagMode + Enum_ov003_02171550_1828) = 0;
    *(int*)((char*)tagMode + Enum_ov003_02171550_1820) = 0;
#if !defined(jpn)
    *(int*)((char*)tagMode + 0x720) = 0;
#endif
    tagMode->state_0_ = 1;
}
