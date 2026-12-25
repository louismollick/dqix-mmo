#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Matrix.h"
#include "Resource/GameResources.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif



extern "C" void* GetZone3D_02012fe4();
extern "C" int LoadSaveData_020aaf84(void* arg0, int arg1, int isQuickSave, int isCheckOnly);
extern "C" void* func_0205ec34();
extern "C" void LoadStoryData_020a9a50(void* storyData, char* flagManager, int isPartialRestore);
extern "C" void func_020a9ba4(void* arg0);
extern "C" void func_020a9af8(unsigned char* arg0);
extern "C" void func_020a9b2c(void* arg0);
extern "C" void StopFollowingTreasureMap_020116c8(void* gameState);
extern "C" void* GetPitfallZoneIdAndPosition_020120a0(char* gameState, unsigned int diggerObjectIndex);

struct Struct_02011544;
extern "C" void RequestErrorScreen_02011544(struct Struct_02011544* gameState);

// USA: RestoreStateFromSave_020abd20
extern "C" ARM int RestoreStateFromSave_020abd20() {
    GameState* gameState = GameState::GetInstance();
    GetGameResources();
    unsigned char* zoneBytes = (unsigned char*)GetZone3D_02012fe4();
#if defined(jpn)
    unsigned char* questersRest = zoneBytes + 0x860;
#endif
    gameState->unknown_5cc8_ = 0;
    char var2[8];
    if (LoadSaveData_020aaf84(var2, 0, 0, 1) == 0) {
        RequestErrorScreen_02011544((struct Struct_02011544*)gameState);
        return 0;
    }
    {
        BackgroundLoader::AddLockGlobal();
        BackgroundLoader::FreeAllocationsGlobal();
        unsigned char* body = (unsigned char*)&g_fileScratchSpace[0] + 0x28000;
        LoadStoryData_020a9a50(body + 0x2cac, (char*)func_0205ec34(), 1);
#if defined(jpn)
        memcpy(((unsigned char*)GameState::GetInstance()) + 0x5c0c, body + 0x6c3c, 0x110);
#else
        memcpy(((unsigned char*)GameState::GetInstance()) + 0x5e6c, body + 0x6c3c, 0x110);
#endif
        func_020a9ba4(body + 0x5a04);
        func_020a9af8(body + 0x33c0);
        func_020a9b2c(body + 0x3ec4);
        unsigned char* partyData = body + 4;
#if defined(jpn)
        *(unsigned short*)((zoneBytes + 0x2700) + 0xc6) = *(unsigned short*)(partyData + 0x2c5c);
        *(unsigned short*)((zoneBytes + 0x2700) + 0xc4) = *(short*)(partyData + 0x2c5e);
        ((Vector3i*)(zoneBytes + 0x27b4))->operator=(*((const Vector3i*)(partyData + 0x2c60)));
        *(unsigned int*)(zoneBytes + 0x27c0) = *(unsigned int*)(partyData + 0x2c6c);
        *(unsigned char*)(zoneBytes + 0x27c8) = *(unsigned char*)(partyData + 0x2c74);
        *(unsigned int*)(zoneBytes + 0x27d4) = *(unsigned int*)(partyData + 0x2c70);
        *(unsigned short*)((zoneBytes + 0x2700) + 0xf4) = *(unsigned char*)(partyData + 0x2c75);
        *(unsigned short*)((zoneBytes + 0x2700) + 0xf6) = *(unsigned char*)(partyData + 0x2c76);
        unsigned char* suiteBitsBase = questersRest + 0x1000;
#else
        *(unsigned short*)((zoneBytes + 0x2700) + 0x86) = *(unsigned short*)(partyData + 0x2c5c);
        *(unsigned short*)((zoneBytes + 0x2700) + 0x84) = *(short*)(partyData + 0x2c5e);
        ((Vector3i*)(zoneBytes + 0x2774))->operator=(*((const Vector3i*)(partyData + 0x2c60)));
        *(unsigned int*)(zoneBytes + 0x2780) = *(unsigned int*)(partyData + 0x2c6c);
        *(unsigned char*)(zoneBytes + 0x2788) = *(unsigned char*)(partyData + 0x2c74);
        *(unsigned int*)(zoneBytes + 0x2794) = *(unsigned int*)(partyData + 0x2c70);
        *(unsigned short*)((zoneBytes + 0x2700) + 0xb4) = *(unsigned char*)(partyData + 0x2c75);
        *(unsigned short*)((zoneBytes + 0x2700) + 0xb6) = *(unsigned char*)(partyData + 0x2c76);
        unsigned char* suiteBitsBase = zoneBytes + 0x1840;
#endif
        *(unsigned int*)(suiteBitsBase + 0xb48) = *(unsigned int*)(partyData + 0x2c80);
        *(unsigned int*)(suiteBitsBase + 0xb4c) = *(unsigned int*)(partyData + 0x2c84);
        StopFollowingTreasureMap_020116c8(gameState);
        memcpy(GetPitfallZoneIdAndPosition_020120a0((char*)gameState, 0), body + 0x2c54, 8);
        BackgroundLoader::RemoveLockGlobal();
        return 1;
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
