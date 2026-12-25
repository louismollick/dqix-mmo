#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Graphics/BGLayer.h"
#include "Resource/StringList.h"

extern "C" unsigned short GetSubBGVRAMBanks(void);
extern "C" unsigned short GetSubObjVRAMBanks(void);

struct BGControlSave_02074b64;
extern "C" void SaveSubBGControl_02074b64(struct BGControlSave_02074b64* save);

struct TextWindowManager_0205cfd4;
extern "C" void InitTextWindowManager_0205cfd4(struct TextWindowManager_0205cfd4* windowManager);

struct StringTable_0201099c_14;

struct BGLayer_02020cb8;

extern "C" void InitTextWindow_0204c684(void*);

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);

struct Struct_ov023_021e71a0;
extern "C" void func_ov023_021e71a0(struct Struct_ov023_021e71a0* arg0);

// USA: InitPlayerInfoPanel_ov023_021e7220
extern "C" ARM void InitPlayerInfoPanel_ov023_021e7220(void* panel, int page) {
#if defined(jpn)
 enum {Enum_ov023_021e7220_1550=0x604};
#else
 enum {Enum_ov023_021e7220_1550=0x60e};
#endif
    ((SafeAllocator*)((char*)panel + 0x0))->ResetAllocatorPointer();
    ((SafeAllocator*)((char*)panel + 0x14))->ResetAllocatorPointer();
    ((SafeAllocator*)((char*)panel + 0x28))->ResetAllocatorPointer();
    GameState* gameState = GameState::GetInstance();
    *(int*)((char*)panel + 0x3c) = page;
    *(int*)((char*)panel + 0x40) = GetSubBGVRAMBanks();
    *(int*)((char*)panel + 0x44) = GetSubObjVRAMBanks();
    *(int*)((char*)panel + 0x48) = (*(unsigned int*)0x4001000 & 0x1f00) >> 8;
    *(unsigned char*)((char*)panel + 0x74) = 0;
    *(unsigned char*)((char*)panel + 0x75) = 0;
    SaveSubBGControl_02074b64((struct BGControlSave_02074b64*)((char*)panel + 0x64));
    InitTextWindowManager_0205cfd4((struct TextWindowManager_0205cfd4*)((char*)panel + 0x78));
    ((StringList*)((StringTable_0201099c_14*)((char*)panel + 0x4c)))->Reset();
    for (int i = 0; i < 2; i++) {
        ((BGLayer*)((struct BGLayer_02020cb8*)((char*)panel + 0x134 + i * 0x20)))->Reset();
    }
    for (int i = 0; i < 5; i++) {
        InitTextWindow_0204c684((char*)panel + 0x174 + i * 0xe0);
    }
    *(int*)((char*)panel + 0x5d4) = 0;
    *(int*)((char*)panel + 0x5d8) = 0;
    *(int*)((char*)panel + 0x5dc) = 0;
    *(int*)((char*)panel + 0x5e0) = 0;
    *(int*)((char*)panel + 0x5e4) = -1;
    *(int*)((char*)panel + 0x5ec) = 0;
    *(int*)((char*)panel + 0x5e8) = 0;
    *(int*)((char*)panel + 0x5f0) = GetProtagonistObjectIndex_020100a8(gameState);
    *(int*)((char*)panel + 0x5f4) = 0;
    *(int*)((char*)panel + 0x5f8) = 0;
    *(int*)((char*)panel + 0x5fc) = 0;
    *(int*)((char*)panel + 0x600) = 0;
#if !defined(jpn)
    *(int*)((char*)panel + 0x604) = 0;
    *(int*)((char*)panel + 0x608) = 0;
    *(unsigned char*)((char*)panel + 0x60c) = 0;
    *(unsigned char*)((char*)panel + 0x60d) = 0;
#endif
    func_ov023_021e71a0((struct Struct_ov023_021e71a0*)((char*)panel + Enum_ov023_021e7220_1550));
}
