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
enum { Enum_ov003_02171854_1842 = 0x62e };
enum { Enum_ov003_02171854_1836 = 0x628 };
enum { Enum_ov003_02171854_1820 = 0x618 };
enum { Enum_ov003_02171854_1824 = 0x61c };
enum { Enum_ov003_02171854_1828 = 0x620 };
#else
enum { Enum_ov003_02171854_1842 = 0x732 };
enum { Enum_ov003_02171854_1836 = 0x72c };
enum { Enum_ov003_02171854_1820 = 0x71c };
enum { Enum_ov003_02171854_1824 = 0x720 };
enum { Enum_ov003_02171854_1828 = 0x724 };
#endif

extern "C" void* func_0202ae18(void);
extern "C" int StartLocalWireless_0202b000(void* wireless);
extern "C" void StopLocalWireless_0202b0f4(void* wireless);
extern "C" int func_0202b800(int* arg0);
extern "C" void SetLocalWirelessPlayerName_0202c360(void* wireless, int name);
extern "C" void func_0202b2f0(void* arg0);
extern "C" void func_0202c410(void* arg0);

struct LocalWireless_0202b2f0;
extern "C" void RemoveLocalWirelessPlayer_0202c21c(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void UpdateLocalWirelessPlayerCount_0202c288(void* wireless);
extern "C" unsigned int _u32_div_f(unsigned int arg0, unsigned int arg1);

// USA: StartTagModeHostSearch_ov003_02171854
extern "C" ARM void StartTagModeHostSearch_ov003_02171854(char* tagMode) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    GameObject* protagonist = gameState->GetProtagonist();

    int startStatus = StartLocalWireless_0202b000(wireless);
    if (startStatus != 0) {
        if (startStatus == 3) {
            return;
        }
        StopLocalWireless_0202b0f4(wireless);
        tagMode[0] = 0xa;
        return;
    }

    func_0202b800((int*)wireless);
    SetLocalWirelessPlayerName_0202c360(wireless, *(int*)((char*)protagonist + 0x134));
    func_0202b2f0(wireless);
    func_0202c410(wireless);
    RemoveLocalWirelessPlayer_0202c21c((struct LocalWireless_0202b2f0*)wireless, 0xf);
    UpdateLocalWirelessPlayerCount_0202c288(wireless);

    int phaseTimeLeft = (rand() % 4 + 2) * 500;
    *(int*)(tagMode + 4) = phaseTimeLeft;

    *(unsigned int*)(tagMode + 4) = *(unsigned int*)(tagMode + 4) / 2 + *(unsigned int*)(tagMode + 4) / 2 * *(signed char*)(tagMode + Enum_ov003_02171854_1842) / 3;

    *(int*)(tagMode + Enum_ov003_02171854_1836) = 0;
    *(int*)(tagMode + Enum_ov003_02171854_1820) = 0;
    *(int*)(tagMode + Enum_ov003_02171854_1824) = 0;
    *(int*)(tagMode + Enum_ov003_02171854_1828) = 0;
    tagMode[0] = 5;
}
