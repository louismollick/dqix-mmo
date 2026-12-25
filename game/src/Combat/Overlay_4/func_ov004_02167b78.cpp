#include <globaldefs.h>

#if defined(jpn)
#define func_ov004_02167b78 func_ov004_02168074
#endif
#include "GameState/GameState.h"
#include "std_library_functions.h"

extern "C" void GetMiniMedalProgress_ov004_0216794c(short* handedInCount, short* ownedCount, short* neededCount, char* hasEnoughMedals, int* nextRewardIndex);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ClearMessageParams_02046380(void* window);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
#if defined(jpn)
struct ItemTable_0201099c_10;
struct ItemData_0201099c_9;
extern "C" ItemData_0201099c_9* FindItemData_020dedd0(ItemTable_0201099c_10*, int);
extern "C" ItemTable_0201099c_10* FindMenuItemTable_ov004_02167908(void* menu, int id);
#else
extern "C" int FindMenuItemTable_ov004_02167908(void* menu, int id);
#endif
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" void* InitNoun_020e46c4(void* noun);
extern "C" void func_020dcf7c(int arg0, void* arg1);

struct Struct_ov004_02170010_2 {
    short unknown_0_;
    short unknown_2_;
};
extern struct Struct_ov004_02170010_2 gMiniMedalRewards_ov004_02170010[];

struct Struct_ov004_02167b78 {
    void* unknown_0_;
    void* unknown_4_;
    unsigned int unknown_8_;
};
struct Struct_ov004_02171024 {
    void* unknown_0_;
    struct Struct_ov004_02167b78* unknown_4_;
    void* unknown_8_;
};
extern struct Struct_ov004_02171024 gItemNounBuffers_ov004_02171024;

struct Struct_ov004_02167b78_2 {
    char unknown_0_;
    short unknown_2_;
    short unknown_4_;
    short unknown_6_;
    int unknown_8_;
};

// USA: func_ov004_02167b78
extern "C" ARM int func_ov004_02167b78(void* arg0, struct Struct_ov004_02170010_2* arg1) {
    struct Struct_ov004_02167b78_2 var0;
    GetMiniMedalProgress_ov004_0216794c(&var0.unknown_6_, &var0.unknown_4_, &var0.unknown_2_, &var0.unknown_0_, &var0.unknown_8_);

    int var1 = (short)(var0.unknown_6_ + var0.unknown_4_);
    if (var1 > 0x50) var1 = 0x50;

    void* var2 = (void*)GetMessageWindow_020421a0();
    ClearMessageParams_02046380(var2);

    GameObject* var3 = GameState::GetInstance()->GetUnknownGameObject();
    if (var3 != 0) {
        SetMessageString_02046574((struct Struct_02046574_2*)var2, 0, var3->baseStats_->unk);
    }

#if defined(jpn)
    ItemTable_0201099c_10* var4 = FindMenuItemTable_ov004_02167908(arg0, 5);
#else
    int var4 = FindMenuItemTable_ov004_02167908(arg0, 5);
#endif

    SetMessageNumber_020465c0((struct MessageWindow_020465c0*)var2, 0, var0.unknown_6_);
    SetMessageNumber_020465c0((struct MessageWindow_020465c0*)var2, 1, var0.unknown_4_);
    SetMessageNumber_020465c0((struct MessageWindow_020465c0*)var2, 2, var0.unknown_2_);
    SetMessageNumber_020465c0((struct MessageWindow_020465c0*)var2, 3, var1);

    if (var4 != 0) {
        if (arg1 == 0) {
            int var5 = var0.unknown_8_;
            if (var5 >= 0) {
                arg1 = &gMiniMedalRewards_ov004_02170010[var5];
            }
        }
        if (arg1 != 0) {
#if defined(jpn)
            ItemData_0201099c_9* var6 = FindItemData_020dedd0(var4, arg1->unknown_2_);
            if (var6 != 0) {
                SetMessageString_02046574((struct Struct_02046574_2*)var2, 1, *(char**)((char*)var6 + 4));
            }
#else
            if (gItemNounBuffers_ov004_02171024.unknown_4_ != 0 && gItemNounBuffers_ov004_02171024.unknown_0_ != 0 && gItemNounBuffers_ov004_02171024.unknown_8_ != 0) {
                InitNoun_020e46c4(gItemNounBuffers_ov004_02171024.unknown_4_);
                gItemNounBuffers_ov004_02171024.unknown_4_->unknown_0_ = gItemNounBuffers_ov004_02171024.unknown_0_;
                gItemNounBuffers_ov004_02171024.unknown_4_->unknown_4_ = gItemNounBuffers_ov004_02171024.unknown_8_;
                memset(gItemNounBuffers_ov004_02171024.unknown_0_, 0, 0x80);
                memset(gItemNounBuffers_ov004_02171024.unknown_8_, 0, 0x80);
            }
            func_020dcf7c(arg1->unknown_2_, gItemNounBuffers_ov004_02171024.unknown_4_);
            *(void**)((char*)var2 + 0x18) = gItemNounBuffers_ov004_02171024.unknown_4_;
#endif
            SetMessageNumber_020465c0((struct MessageWindow_020465c0*)var2, 2, arg1->unknown_0_);
        }
    }
    return 0;
}
