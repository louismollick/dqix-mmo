#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ResetPanelCommandState_ov000_0216fe9c
extern "C" ARM void ResetPanelCommandState_ov000_0216fe9c(char* commandState) {
    *(unsigned short*)(commandState + 0x0) = 1;
    *(unsigned short*)(commandState + 0x2) = 1;
    *(unsigned short*)(commandState + 0x4) = 1;
    *(unsigned short*)(commandState + 0x6) = 1;
    memset(commandState + 0x8, 0, 8);
    *(unsigned char*)(commandState + 0x8) = 0xd;
    int clearedValue = 0;
    *(unsigned char*)(commandState + 0x10) = clearedValue;
    *(unsigned char*)(commandState + 0x11) = clearedValue;
    *(unsigned char*)(commandState + 0x13) = clearedValue;
    int noSelection = clearedValue - 1;
    *(char*)(commandState + 0x14) = noSelection;
    *(char*)(commandState + 0x15) = noSelection;
    *(char*)(commandState + 0x18) = noSelection;
    *(short*)(commandState + 0x16) = noSelection;
    *(char*)(commandState + 0x19) = noSelection;
    *(char*)(commandState + 0x1a) = noSelection;
    *(char*)(commandState + 0x1b) = noSelection;
    *(unsigned char*)(commandState + 0x1c) = clearedValue;
    *(unsigned char*)(commandState + 0x1d) = clearedValue;
    *(int*)(commandState + 0x20) = clearedValue;
    *(short*)(commandState + 0x24) = noSelection;
    *(char*)(commandState + 0x26) = noSelection;
    *(short*)(commandState + 0x1e) = clearedValue;
    *(unsigned char*)(commandState + 0x27) = clearedValue;
}
