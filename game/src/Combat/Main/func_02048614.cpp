#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void func_020489bc(void* arg0);

// USA: InitEnemy_02048614
extern "C" ARM void InitEnemy_02048614(unsigned char* enemy) {
    func_020489bc(enemy);
    *(unsigned short*)enemy |= 0x400;
    *(int*)(enemy + 0x148) = 0;
    *(int*)(enemy + 0x144) = 0;
    enemy[0x17c] = 0;
    enemy[0x17d] = 0;
    enemy[0x17e] = 0;
    enemy[0x17f] = 0;
    enemy[0x180] = 0;
    enemy[0x181] = 0;
    enemy[0x182] = 0;
    enemy[0x183] = 0;
    enemy[0x184] = 0;
    memset(enemy + 0x14c, 0, 0x30);
    *(unsigned short*)(enemy + 0x186) = 0;
    *(unsigned short*)(enemy + 0x188) = 0;
    *(unsigned short*)(enemy + 0x18a) = 0;
    enemy[0x18c] = 0;
    enemy[0x18d] = 0;
    *(unsigned short*)(enemy + 0x18e) = 0x1000;
}
