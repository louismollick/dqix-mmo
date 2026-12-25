#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/TreasureMapMetadata.h"
#include "Grotto/Main/DetailedTreasureMapData.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


#if defined(jpn)
enum { Enum_ov004_02164738_2292 = 0x9f4, Enum_ov004_02164738_2299 = 0x9fb, Enum_ov004_02164738_2320 = 0xa10, Enum_ov004_02164738_6399 = 0x19ff, Enum_ov004_02164738_452 = 0x1e4, Enum_ov004_02164738_1246 = 0x29e, Enum_ov004_02164738_2402 = 0x790 };
#else
enum { Enum_ov004_02164738_2292 = 0x8f4, Enum_ov004_02164738_2299 = 0x8fb, Enum_ov004_02164738_2320 = 0x910, Enum_ov004_02164738_6399 = 0x18ff, Enum_ov004_02164738_452 = 0x1c4, Enum_ov004_02164738_1246 = 0x4de, Enum_ov004_02164738_2402 = 0x962 };
#endif

struct Struct_020263e4;
struct Struct_02011930;

extern "C" int SetTreasureMaps_020ac734(void* treasureMaps);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void FreeTreasureMapInfoCharacterData_020263e4(Struct_020263e4* display);
extern "C" void SetTreasureMapInfoVisible_02026418(unsigned char* display, unsigned char isVisible);
extern "C" void RestartMapDisplay_020dc2d0(int modeOverride);
extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void FreeTreasureMapLanguageData_020a39d8(SafeAllocator* allocator);
extern "C" unsigned char GetTreasureMapRequest_02011930(void* gameState, struct Struct_02011930* mapRequest, void* discoveredBy, void* clearedBy);
extern "C" void* func_0205ec34(void);
extern "C" int RunTrigger_020649b0(void* flagManager, int triggerType, void* triggerResult);
extern "C" void RunDeferredTriggerActions_0206f81c(void* triggerResult);
extern "C" int func_0201b5d8(int arg0);
extern "C" void DisableInputForDuration_020e1154(void* durationMs);
extern "C" void func_020118fc(void* arg0);
extern "C" void func_020119e8(void* arg0);
extern "C" void ClearPendingMapName_02011ad4(char* gameState);
extern "C" int GetMessageWindow_020421a0(void);

extern char* gTreasureMapScreen_ov004_02171010;

struct Struct_ov004_02164738 {
    unsigned char mapCount_0_;
    TreasureMapMetadata maps_2_[99];
};

// USA: CloseTreasureMapScreen_ov004_02164738
extern "C" ARM int CloseTreasureMapScreen_ov004_02164738(void* menu) {
    char triggerResult[0x34];
    Struct_ov004_02164738 treasureMaps;
    int i;

    treasureMaps.mapCount_0_ = *(unsigned char*)(gTreasureMapScreen_ov004_02171010 + 0x1000 + Enum_ov004_02164738_2292);
    for (i = 0; i < 99; i++) {
        VectorizedInvertedMemcpy(gTreasureMapScreen_ov004_02171010 + i * sizeof(TreasureMapMetadata), &treasureMaps.maps_2_[i], sizeof(TreasureMapMetadata));
    }
    SetTreasureMaps_020ac734(&treasureMaps);

    GameState* gameState = GameState::GetInstance();
    char* zone3D = (char*)GetZone3D_02012fe4();
    GameResources* gameResources = GetGameResources();
    unsigned char* subScreenDisplay = (unsigned char*)gameResources->unknown_ptr_36d0;
    gameResources->unknown_41c8[0x42e0 - 0x41c8] = *(unsigned char*)(gTreasureMapScreen_ov004_02171010 + 0x1000 + Enum_ov004_02164738_2299);
    FreeTreasureMapInfoCharacterData_020263e4((Struct_020263e4*)subScreenDisplay);
    SetTreasureMapInfoVisible_02026418(subScreenDisplay, 0);
    *(int*)(subScreenDisplay + 0x14) = *(int*)(gTreasureMapScreen_ov004_02171010 + 0x1000 + Enum_ov004_02164738_2320);
    strcpy(zone3D + 0x26, gTreasureMapScreen_ov004_02171010 + Enum_ov004_02164738_6399);
    gameResources->allocator_array_38[12].Reset();
    RestartMapDisplay_020dc2d0(0);

    for (i = 0; i < 8; i++) {
        ((DetailedTreasureMapData*)(gTreasureMapScreen_ov004_02171010 + 0xad4 + i * Enum_ov004_02164738_452))->BlankFunction();
    }

    char* heap = (char*)func_ov011_021845f8(menu, 0);
    if (heap != NULL && gTreasureMapScreen_ov004_02171010 != NULL) {
        ((SafeAllocator*)(heap + 4))->Free(gTreasureMapScreen_ov004_02171010);
        gTreasureMapScreen_ov004_02171010 = NULL;
        FreeTreasureMapLanguageData_020a39d8((SafeAllocator*)(heap + 4));
    }

    if (GetTreasureMapRequest_02011930(gameState, NULL, NULL, NULL) != 0) {
        if (*((unsigned char*)gameState + 0x6000 + Enum_ov004_02164738_1246) != 0) {
            if (RunTrigger_020649b0(func_0205ec34(), 0x1b, triggerResult)) {
                RunDeferredTriggerActions_0206f81c(triggerResult);
            }
        }
        if (func_0201b5d8(*(unsigned short*)zone3D)) {
            DisableInputForDuration_020e1154((void*)0x7d0);
        }
    }

    func_020118fc(gameState);
    func_020119e8(gameState);
    ClearPendingMapName_02011ad4((char*)gameState);
    *(unsigned char*)(GetMessageWindow_020421a0() + 0x1000 + Enum_ov004_02164738_2402) = 0;
    return 0;
}
