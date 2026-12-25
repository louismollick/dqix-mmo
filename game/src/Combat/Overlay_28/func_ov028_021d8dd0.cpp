#if defined(jpn)
#define R(j,u) (j)
#define data_ov001_02164ca4 data_ov001_02166270
#define data_ov028_021d9aa0 data_ov028_021da400
#define func_ov014_0218854c func_ov014_0218942c
#define func_ov014_021885bc func_ov014_0218948c
#define func_ov015_02191f04 func_ov015_02192a48
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Cache.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Graphics/BGLayer.h"

extern "C" void* GetResources_0200fb8c(int*);
extern "C" void SuspendMapDisplay_020dc2bc();
extern "C" void SaveMainBGControl_02074af4(void*);
struct GameResources;
void SetBrightness(GameResources*, int, int);

struct Struct_020978fc;
extern "C" void DisableAndSaveVRAMBanks_02097bc4(struct Struct_020978fc*, int);
extern "C" void SwitchVRAMBanks_02097c18(void*, int, int, int, int, int, int, int);

struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_02020cb8_6;


extern "C" void func_ov028_021d98e0(void*, void*, int, int);
int IsBrightnessTransitionActive(GameResources*);

extern int data_ov028_021d9aa0;

// USA: UpdateStaffRollLoad_ov028_021d8dd0
extern "C" ARM void UpdateStaffRollLoad_ov028_021d8dd0(unsigned char* staffRollPlayer) {
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    void* backgroundLoader = BackgroundLoader::GetInstance();
    void* gameState = GameState::GetInstance();
    void* gameResources = GetResources_0200fb8c((int*)gameState);
    unsigned char step = staffRollPlayer[0x81];

    if (step == 0) {
        CancelFontLoad_02094ab0(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x7a, 0x20b, 0, 0);
        staffRollPlayer[0x81] = staffRollPlayer[0x81] + 1;
    } else if (step == 1) {
        if (UpdateFontLoad_02094b4c(fontLoader) != 0) {
            staffRollPlayer[0x81] = staffRollPlayer[0x81] + 1;
        }
    } else if (step == 2) {
        SuspendMapDisplay_020dc2bc();
        SaveMainBGControl_02074af4(staffRollPlayer + 0xc);
        *(unsigned int*)(staffRollPlayer + 0x74) = GetFlags00((GameResources*)gameResources);
        *(unsigned int*)(staffRollPlayer + 0x78) = GetFlags04((GameResources*)gameResources);
        *(unsigned int*)(staffRollPlayer + 0x7c) = GetFlags08((GameResources*)gameResources);
        SetFlags04((GameResources*)gameResources, 0x90);
        void* transferBuffer = *(void**)(staffRollPlayer + 0x40);
        DisableAndSaveVRAMBanks_02097bc4((struct Struct_020978fc*)(staffRollPlayer + 0x20), 2);
        SwitchVRAMBanks_02097c18(staffRollPlayer + 0x20, 2, 0, 0, 0, 0, 0x180, 0);

        unsigned short* subBG1Control = (unsigned short*)0x400100a;
        *subBG1Control = (*subBG1Control & 0x43) | 0x1000;

        unsigned char subBGLayer[0x20];
        ((BGLayer*)((BGLayer_02020cb8*)subBGLayer))->Reset();
        unsigned char screenAndBGIndex = subBGLayer[0x1c];
        screenAndBGIndex = (screenAndBGIndex & ~0xf) | 1;
        screenAndBGIndex = screenAndBGIndex & 0xff;
        screenAndBGIndex = (screenAndBGIndex & ~0xf0) | 0x10;
        subBGLayer[0x1c] = screenAndBGIndex;
        ((BGLayer*)((unsigned char*)subBGLayer))->ConfigureTextMode(0);
        ((BGLayer*)((BGLayer_02020cb8_5*)subBGLayer))->SetOffset(0, 0);
        int fileData = *(int*)((char*)gameResources + 0x2c);
        ((BGLayer*)(subBGLayer))->ProcessGraphicsFileMetadata((const void*)((char*)fileData));
        ((BGLayer*)((BGLayer_02020cb8_6*)subBGLayer))->StageGraphicsFileBuffer((const void*)((char*)fileData));

        unsigned short paletteColor = 0x67f5;
        memcpy(transferBuffer, &paletteColor, 2);
        CleanInvalidateCacheRange((const void*)(transferBuffer), 2);
        LoadToSubBGStandardPalette((const void*)((int)transferBuffer), 0xa, 2);

        unsigned short* screenData = (unsigned short*)transferBuffer;
        for (unsigned short i = 0; i < 0x400; i++) {
            screenData[i] = i;
        }

        CleanInvalidateCacheRange((const void*)(transferBuffer), 0x800);
        LoadToSubBG1ScreenData((const void*)((int)transferBuffer), 0, 0x800);
        memset(transferBuffer, 0x11111111, 0x8000);
        CleanInvalidateCacheRange((const void*)(transferBuffer), 0x8000);
        LoadToSubBG1CharacterData((const void*)((int)transferBuffer), 0, 0x8000);
        void* characterData = *(void**)(staffRollPlayer + 0x40);
        memset(characterData, 0x11111111, 0x8000);
        characterData = *(void**)(staffRollPlayer + 0x40);
        CleanInvalidateCacheRange((const void*)(characterData), 0x8000);

        unsigned short* subBGControl = (unsigned short*)0x4001008;
        subBGControl[0] = (subBGControl[0] & ~3) | 1;
        subBGControl[1] = subBGControl[1] & ~3;
        subBGControl[2] = (subBGControl[2] & ~3) | 2;
        subBGControl[3] = (subBGControl[3] & ~3) | 3;
        unsigned int* mainDisplayControl = (unsigned int*)0x4000000;
        *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | 0x1100;
        unsigned int* subDisplayControl = (unsigned int*)0x4001000;
        *subDisplayControl = (*subDisplayControl & ~0x1f00) | 0x200;

        staffRollPlayer[0x81] = staffRollPlayer[0x81] + 1;
    } else if (step == 3) {
        int loadTaskId = ((BackgroundLoader*)((int)backgroundLoader))->QueueLoadFile((const char*)((int)&data_ov028_021d9aa0), (SafeAllocator*)(0));
        *(int*)(staffRollPlayer + 0x70) = loadTaskId;
        staffRollPlayer[0x81] = staffRollPlayer[0x81] + 1;
    } else if (step == 4) {
        if (((BackgroundLoader*)(backgroundLoader))->GetTaskStatus((int)(*(int*)(staffRollPlayer + 0x70))) != 0) {
            int scriptFile, fileSize;
            ((BackgroundLoader*)(backgroundLoader))->GetLoadedFileByID((int)(*(int*)(staffRollPlayer + 0x70)), (void**)(&scriptFile), (unsigned int*)(&fileSize));
            if (scriptFile != 0 && fileSize != 0) {
                ((SafeAllocator*)(staffRollPlayer + 0x44))->Reset();
                func_ov028_021d98e0(staffRollPlayer, staffRollPlayer + 0x44, scriptFile, fileSize);
            }
            ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(*(int*)(staffRollPlayer + 0x70)));
            *(int*)(staffRollPlayer + 0x70) = -1;
            staffRollPlayer[0x81] = staffRollPlayer[0x81] + 1;
        }
    } else if (step == 5) {
        staffRollPlayer[0x81] = step + 1;
        SetBrightness((GameResources*)gameResources, 0, 0x1e);
    } else if (step == 6) {
        if (IsBrightnessTransitionActive((GameResources*)gameResources) == 0) {
            staffRollPlayer[0x80] = 1;
            staffRollPlayer[0x81] = 0;
        }
    }
}
