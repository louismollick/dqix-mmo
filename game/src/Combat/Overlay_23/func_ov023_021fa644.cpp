#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

extern "C" void* func_ov011_021845f8(void*, int);
extern "C" void* FindMenuTextureNode_ov011_0218466c(void* menu, unsigned short id);

struct Struct_020e03b8;

struct Struct_ov023_021fa644 {
    char unknown_0_[0x49c];
    unsigned char gender_49c_0_ : 1;
};

extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);

struct StringList_020727d8;
extern "C" void ResetStringList_020727d8(struct StringList_020727d8* stringList);

struct Struct_02013fb4;
extern "C" void LoadStringList_020728ac(int, int, struct Struct_02013fb4*, int, int, unsigned short, unsigned char);

struct Struct_ov023_021fa644_2 {
    char unknown_0_[8];
    unsigned short heapId_8_;
    unsigned short textureNodeId_a_;
#if defined(jpn)
    char unknown_c_[0x28 - 0xc];
#else
    char unknown1_c_[0x2c - 0xc];
#endif

    unsigned char genderMode_2c_;
};

// USA: LoadMenuObjectStringList_ov023_021fa644
extern "C" ARM void LoadMenuObjectStringList_ov023_021fa644(Struct_ov023_021fa644_2* object, void* menu, Struct_020e03b8* file, int fileSize) {
#if defined(jpn)
 enum {Enum_ov023_021fa644_336=0x144};
#else
 enum {Enum_ov023_021fa644_336=0x150};
#endif
    if (file == 0 || fileSize == 0) {
        return;
    }
    void* heap = func_ov011_021845f8(menu, object->heapId_8_);
    void* textureNode = FindMenuTextureNode_ov011_0218466c(menu, object->textureNodeId_a_);
    if (heap == 0 || textureNode == 0) {
        return;
    }

    StringList stringList;
    if (stringList.natData_0_.VerifySize(file, fileSize)) {
        stringList.Reset();
        stringList.LoadFromMemory((SafeAllocator*)((char*)heap + 4), file, fileSize);
        stringList.UnknownFunction_020e03f0((char*)object + 0x20);
        return;
    }

    unsigned char genderMode = object->genderMode_2c_;
    int gender = 0;
    if (genderMode == 1) {
        GameState* gameState = GameState::GetInstance();
        int protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
        GameObject* protagonist = gameState->GetPartyMemberByIndex(protagonistIndex);
        if (protagonist != 0) {
            Struct_ov023_021fa644* partyMemberData = *(Struct_ov023_021fa644**)((char*)protagonist + Enum_ov023_021fa644_336);
            gender = partyMemberData->gender_49c_0_;
        }
    } else if (genderMode == 2) {
    } else if (genderMode == 3) {
        gender = 1;
    }

    ResetStringList_020727d8((StringList_020727d8*)((char*)object + 0x20));
    LoadStringList_020728ac((int)((char*)object + 0x20), (int)((char*)heap + 4), (Struct_02013fb4*)file, fileSize, 0, 0, gender);
}
