#include <globaldefs.h>
#include "Memory/AllocatorLifecycle.h"
#include "NitroSDK/OverlayId.h"
#include "NitroSDK/Graphics.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "Input/Input.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020daf90 func_020dc998
#endif

struct Struct_02000c9c_8;
struct Struct_02000c9c_9;
struct Struct_02000c9c_11;
struct GameState_02000c9c_12;
struct Struct_02000c9c_13;
struct Struct_02000c9c_14;
struct Struct_02000c9c_15;
struct MusicManager_02000c9c_16;
struct SoundEffectManager_02000c9c_17;
struct Struct_02000c9c_18;

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" void func_020c3898();
extern "C" void InitSystem_02012c34();
extern "C" void LoadFileTables_020a0c0c();
extern "C" void func_020a1838();
extern "C" void LoadOverlay_020a1940(unsigned int* overlayId);
extern "C" int UnloadOverlay_020a1bb4(unsigned int* overlayId);
extern "C" unsigned int func_ov029_021d8e1c(void* arg0, void* arg1, int arg2);
extern "C" unsigned int func_ov029_021d8f0c(void* arg0, void* arg1, int arg2);
extern "C" unsigned int func_ov029_021d8ffc(void* arg0, void* arg1, int arg2);
void PopulateOv33BackgroundLoader(void* buffer, unsigned int size, int count);
extern "C" void InitVRAMStaging_020dc034();
extern "C" Struct_02000c9c_18* func_020daf90();
extern "C" void func_020dafd4();
extern "C" void LoadLoadingIndicatorGraphics_020db0f0(Struct_02000c9c_18* indicator);
extern "C" void StartLoadingIndicatorAlarm_020db228(void* indicator);
extern "C" void InitMusicManager_0209c174(MusicManager_02000c9c_16* manager);
extern "C" void OpenMusicArchive_0209c290(void* manager);
extern "C" void InitSoundEffectManager_0205e88c(SoundEffectManager_02000c9c_17* manager);
extern "C" void LoadSoundEffectSet_0205ea20(void* arg0, int soundSet);
extern "C" void CreateMessageWindow_020421c4(SafeAllocator* allocator);
extern "C" void func_02071688();
extern "C" char* GetCharacterPalettes_02099cac();
extern "C" void SetGameMode_0200fb94(char* gameState, unsigned char mode);
extern "C" char GetGameMode_0200fb9c(char* gameState);
extern "C" void SetTitleState_02012010(void* gameState, int state);
extern "C" int GetTitleState_0201201c(void* gameState);
extern "C" void func_020ac910();
extern "C" int IsErrorScreenRequested_02011570(Struct_02000c9c_9* gameState);
extern "C" void ClearErrorScreenRequest_0201155c(Struct_02000c9c_11* gameState);
extern "C" void* func_02012db0(AllocatorUnion* arg0, unsigned int arg1);
extern "C" void func_02012dbc(AllocatorUnion* arg0, void* arg1, int arg2);
extern "C" void InitParty_0208660c(char* party);
extern "C" void func_02099cb8(char* arg0);
extern "C" int GetRequestedMovie_020115a8(GameState_02000c9c_12* gameState);
extern "C" void SetRequestedMovie_020115b4(Struct_02000c9c_13* gameState, unsigned char movie);
extern "C" void ClearRequestedMovie_020115c0(Struct_02000c9c_14* gameState);
extern "C" void RunGame_020d6cb4();
extern "C" void CloseSoundEffectArchive_0205e8d4(void* manager);
extern "C" void CloseSoundArchive_0203a950(void* manager);
void InitializeActiveAlarmList();
extern "C" void func_ov031_02211c50(int arg0);
extern "C" int func_0200fb08(Struct_02000c9c_8* arg0);
extern "C" void func_ov031_0222708c(int arg0, int arg1);
extern "C" int func_020d6c9c();
extern "C" void InitializeResetCommandHandler_020c983c();
extern "C" void func_020c98f0(int arg0);
void SetInterruptHandler(unsigned int mask, const void* handler);
void EnableSpecificInterrupts(unsigned int mask);
void EnableIRQInterrupts();
extern "C" void SetVBlankInterruptEnabled_020c3864(int isEnabled);
extern "C" void MapVRAMBanksToMainBG(int banks);
extern "C" void SetMainDisplayAndBGMode_020c391c(int displayMode, int bgMode, int isBG03D);
extern "C" void WaitForVBlank_020c9820();

extern "C" void func_ov019_0218b5a0(void* arg0);
extern "C" void RunErrorScreen_ov019_0218b5a8(void* gameResources);
extern "C" void func_ov019_0218b5a4(void* arg0);
extern "C" void func_ov020_0218b5a0(void* arg0);
extern "C" void RunBootScene_ov020_0218b710(void* scene);
extern "C" void DestroyBootSceneMessageWindow_ov020_0218b700(void* scene);
extern "C" void InitMovieScene_ov016_0218b5a0(void* scene);
extern "C" void RunMovieScene_ov016_0218b5c4(void* allocator);
extern "C" void func_ov016_0218b5c0(void* arg0);
extern "C" void InitHeroCreationScene_ov021_0218b5a0(void* scene);
extern "C" void RunHeroCreationScene_ov021_0218b5fc(void* scene);
struct Struct_02000c9c_10;
extern "C" void DestroyHeroCreationScene_ov021_0218b5c4(Struct_02000c9c_10*);
extern "C" void InitCharaViewer_ov015_02193294(void* scene);
extern "C" void RunCharaViewer_ov015_021934f8(void* scene);
extern "C" void func_ov015_021933bc(void* arg0);

extern "C" int func_020d6bac(void (*arg0)());
extern "C" void func_020d6c0c();
extern "C" int func_020d6bc8(void (*arg0)());
extern "C" void func_020d6c34();
extern "C" int func_020d6be4(void (*arg0)());
extern "C" void func_020d6c68();
extern "C" void HandleVBlankInterrupt_02012bd8();

extern AllocatorUnion gMainHeap_02114e20;
extern char gMusicManager_02109bf4[];
extern char gSoundEffectManager_02108760[];
extern char data_02114ec4[];

#if defined(jpn)
#define TITLE_SCENE_SIZE 0x2d0
#define WORLD_SCENE_SIZE 0x494
#define STARTUP_ALLOCATOR_SIZE 0xb000
#define SCENE_SKIP_MEMBER_INDEX (0x7c9e - 0x6d40)
#define MOVIE_RETURN_FLAG_OFFSET 0x6174
extern "C" int data_ov029_021d9b60_fake(void* arg0);
extern "C" int data_ov029_021d9d20_fake(void* arg0);
extern "C" int data_ov029_021d9ee0_fake(void* arg0);
extern "C" void func_020d8614();
#define func_020d863c func_020d6c34
#define func_020d8670 func_020d6c68
#else
#define TITLE_SCENE_SIZE 0x2e0
#define WORLD_SCENE_SIZE 0x504
#define STARTUP_ALLOCATOR_SIZE 0x9478
#define SCENE_SKIP_MEMBER_INDEX (0x7f72 - 0x6fc0)
#define MOVIE_RETURN_FLAG_OFFSET 0x63d4
#endif

#define REG_IME (*(volatile unsigned short*)0x04000208)
#define REG_POWCNT1 (*(volatile unsigned short*)0x04000304)

#define RUNTITLE() \
    do { \
        LoadOverlay_020a1940(&OVERLAY_19_ID); \
        void* scene = func_02012db0(&gMainHeap_02114e20, TITLE_SCENE_SIZE); \
        func_ov019_0218b5a0(scene); \
        func_02012de4(&gMainHeap_02114e20); \
        RunErrorScreen_ov019_0218b5a8(scene); \
        func_ov019_0218b5a4(scene); \
        func_02012dbc(&gMainHeap_02114e20, scene, TITLE_SCENE_SIZE); \
        UnloadOverlay_020a1bb4(&OVERLAY_19_ID); \
    } while (0)

#define RUNOV20() \
    do { \
        LoadOverlay_020a1940(&OVERLAY_20_ID); \
        void* scene = func_02012db0(&gMainHeap_02114e20, WORLD_SCENE_SIZE); \
        func_ov020_0218b5a0(scene); \
        func_02012de4(&gMainHeap_02114e20); \
        RunBootScene_ov020_0218b710(scene); \
        DestroyBootSceneMessageWindow_ov020_0218b700(scene); \
        func_02012dbc(&gMainHeap_02114e20, scene, WORLD_SCENE_SIZE); \
        UnloadOverlay_020a1bb4(&OVERLAY_20_ID); \
    } while (0)

#define RUNOV16(again16) \
    do { \
        void* scene = func_02012db0(&gMainHeap_02114e20, 0x98); \
        InitMovieScene_ov016_0218b5a0(scene); \
        func_02012de4(&gMainHeap_02114e20); \
        RunMovieScene_ov016_0218b5c4(scene); \
        again16 = *(int*)((char*)scene + 0x94); \
        func_ov016_0218b5c0(scene); \
        func_02012dbc(&gMainHeap_02114e20, scene, 0x98); \
    } while (0)

#define RUNOV21() \
    do { \
        LoadOverlay_020a1940(&OVERLAY_21_ID); \
        void* scene = func_02012db0(&gMainHeap_02114e20, 0xbc); \
        InitHeroCreationScene_ov021_0218b5a0(scene); \
        func_02012de4(&gMainHeap_02114e20); \
        RunHeroCreationScene_ov021_0218b5fc(scene); \
        DestroyHeroCreationScene_ov021_0218b5c4((Struct_02000c9c_10*)scene); \
        func_02012dbc(&gMainHeap_02114e20, scene, 0xbc); \
        UnloadOverlay_020a1bb4(&OVERLAY_21_ID); \
    } while (0)

#define RUNOV15() \
    do { \
        LoadOverlay_020a1940(&OVERLAY_15_ID); \
        void* scene = func_02012db0(&gMainHeap_02114e20, 0x358); \
        InitCharaViewer_ov015_02193294(scene); \
        func_02012de4(&gMainHeap_02114e20); \
        RunCharaViewer_ov015_021934f8(scene); \
        func_ov015_021933bc(scene); \
        func_02012dbc(&gMainHeap_02114e20, scene, 0x358); \
        UnloadOverlay_020a1bb4(&OVERLAY_15_ID); \
    } while (0)

#if !defined(jpn)
inline bool inline_02000c9c() {
    return func_ov029_021d8e1c((void*)func_020d6bac, (void*)func_020d6c0c, 0) == 0xffe41136;
}

inline bool inline_02000c9c_2() {
    return func_ov029_021d8f0c((void*)func_020d6bc8, (void*)func_020d6c34, 0) == 0xffe412c4;
}

inline bool inline_02000c9c_3() {
    return func_ov029_021d8ffc((void*)func_020d6be4, (void*)func_020d6c68, 0) == 0xffe41b51;
}
#endif

inline void inline_02000c9c_4(GameState* arg0) {
    SetGameMode_0200fb94((char*)arg0, 6);
    if (GetTitleState_0201201c(arg0) != 2) {
        SetTitleState_02012010(arg0, 0);
    }
}

#define RUNOV17() \
    do { \
        LoadOverlay_020a1940(&OVERLAY_17_ID); \
        RunGame_020d6cb4(); \
        UnloadOverlay_020a1bb4(&OVERLAY_17_ID); \
    } while (0)

// USA: func_02000c9c
extern "C" ARM void main() {
    GameState* var0 = GameState::GetInstance();
    char* var1 = (char*)GetParty_02010828(var0);
    func_020c3898();
    DISPCNTSUB &= ~0x10000;
    InitSystem_02012c34();
    LoadFileTables_020a0c0c();
    func_020a1838();
    LoadOverlay_020a1940(&OVERLAY_29_ID);
#if defined(jpn)
    if (!data_ov029_021d9b60_fake((void*)func_020d8614) &&
        !data_ov029_021d9d20_fake((void*)func_020d863c) &&
        !data_ov029_021d9ee0_fake((void*)func_020d8670) &&
        BackgroundLoader::GetInstance() == 0) {
#else
    if (!inline_02000c9c() && !inline_02000c9c_2() && !inline_02000c9c_3() && BackgroundLoader::GetInstance() == 0) {
#endif
        LoadOverlay_020a1940(&OVERLAY_33_ID);
        PopulateOv33BackgroundLoader(g_fileScratchSpace, 0x30000, 0x14);
    }
    UnloadOverlay_020a1bb4(&OVERLAY_29_ID);
    LoadOverlay_020a1940(&OVERLAY_32_ID);
    InitVRAMStaging_020dc034();
    Struct_02000c9c_18* var2 = func_020daf90();
    func_020dafd4();
    LoadLoadingIndicatorGraphics_020db0f0(var2);
    StartLoadingIndicatorAlarm_020db228(var2);
    InitMusicManager_0209c174((MusicManager_02000c9c_16*)gMusicManager_02109bf4);
    OpenMusicArchive_0209c290(gMusicManager_02109bf4);
    InitSoundEffectManager_0205e88c((SoundEffectManager_02000c9c_17*)gSoundEffectManager_02108760);
    LoadSoundEffectSet_0205ea20(gSoundEffectManager_02108760, 100);
    SafeAllocator var3;
    var3.CreateTypeA(data_02114ec4, STARTUP_ALLOCATOR_SIZE);
    var3.Reset();
    CreateMessageWindow_020421c4(&var3);
    func_02071688();
    char* var4 = GetCharacterPalettes_02099cac();
    if (*(int*)0x027ffc20 != 0) {
        SetGameMode_0200fb94((char*)var0, 6);
        SetTitleState_02012010(var0, 0);
    }
    func_020ac910();

    for (;;) {
        if (IsErrorScreenRequested_02011570((Struct_02000c9c_9*)var0)) {
            ClearErrorScreenRequest_0201155c((Struct_02000c9c_11*)var0);
            RUNTITLE();
        }
        if (GetTitleState_0201201c(var0) != 5) {
            InitParty_0208660c(var1);
        }
        func_02099cb8(var4);

        bool var5 = false;
        if (GetTitleState_0201201c(var0) != 5) {
            inline_02000c9c_4(var0);
            inline_02000c9c_4(var0);
            if (GetGameMode_0200fb9c((char*)var0) != 6) {
                RUNOV20();
            } else if (GetGameMode_0200fb9c((char*)var0) == 6) {
                RUNOV20();
                if (*(unsigned char*)&var0->unk_6fc0[SCENE_SKIP_MEMBER_INDEX] == 0) {
                    SetRequestedMovie_020115b4((Struct_02000c9c_13*)var0, 1);
                    LoadOverlay_020a1940(&OVERLAY_16_ID);
                    int var6 = 1;
                    while (var6) {
                        RUNOV16(var6);
                    }
                    UnloadOverlay_020a1bb4(&OVERLAY_16_ID);
                    ClearRequestedMovie_020115c0((Struct_02000c9c_14*)var0);
                } else {
                    *(unsigned char*)&var0->unk_6fc0[SCENE_SKIP_MEMBER_INDEX] = 0;
                }
            }
            var5 = true;
        }

        switch (GetGameMode_0200fb9c((char*)var0)) {
        case 2:
            SetTitleState_02012010(var0, 0);
            break;
        case 0:
            if (var5 != true) {
                SetTitleState_02012010(var0, 0);
            }
            break;
        case 7:
            SetGameMode_0200fb94((char*)var0, 0);
            break;
        case 5:
            if (GetTitleState_0201201c(var0) != 6) {
                SetTitleState_02012010(var0, 0);
            }
            break;
        }

        bool var7 = true;
        while (var7) {
            var7 = false;
            switch (GetGameMode_0200fb9c((char*)var0)) {
            case 0:
            case 4:
            case 5:
            case 9:
                RUNOV17();
                if (GetRequestedMovie_020115a8((GameState_02000c9c_12*)var0)) {
                    SetGameMode_0200fb94((char*)var0, 3);
                    var7 = true;
                }
                break;
            case 2:
                RUNOV21();
                if (((unsigned char*)var0)[MOVIE_RETURN_FLAG_OFFSET] != 0) {
                    RUNOV17();
                    if (GetRequestedMovie_020115a8((GameState_02000c9c_12*)var0)) {
                        SetGameMode_0200fb94((char*)var0, 3);
                        var7 = true;
                    }
                }
                break;
            case 1:
                RUNOV15();
                break;
            case 3:
                LoadOverlay_020a1940(&OVERLAY_16_ID);
                int var8 = 1;
                while (var8) {
                    RUNOV16(var8);
                }
                UnloadOverlay_020a1bb4(&OVERLAY_16_ID);
                if (GetRequestedMovie_020115a8((GameState_02000c9c_12*)var0)) {
                    SetGameMode_0200fb94((char*)var0, 0);
                    var7 = true;
                }
                break;
            case 8:
                CloseSoundEffectArchive_0205e8d4(gSoundEffectManager_02108760);
                CloseSoundArchive_0203a950(gMusicManager_02109bf4);
                g_touchInput.Pause();
                LoadOverlay_020a1940(&OVERLAY_27_ID);
                LoadOverlay_020a1940(&OVERLAY_31_ID);
                REG_IME;
                REG_IME = 0;
                InitializeActiveAlarmList();
                func_ov031_02211c50(2);
#if defined(jpn)
                func_ov031_0222708c(0, 0x10);
#else
                switch (func_0200fb08((Struct_02000c9c_8*)var0)) {
                case 1:
                    func_ov031_0222708c(1, 0);
                    break;
                case 2:
                    func_ov031_0222708c(2, 0);
                    break;
                case 3:
                    func_ov031_0222708c(3, 0);
                    break;
                case 4:
                    func_ov031_0222708c(4, 0);
                    break;
                case 5:
                    func_ov031_0222708c(5, 0);
                    break;
                default:
                    func_ov031_0222708c(1, 0);
                    break;
                }
#endif
                func_020d6c9c();
                InitializeResetCommandHandler_020c983c();
                func_020c98f0(1);
                LoadOverlay_020a1940(&OVERLAY_32_ID);
                g_touchInput.Unpause();
                InitMusicManager_0209c174((MusicManager_02000c9c_16*)gMusicManager_02109bf4);
                OpenMusicArchive_0209c290(gMusicManager_02109bf4);
                SetInterruptHandler(1, (const void*)HandleVBlankInterrupt_02012bd8);
                EnableSpecificInterrupts(1);
                func_020d6c9c();
                EnableIRQInterrupts();
                SetVBlankInterruptEnabled_020c3864(1);
                MapVRAMBanksToMainBG(0x60);
                SetMainDisplayAndBGMode_020c391c(1, 0, 0);
                DISPCNT = (DISPCNT & ~0x1f00) | 0x100;
                BG0CNT = (BG0CNT & 0x43) | 4;
                BG0CNT &= ~3;
                BG0CNT &= ~0x40;
                REG_POWCNT1 &= ~0x8000;
                WaitForVBlank_020c9820();
                SetGameMode_0200fb94((char*)var0, 6);
                SetTitleState_02012010(var0, 1);
                var7 = false;
                break;
            }
        }
        if (IsErrorScreenRequested_02011570((Struct_02000c9c_9*)var0)) {
            ClearErrorScreenRequest_0201155c((Struct_02000c9c_11*)var0);
            RUNTITLE();
        }
    }
}
