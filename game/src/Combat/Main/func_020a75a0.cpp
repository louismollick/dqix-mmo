#include <globaldefs.h>

extern "C" void InitGameObject_02032e58(void*);

// USA: InitShip_020a75a0
extern "C" ARM void InitShip_020a75a0(char* ship) {
    InitGameObject_02032e58(ship);
    *(unsigned short*)ship |= 0x8000;
    *(int*)(ship + 0x134) = 0;
    *(int*)(ship + 0x138) = 0;
    *(short*)(ship + 0x13c) = 0;
    *(int*)(ship + 0x140) = 0;
    *(int*)(ship + 0x150) = 0;
    *(int*)(ship + 0x144) = 0;
    *(int*)(ship + 0x148) = 0;
    *(int*)(ship + 0x14c) = 0;
    ship[0x15a] = 1;
}
