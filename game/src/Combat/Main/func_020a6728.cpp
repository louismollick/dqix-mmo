#include <globaldefs.h>
#include "Filesystem/FileIO.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "std_library_functions.h"
#include "Graphics/TextureArena.h"

#if defined(jpn)
#define func_02099950 func_0209b684
#endif

#if defined(jpn)
#define func_02011584 func_020112f4
#endif

#if defined(jpn)
#define data_020f1b50 data_020f1cc8
#endif

struct Struct_020a6728 {
    Object3D obj3D_0_;
    char unknown_ac_[4];
    unsigned short turnSpeed_b0_;
    unsigned short unknown_b2_;
    unsigned short maxMoveSpeed_b4_;
    unsigned short moveAcceleration_b6_;
    char unknown_b8_[0x28];
    unsigned char stateFlags_e0_;
    char unknown_e1_[0x63];
    Vector3i previousPosition_144_;
    char unknown_150_[0x20];
};
struct Struct_02095924_2;
struct Struct_020a6728_2;
struct Struct_0200ffc0;
struct Struct_02033834;
struct Struct_02033fdc;
struct Struct_ov017_021d82fc { SafeAllocator* pAllocator_0_; char* pTextureArena_4_; };
extern "C" Struct_02095924_2* func_02011584(void*);
extern "C" Struct_020a6728_2* func_02099950(Struct_02095924_2*, int);
extern "C" void* GetShip_0200ffc0(Struct_0200ffc0*);
extern "C" void InitShip_020a75a0(char*);
extern "C" Zone3D* GetZone3D_02012fe4();
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" void ResumeMovementUpdate_02033fdc(Struct_02033fdc*);
extern "C" void SetGameObjectByIndex_0200fd38(GameState*, int, GameObject*);
extern "C" void func_020da1ac(void*);
extern "C" void UpdateShipPlacement_020a72ac(Zone3D*, int);
extern char data_020f1b50[];
extern char gShipModelPath_020f1b52[];
extern Struct_ov017_021d82fc data_ov017_021d82fc;

static inline Struct_020236dc_3* inline_020a6728(Zone3D* arg0) { return (Struct_020236dc_3*)(arg0->unk_276c + 8); }

// USA: LoadShip_020a6728
// JPN: func_020a84cc
// KEEP-NAME
extern "C" ARM void LoadShip_020a6728(GameResources* gameResources, int zoneId) {
    GameState* gameState = GameState::GetInstance();
    Struct_020a6728_2* zoneMap = func_02099950(func_02011584(gameState), zoneId);
    const char* mapName = 0;
    if (zoneMap != 0) mapName = (const char*)zoneMap + 5;
    if (zoneId != 10000 && zoneId != 10100) {
        if (zoneId < 20000 || zoneId > 29999 || mapName == 0 || strstr(mapName, data_020f1b50) != 0)
            return;
    }
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    SafeAllocator* allocator = &gameResources->allocator_array_38[7];
    char* textureArena = (char*)&gameResources->unknown_2cc_ + 0x310;
    GetShip_0200ffc0((Struct_0200ffc0*)gameState);
    if (backgroundLoader->GetNumQueuedTasks() > 0) return;
    unsigned int chrFileSize;
    void* chrFileData = LoadFileIntoNewAllocation(gShipModelPath_020f1b52, allocator, &chrFileSize);
    if (chrFileData == 0) return;
    Struct_020a6728* ship = (Struct_020a6728*)allocator->Allocate(0x170);
    if (ship == 0) return;
    InitShip_020a75a0((char*)ship);
    ObjectArchiveLoadInfo loadInfo;
    loadInfo.unk_0 = 0;
    loadInfo.fileData = 0;
    loadInfo.unk_8 = 0;
    loadInfo.allocator = 0;
    loadInfo.unk_10 = 0;
    loadInfo.unk_14 = 0;
    loadInfo.unk_18 = 0;
    loadInfo.packageID = 0;
    ((TextureArena*)(textureArena))->Restore();
    loadInfo.fileData = chrFileData;
    loadInfo.unk_8 = chrFileSize;
    loadInfo.allocator = allocator;
    ship->obj3D_0_.LoadFromCHRArchive(&loadInfo);
    ((TextureArena*)(textureArena))->Save();
    Zone3D* zone = GetZone3D_02012fe4();
    gameState->GetUnknownGameObject();
    Struct_020236dc_3* shipState = inline_020a6728(zone);
    ship->obj3D_0_.position_ = shipState->shipPosition_0_;
    shipState = inline_020a6728(zone);
    ship->previousPosition_144_ = shipState->shipPosition_0_;
    ship->obj3D_0_.SetScale(0xa0, 0xa0, 0xa0);
    SetFacingInstantly_02033874((Struct_02033834*)ship, inline_020a6728(zone)->shipRotation_c_);
    ship->turnSpeed_b0_ = 0xc9;
    ship->maxMoveSpeed_b4_ = 0x106;
    ship->moveAcceleration_b6_ = 10;
    ship->obj3D_0_.MakeVisible();
    ResumeMovementUpdate_02033fdc((Struct_02033fdc*)ship);
    ship->stateFlags_e0_ &= ~1;
    ship->obj3D_0_.DisableFlag(0x180);
    ship->obj3D_0_.EnableFlag(0x400000);
    SetGameObjectByIndex_0200fd38(gameState, 0xc9, (GameObject*)ship);
    if (zoneId == 10000) {
        SafeAllocator* effectAllocator = (SafeAllocator*)allocator->Allocate(0x14);
        effectAllocator->ResetAllocatorPointer();
        void* effectBuffer = allocator->Allocate(0x3c00);
        effectAllocator->CreateTypeA(effectBuffer, 0x3c00);
        func_020da1ac(&data_ov017_021d82fc);
        data_ov017_021d82fc.pAllocator_0_ = effectAllocator;
        data_ov017_021d82fc.pTextureArena_4_ = textureArena;
    }
    UpdateShipPlacement_020a72ac(GetZone3D_02012fe4(), 0);
}
