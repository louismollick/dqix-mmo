#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"


// USA: StartClosingVocationDisplay_ov003_02153874
extern "C" ARM void StartClosingVocationDisplay_ov003_02153874(void* vocationDisplay) {
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    if (*(int*)((char*)vocationDisplay + 0x50) >= 0) {
        ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int*)((char*)vocationDisplay + 0x50)));
    }
    if (*(int*)((char*)vocationDisplay + 0x54) >= 0) {
        ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int*)((char*)vocationDisplay + 0x54)));
    }
    *(int*)((char*)vocationDisplay + 0x14) = 0;
    *(int*)((char*)vocationDisplay + 0x10) = 0;
    *(int*)((char*)vocationDisplay + 0x50) = -1;
    *(int*)((char*)vocationDisplay + 0x54) = -1;
    *(unsigned char*)((char*)vocationDisplay + 0x5a) = 2;
    *(unsigned char*)((char*)vocationDisplay + 0x5b) = 0;
    *(unsigned char*)((char*)vocationDisplay + 0x5c) = 0;
    *(unsigned char*)((char*)vocationDisplay + 0x5d) &= ~2;
}
