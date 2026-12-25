#include <globaldefs.h>

// USA: SetBattleCameraBattle_ov000_0216f700
extern "C" ARM void SetBattleCameraBattle_ov000_0216f700(void* battleCamera, int battle) {
    *(int*)((char*)battleCamera + 0x21c) = battle;
}
