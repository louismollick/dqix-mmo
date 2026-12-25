#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "World/Object3D.h"
#include "Graphics/TextureArena.h"

typedef char Type_020aca88[0x70];

struct Struct_020aca88 {
    Object3D obj3D_0_;
    char unknown_ac_[4];
    unsigned short turnSpeed_b0_;
    char unknown_b2_[0xe0 - 0xb2];
    unsigned char isOnLadder_e0_0_ : 1;
    unsigned char unknown_e0_1_ : 7;
    char unknown_e1_[0x154 - 0xe1];
    Vector3i unknown_154_;
    char unknown_160_[0x1b8 - 0x160];
};

struct Struct_ov017_021d82fc_3 {
    SafeAllocator* pAllocator_0_;
    char* pTextureArena_4_;
    char unknown_8_[0x44 - 8];
};

struct ObjectArchiveLoadInfo_0203d028_11;
struct Struct_0200ffd0;
struct Struct_02033834;
struct Struct_02033fdc;

extern "C" void* GetStarflight_0200ffd0(struct Struct_0200ffd0* gameState);
extern "C" void func_020ad59c(void* arg0);
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);
extern "C" void GetZone3D_02012fe4();
extern "C" void SetFacingInstantly_02033874(struct Struct_02033834* object, int angle);
extern "C" void ResumeMovementUpdate_02033fdc(struct Struct_02033fdc* object);
extern "C" void SetGameObjectByIndex_0200fd38(GameState* gameState, int index, GameObject* object);
extern "C" void func_020adfa8(struct Struct_020aca88* arg0);
extern "C" void func_020da1ac(void* arg0);

extern const char data_020f1c08[];
extern const char data_020f1c20[];
extern const char data_020f1c38[];
extern const char data_020f1c51[];
extern const Vector3i gStarflightExpressScale_020e910c;
extern const Vector3i data_020e9100;
extern struct Struct_ov017_021d82fc_3 data_ov017_021d82fc;

// USA: LoadStarflight_020aca88
extern "C" ARM void LoadStarflight_020aca88(GameResources* gameResources, int zoneId) {
    if (zoneId == 0x2774) {
        GameState* gameState = GameState::GetInstance();
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        SafeAllocator* allocator = &gameResources->allocator_array_38[7];
        char* textureArena = ((Type_020aca88*)gameResources->unknown_2cc_)[7];
        GetStarflight_0200ffd0((struct Struct_0200ffd0*)gameState);
        if (backgroundLoader->GetNumQueuedTasks() > 0) {
            return;
        }

        unsigned int chrFileSize;
        ObjectArchiveLoadInfo loadInfo;
        void* chrFileData = LoadFileIntoNewAllocation(data_020f1c08, &(*allocator), &chrFileSize);
        if (chrFileData == NULL) {
            return;
        }
        struct Struct_020aca88* starflight = (struct Struct_020aca88*)allocator->Allocate(0x1b8);
        if (starflight == NULL) {
            return;
        }
        func_020ad59c(starflight);
        ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
        ((TextureArena*)(textureArena))->Restore();
        loadInfo.unk_8 = chrFileSize;
        loadInfo.fileData = chrFileData;
        loadInfo.allocator = allocator;
        starflight->obj3D_0_.LoadFromCHRArchive(&loadInfo);
        ((TextureArena*)(textureArena))->Save();
        GetZone3D_02012fe4();

        GameObject* currentLeader = gameState->GetUnknownGameObject();
        Vector3i position = currentLeader->obj3D_.position_;
        position.y += 0xa000;
        Vector3i scale = gStarflightExpressScale_020e910c;
        Vector3i rotation = data_020e9100;
        starflight->obj3D_0_.rotation_ = rotation;
        starflight->obj3D_0_.position_ = position;
        starflight->unknown_154_ = position;
        starflight->obj3D_0_.SetScale(&scale);
        SetFacingInstantly_02033874((struct Struct_02033834*)starflight, 0x3244);
        starflight->turnSpeed_b0_ = 0xc9;
        starflight->obj3D_0_.MakeVisible();
        ResumeMovementUpdate_02033fdc((struct Struct_02033fdc*)starflight);
        starflight->isOnLadder_e0_0_ = 0;
        starflight->obj3D_0_.EnableFlag(0x80);
        SetGameObjectByIndex_0200fd38(gameState, 0xca, (GameObject*)starflight);
        gameState->GetGameObjectByIndex(0xcb);

        chrFileData = LoadFileIntoNewAllocation(data_020f1c20, &(*allocator), &chrFileSize);
        if (chrFileData == NULL) {
            return;
        }
        Object3D* starflightPart = (Object3D*)allocator->Allocate(0xac);
        if (starflightPart == NULL) {
            return;
        }
        starflightPart->Initialize();
        ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
        ((TextureArena*)(textureArena))->Restore();
        loadInfo.unk_8 = chrFileSize;
        loadInfo.fileData = chrFileData;
        loadInfo.allocator = allocator;
        starflightPart->LoadFromCHRArchive(&loadInfo);
        ((TextureArena*)(textureArena))->Save();
        starflightPart->position_ = position;
        starflightPart->SetScale(&scale);
        starflightPart->MakeVisible();
        starflightPart->EnableFlag(0x180);
        SetGameObjectByIndex_0200fd38(gameState, 0xcb, (GameObject*)starflightPart);
        gameState->GetGameObjectByIndex(0xcc);

        chrFileData = LoadFileIntoNewAllocation(data_020f1c38, &(*allocator), &chrFileSize);
        if (chrFileData == NULL) {
            return;
        }
        starflightPart = (Object3D*)allocator->Allocate(0xac);
        if (starflightPart == NULL) {
            return;
        }
        starflightPart->Initialize();
        ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
        ((TextureArena*)(textureArena))->Restore();
        loadInfo.unk_8 = chrFileSize;
        loadInfo.fileData = chrFileData;
        loadInfo.allocator = allocator;
        starflightPart->LoadFromCHRArchive(&loadInfo);
        ((TextureArena*)(textureArena))->Save();
        position = currentLeader->obj3D_.position_;
        position.y = 0;
        scale.y = 0x300;
        scale.x = scale.z = 0x96;
        starflightPart->position_ = position;
        starflightPart->SetScale(&scale);
        starflightPart->MakeVisible();
        starflightPart->EnableFlag(0x180);
        SetGameObjectByIndex_0200fd38(gameState, 0xcc, (GameObject*)starflightPart);
        gameState->GetGameObjectByIndex(0xcd);

        chrFileData = LoadFileIntoNewAllocation(data_020f1c51, &(*allocator), &chrFileSize);
        if (chrFileData == NULL) {
            return;
        }
        starflightPart = (Object3D*)allocator->Allocate(0xac);
        if (starflightPart == NULL) {
            return;
        }
        starflightPart->Initialize();
        ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
        ((TextureArena*)(textureArena))->Restore();
        loadInfo.unk_8 = chrFileSize;
        loadInfo.fileData = chrFileData;
        loadInfo.allocator = allocator;
        starflightPart->LoadFromCHRArchive(&loadInfo);
        ((TextureArena*)(textureArena))->Save();
        position = currentLeader->obj3D_.position_;
        position.y = 0;
        scale.y = 0x300;
        scale.x = scale.z = 0x96;
        starflightPart->position_ = position;
        starflightPart->SetScale(&scale);
        starflightPart->MakeVisible();
        starflightPart->EnableFlag(0x180);
        SetGameObjectByIndex_0200fd38(gameState, 0xcd, (GameObject*)starflightPart);

        func_020adfa8(starflight);
        SafeAllocator* effectAllocator = (SafeAllocator*)allocator->Allocate(0x14);
        effectAllocator->ResetAllocatorPointer();
        effectAllocator->CreateTypeA(allocator->Allocate(0x3c00), 0x3c00);
        func_020da1ac(&data_ov017_021d82fc);
        data_ov017_021d82fc.pAllocator_0_ = effectAllocator;
        data_ov017_021d82fc.pTextureArena_4_ = textureArena;
    }
}
