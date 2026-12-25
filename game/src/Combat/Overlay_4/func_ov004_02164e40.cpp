#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "NitroSDK/Memory.h"

extern "C" int GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" void* FindMenuObjectById_ov023_021f6880(void*, int);
extern "C" int func_ov023_021f6f10(void*);

struct MenuGrid_ov004_021549e4_2 {
    char unknown_0_[0x28];
    unsigned short cursorRow_28_;
};
extern "C" unsigned int GetMenuGridCursorRow_ov023_021f9bb0(struct MenuGrid_ov004_021549e4_2* grid);

struct MessageString_02046574 { char text_0_[0x40]; };
struct Struct_02046574_2 {
    char unknown_0_[0x4ac];
    struct MessageString_02046574 messageStrings_4ac_[16];
};
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
extern "C" void func_020464e8(char* arg0, int arg1, char* arg2);

extern unsigned char* gTreasureMapScreen_ov004_02171010;

// USA: func_ov004_02164e40
extern "C" ARM int func_ov004_02164e40(void* arg0) {
    void* var0 = (void*)GetMessageWindow_020421a0();
    ClearMessageParams_02046380(var0);

    GameState* var1 = GameState::GetInstance();
    GetProtagonistObjectIndex_020100a8(var1);
    GameObject* var2 = var1->GetUnknownGameObject();

    void* var3 = FindMenuObjectById_ov023_021f6880(GetMenuObjectList_ov011_021849c8(arg0), 0xa);
    if (!var3) return 0;
    if (func_ov023_021f6f10(var3) != 7) return 0;

    unsigned int var4 = GetMenuGridCursorRow_ov023_021f9bb0((struct MenuGrid_ov004_021549e4_2*)var3);

    char var19[0x40];
    VectorizedMemset(var19, 0, 0x40);

    unsigned char* var20 = gTreasureMapScreen_ov004_02171010;
    unsigned int var21 = var4 * 0x1c4;
    unsigned char* var22 = var20 + 0xad5;
    var22 = var22 + var21;
    unsigned char var23 = *var22;
    if (var23 == 1) {
        char* var24 = (char*)var20 + 0xb20;
        var24 = var24 + var21;
        strcpy(var19, var24 + 0x63);
    } else if (var23 == 2) {
        char* var25 = (char*)var20 + 0xb20;
        var25 = var25 + var21;
        strcpy(var19, var25 + 0xf8);
    }

    if (var2) {
        char* var26 = (char*)var2->baseStats_;
        SetMessageString_02046574((struct Struct_02046574_2*)var0, 0, var26);
    }
    func_020464e8((char*)var0, 0, var19);
    return 0;
}
