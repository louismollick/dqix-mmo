#include <globaldefs.h>
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/Brightness.h"
#include "NitroSDK/Graphics.h"
#include "World/Object3D.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_02000c9c_36;
struct NPCManager_0203dce4_2;
struct Struct_0204039c;
struct Struct_0203dd10;

struct Struct_ov001_02155dd0 {
    char unknown_0_[0xa];
    unsigned short state_a_;
};

extern "C" char* GetFollowCamera_020100f8(char* gameState);
extern "C" void* GetZoneAndSavedCamera_02010768(void* gameState);
extern "C" void* GetZone3D_02012fe4();
extern "C" char* GetMessageWindow_020421a0();
extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" void* GetNPCSpriteCache_0203d004(void* npcManager);
extern "C" void* GetNPCByIndex_0203dce4(NPCManager_0203dce4_2*, int);
extern "C" int* GetNPCData_02040528(int* npc);
struct NPCSpriteCache_0204027c_2;
extern "C" int FindNPCSpriteSlotByName_02040404(NPCSpriteCache_0204027c_2*, char const*);
extern "C" void ReleaseNPCSpriteSlot_0204039c(Struct_0204039c* spriteCache, int spriteSlotIndex);
extern "C" void ResetNPC_02040504(int* npc);
extern "C" void SetNPCByIndex_0203dd10(Struct_0203dd10*, unsigned int, int);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(char* window);
extern "C" int func_0203adfc(void* arg0, void* arg1);
extern "C" void StopStream_0203ad88(void* manager, void* handle, int fadeDuration);
extern "C" void SetCameraRoll_0202e874(unsigned char*, unsigned short);
extern "C" void func_0202f0c4(void* arg0, int arg1, int arg2);
extern "C" void* GetColorFade_020704fc();
struct Struct_020708c8;
extern "C" void StartColorFadeToClear_020708c8(Struct_020708c8*, unsigned int);
extern "C" void ResetAndCloseMusicArchive_0209c278(void* manager);
extern "C" void OpenMusicArchive_0209c290(void* manager);
extern "C" void LoadSoundEffectSet_0205ea20(void* arg0, int soundSet);
extern "C" void func_ov028_021d9714();
extern "C" void PopSubOverlay_020a1f4c(int isPreviousReloaded);
extern "C" void* func_0205ec34();
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
struct Struct_02010604;
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);

extern char data_ov001_02164c4a[];
extern char gSoundEffectManager_02108760[];
extern char gMusicManager_02109bf4[];

#define REG_DISPSTAT_304 (*(volatile unsigned short*)0x04000304)

// USA: UpdateEventHostLostState_ov001_02155dd0
extern "C" ARM unsigned short UpdateEventHostLostState_ov001_02155dd0(Struct_ov001_02155dd0* eventTask) {
    GameResources* gameResources = GetGameResources();
    if (IsBrightnessTransitionActive(gameResources)) {
        return eventTask->state_a_;
    }

        BackgroundLoader* backgroundLoader;
        char* messageWindow;
        GameObject* object;
        int i;
        int* zoneAndSavedCamera;
        GameResources* resources;
        Zone3D* zone;
        int npcIndex;
        int eventObjectOffset;
        char* camera;
        GameState* gameState;

    gameState = GameState::GetInstance();
    camera = GetFollowCamera_020100f8((char*)gameState);
    resources = GetGameResources();
    zone = (Zone3D*)GetZone3D_02012fe4();
    messageWindow = GetMessageWindow_020421a0();
    backgroundLoader = BackgroundLoader::GetInstance();
    zoneAndSavedCamera = (int*)GetZoneAndSavedCamera_02010768(gameState);

    for (i = 0; i < 4; i++) {
        object = gameState->GetMaybeWanderingMonsterByIndex(i);
        if (object != 0) {
            object->obj3D_.RemoveAnimationPackageByID(3);
            unsigned short currentZoneId = zone->currentZoneID_;
            if (currentZoneId == object->obj3D_.GetField06()) {
                object->obj3D_.MakeVisible();
            }
            SetMotion_02033b88((Struct_02010604*)object, 0);
        }
    }

    for (eventObjectOffset = 0; eventObjectOffset < 0x20; eventObjectOffset++) {
        object = gameState->GetGameObjectByIndex(eventObjectOffset + 0xa0);
        if (object != 0) {
            object->obj3D_.Destroy();
            ClearGameObjectByIndex_0200fd48(gameState, eventObjectOffset + 0xa0);
        }
    }

    if (zoneAndSavedCamera[1] != 0) {
        if (GetFollowCamera_020100f8((char*)gameState) == 0) {
            SetCamera_020100c4(gameState, zoneAndSavedCamera[1]);
            camera = GetFollowCamera_020100f8((char*)gameState);
        }
    }

    void* npcManager = GetNPCManager_0203cf4c();
    char spriteFileNameBuffer[16];
    const char* spriteFileNameFormat;
    char* spriteFileName;

    npcIndex = 0;
    spriteFileName = spriteFileNameBuffer;
    spriteFileNameFormat = data_ov001_02164c4a;
    for (; npcIndex < 0x20; npcIndex++) {
        int* npc = (int*)GetNPCByIndex_0203dce4((NPCManager_0203dce4_2*)npcManager, npcIndex);
        if (npc != 0) {
            unsigned char* npcData = (unsigned char*)GetNPCData_02040528(npc);
            if (npcData[2] == 3) {
                Struct_0204039c* spriteCache = (Struct_0204039c*)GetNPCSpriteCache_0203d004(npcManager);
#if defined(jpn)
                sprintf(spriteFileName, spriteFileNameFormat, npcData + 0x10);
#else
                sprintf(spriteFileName, spriteFileNameFormat, npcData + 4);
#endif
                int spriteSlotIndex = FindNPCSpriteSlotByName_02040404((NPCSpriteCache_0204027c_2*)spriteCache, spriteFileName);
                ReleaseNPCSpriteSlot_0204039c(spriteCache, spriteSlotIndex);
                ResetNPC_02040504(npc);
                SetNPCByIndex_0203dd10((Struct_0203dd10*)npcManager, npcIndex, 0);
            }
        }
    }

    ResetMessageWindow_02043204(messageWindow);
    CloseMessageWindow_02043124(messageWindow);
    ClearFlags04(resources, 8);
    if (func_0203adfc(gSoundEffectManager_02108760, 0) != 0) {
        StopStream_0203ad88(gMusicManager_02109bf4, 0, 0);
    }
    ClearFlags04(resources, 0x2000);
    SetCameraRoll_0202e874((unsigned char*)camera, 0);
    func_0202f0c4(camera, 0xf000, 0);
    StartColorFadeToClear_020708c8((Struct_020708c8*)GetColorFade_020704fc(), 0);
    backgroundLoader->MaybeReset();

    REG_DISPSTAT_304 &= ~0x8000;
    if (TestFlags00(resources, 0x1000) != 0) {
#if !defined(jpn)
        ResetAndCloseMusicArchive_0209c278(gMusicManager_02109bf4);
        OpenMusicArchive_0209c290(gMusicManager_02109bf4);
        LoadSoundEffectSet_0205ea20(gSoundEffectManager_02108760, 0x64);
#endif
        ClearFlags00((GameResources*)resources, 0x1000);
        func_ov028_021d9714();
        PopSubOverlay_020a1f4c(1);
    }

    DISPCNT = (DISPCNT & ~0x1f00) | 0x100;

    void* flagManager = func_0205ec34();
    BMDJStruct_02013454* bmdj = GetBMDJStructByIndex_020196fc((Zone3D*)GetZone3D_02012fe4(), 0);
    BMDJEntry_02016874_2* entry;
    int entryCount = bmdj->unknown_4_.entryCount_10_;
    if (bmdj != 0) {
        for (int j = 0; j < entryCount; j++) {
            entry = &bmdj->pEntries_44_[j];
            if (func_0206dfb0((int)flagManager, (unsigned char*)((char*)flagManager + 0x45b), j & 0xff) != 0) {
                if (entry != 0) {
                    entry->flags_2_ &= ~4;
                }
            } else {
                if (entry != 0) {
                    entry->flags_2_ |= 4;
                }
            }
        }
    }
    return 0xf;
}
