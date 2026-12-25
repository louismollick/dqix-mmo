#if defined(jpn)
#define R(j,u) (j)
#define data_ov008_0218b490 data_ov008_0218c0f1
#define data_ov014_021896d4 data_ov014_0218a4e4
#define data_ov014_0218981c data_ov014_0218a5fc
#define data_ov015_02193d20 data_ov015_02194850
#define data_ov015_02193fe0 data_ov015_02194b20
#define data_ov015_02194052 data_ov015_02194b92
#define data_ov015_02194078 data_ov015_02194bb8
#define data_ov015_0219415c data_ov015_02194c9c
#define data_ov015_02194160 data_ov015_02194ca0
#define data_ov015_02194167 data_ov015_02194ca7
#define func_ov008_0218aee4 func_ov008_0218bb50
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct Struct_ov014_02184f78 {
    Struct_ov014_02184f78* pNextItem_0_;
};

struct Struct_ov000_0217ab8c {
    char unknown_0_[R(0x20, 0x2c)];
    void* unknown_2c_;
    char unknown_30_[6];
    short cursorTextId_36_;
    unsigned char unknown_38_;
    char unknown_39_;
    unsigned char unknown_3a_;
    char unknown_3b_[5];
};

struct Struct_020974b0 {
    char unknown_0_[0x10];
};

struct Struct_ov014_02186bc8 {
    char unknown_0_[0xa4];
    Struct_020974b0 monsterList_a4_;
    void* pAllocators_b4_;
    Struct_ov014_02184f78* pFirstListItem_b8_;
    Struct_ov014_02184f78* pPageFirstItem_bc_;
    Struct_ov000_0217ab8c* pMenuLayout_c0_;
    void* pBGLayers_c4_;
    void* pTextWindows_c8_;
    void* pCharacterData_cc_;
    short* pCursorTextId_d0_;
    void* pMetatiles_d4_;
    void* pSpriteList_d8_;
    void* pMonsterListEntries_dc_;
    char stringList_e0_[0x18];
    char spriteSet_f8_[0x54];
    char keyRepeat_14c_[0xc];
    unsigned short unknown_158_;
    unsigned char unknown_15a_;
    char unknown_15b_;
    int unknown_15c_;
    int cursorResult_160_;
    int unknown_164_;
    int loadTaskId_168_;
    int bgLoadTaskId_16c_;
    short activeWindowId_170_;
    short unknown_172_;
    short unknown_174_;
    short nameCursorTextId_176_;
    short previousCursorTextId_178_;
    unsigned char state_17a_;
    unsigned char stateStep_17b_;
    unsigned char bgLoadStep_17c_;
    signed char family_17d_;
    unsigned char flags_17e_;
    bool unknown_17f_;
    short totalMonsterCount_180_;
    short unknown_182_[8];
};

typedef void (Struct_ov014_02186bc8::*Type_0207fc6c)();

struct Struct_ov014_02186bc8_2;
struct MenuLayout_0207fc6c;
struct Struct_ov014_02186bc8_3;

extern "C" void func_ov014_02186df0(Struct_ov014_02186bc8_2*);
extern "C" void UpdateMenuLayoutWindows_0207fc6c(MenuLayout_0207fc6c*, int);
extern "C" short CountDefeatedMonsterListItems_ov014_021874f8(Struct_ov014_02186bc8_3*);
extern "C" void ClearMenuLayoutWindowHighlights_020804fc(void*, int);

extern "C" {
bool IsLocalWirelessHostDisconnected_ov017_021959b4();
void UpdateKeyRepeat_02081f20(void* keyRepeat, int elapsedFrames);
int UpdateMenuLayoutCursor_020800fc(Struct_ov000_0217ab8c* menuLayout, short* cursorTextId, short currentTextId, unsigned short key, unsigned char, bool);
void OpenMenuLayoutWindow_020813ec(Struct_ov000_0217ab8c* menuLayout, short windowId);
void UpdateMonsterPage_ov014_02184700(Struct_ov014_02186bc8* monsterPage);
void LoadDefeatedMonsterListBG_ov014_021886f8(Struct_ov014_02186bc8* defeatedMonsterList);
}

extern unsigned int data_ov014_0218981c;
extern Type_0207fc6c gNullMemberFunctionPointer_020e6d5c;
extern Type_0207fc6c data_ov014_021896d4[7];
extern Type_0207fc6c data_ov014_021896d4_dup[7];

// USA: func_ov014_02186bc8
extern "C" ARM bool func_ov014_02186bc8(Struct_ov014_02186bc8* arg0, int arg1)
{
    if (arg1 == 0)
        arg1 = 1;
    arg0->unknown_164_ = arg1;
    if (IsLocalWirelessHostDisconnected_ov017_021959b4())
        func_ov014_02186df0((Struct_ov014_02186bc8_2*)arg0);
    if (arg0->state_17a_ != 0)
    {
        UpdateMenuLayoutWindows_0207fc6c((MenuLayout_0207fc6c*)arg0->pMenuLayout_c0_, arg0->unknown_164_);
        if (arg0->pCursorTextId_d0_ != NULL)
        {
            UpdateKeyRepeat_02081f20(arg0->keyRepeat_14c_, arg0->unknown_164_);
            arg0->previousCursorTextId_178_ = *arg0->pCursorTextId_d0_;
            bool var0 = false;
            if (arg0->state_17a_ == 4)
                var0 = CountDefeatedMonsterListItems_ov014_021874f8((Struct_ov014_02186bc8_3*)arg0) > 16;
            arg0->cursorResult_160_ = UpdateMenuLayoutCursor_020800fc(arg0->pMenuLayout_c0_, arg0->pCursorTextId_d0_, arg0->previousCursorTextId_178_, arg0->unknown_158_, arg0->unknown_15a_, var0);
            arg0->pMenuLayout_c0_->cursorTextId_36_ = *arg0->pCursorTextId_d0_;
            if (arg0->cursorResult_160_ != 0)
                ClearMenuLayoutWindowHighlights_020804fc(arg0->pMenuLayout_c0_, arg0->activeWindowId_170_);
            if (arg0->previousCursorTextId_178_ != *arg0->pCursorTextId_d0_)
                OpenMenuLayoutWindow_020813ec(arg0->pMenuLayout_c0_, arg0->activeWindowId_170_);
        }
    }
    UpdateMonsterPage_ov014_02184700(arg0);
    LoadDefeatedMonsterListBG_ov014_021886f8(arg0);

    if (!(data_ov014_0218981c & 1))
    {
        data_ov014_021896d4_dup[6] = gNullMemberFunctionPointer_020e6d5c;
        data_ov014_0218981c |= 1;
    }
    if (data_ov014_021896d4[arg0->state_17a_] == NULL)
        return true;
    (arg0->*data_ov014_021896d4[arg0->state_17a_])();
    return false;
}
