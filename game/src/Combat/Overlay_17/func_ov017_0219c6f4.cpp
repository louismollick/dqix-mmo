#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void InitZoneEntry_02070378(char* zoneEntry);
struct Vector3i;

// USA: SetZoneEntryFromExit_ov017_0219c6f4
extern "C" ARM void* SetZoneEntryFromExit_ov017_0219c6f4(char* zoneExit) {
    GameState* gameState = GameState::GetInstance();
    char* zoneEntry = (char*)GetZoneEntry_0200fd0c(gameState);
    InitZoneEntry_02070378(zoneEntry);

    *(short*)(zoneEntry + 0x0) = *(int*)(zoneExit + 0x1c);
    *(Vector3i*)((int*)(zoneEntry + 0x10)) = *(Vector3i const*)((int*)(zoneExit + 0x20));

    *(short*)(zoneEntry + 0x1c) = *(short*)(zoneExit + 0x50);
    *(unsigned char*)(zoneEntry + 0xb) = *(int*)(zoneExit + 0x6c);
    *(Vector3i*)((int*)(zoneEntry + 0x30)) = *(Vector3i const*)((int*)(zoneExit + 0x20));

    *(Vector3i*)((int*)(zoneEntry + 0x3c)) = *(Vector3i const*)((int*)(zoneExit + 0x2c));
    *(Vector3i*)((int*)(zoneEntry + 0x48)) = *(Vector3i const*)((int*)(zoneExit + 0x38));
    *(Vector3i*)((int*)(zoneEntry + 0x54)) = *(Vector3i const*)((int*)(zoneExit + 0x44));

    *(unsigned char*)(zoneEntry + 0xc) = 1;
    *(unsigned char*)(zoneEntry + 0x7) = 1;

    return zoneEntry;
}
