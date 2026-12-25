#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov006_02157d7c_16 = 8, Enum_ov006_02157d7c_2786 = 0x962, Enum_ov006_02157d7c_168 = 0xa0, Enum_ov006_02157d7c_54 = 0x2a };
#else
enum { Enum_ov006_02157d7c_16 = 0x10, Enum_ov006_02157d7c_2786 = 0xae2, Enum_ov006_02157d7c_168 = 0xa8, Enum_ov006_02157d7c_54 = 0x36 };
#endif

struct MenuLayout_0207fc6c;
struct MenuLayout_0207fdcc_2;
struct YesNoWindow_020e28dc;
struct YesNoWindow_020e263c_2;

extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void func_ov006_021585ac(void* arg0);
extern "C" int IsJinglePlaying_0209ca2c(void* manager);
extern char gMusicManager_02109bf4[];
extern "C" void func_ov006_021549ac(void* arg0, int arg1);
extern "C" void UpdateMenuLayoutWindows_0207fc6c(struct MenuLayout_0207fc6c* menuLayout, int ticks);
extern "C" void TypeKrakPotMessage_ov006_0215a00c(void* menu, int arg1);
extern "C" int IsKrakPotAnyInputPressed_ov006_02158c70();
extern "C" void CloseMenuLayoutWindow_0207fdcc(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" unsigned short UpdateKeyRepeat_02081f20(void* keyRepeat, int elapsedFrames);
extern "C" int UpdateMenuLayoutCursor_020800fc(void* menuLayout, short* cursorTextId, short currentTextId, unsigned short key, unsigned char keyEvent, int hasPages);
extern "C" int ClearMenuLayoutWindowHighlights_020804fc(void* menuLayout, int windowId);
extern "C" int OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);
extern "C" void UpdateYesNoWindow_020e263c(struct YesNoWindow_020e263c_2* yesNoWindow, int ticks);

typedef int (*Type_ov006_02157d7c)(void* self);

struct Struct_ov006_02157d7c {
    char unknown_0_[Enum_ov006_02157d7c_16];
    void* pKrakPotMainScreen_10_;
    void* pMenuLayout_14_;
    void* pYesNoWindow_18_;
    char unknown_1c_[0x44 - 0x1c];
    short* pCursorTextId_44_;
    char unknown_48_[0x9c - 0x48];
    char keyRepeat_9c_[0xa8 - 0x9c];
    unsigned short unknown_a8_;
    unsigned char unknown_aa_;
    char unknown_ab_[0x300 - Enum_ov006_02157d7c_168 - 3];
    char unknown_300_[0x34c - 0x300];
    int tickCount_34c_;
    int cursorFlags_350_;
    char unknown_354_[0x38f - 0x354];
    unsigned char state_38f_;
    unsigned char step_390_;
    char unknown_391_[0x42c - 0x391];
    signed char blinkTimer_42c_;
    char unknown_42d_[0x42f - 0x42d];
    unsigned char isJinglePlaying_42f_;
    char unknown_430_[0x433 - 0x430];
    unsigned char isCloseRequested_433_;
};

typedef void (Struct_ov006_02157d7c::*Type_02015554)();
struct Struct_ov006_021601fc { Type_02015554 stateMethods_0_[14]; };
extern struct Struct_ov006_021601fc data_ov006_021601fc;
extern Type_02015554 gNullMemberFunctionPointer_020e6d5c;
extern int data_ov006_02160398;

// USA: UpdateKrakPotMenu_ov006_02157d7c
extern "C" ARM int UpdateKrakPotMenu_ov006_02157d7c(struct Struct_ov006_02157d7c* menu, int tickCount)
{
    menu->tickCount_34c_ = tickCount;
    if (IsLocalWirelessHostDisconnected_ov017_021959b4() != 0)
        func_ov006_021585ac(menu);

    if ((*(unsigned short*)((char*)menu + 0x300 + 0x94) & 0x200) == 0)
    {
        if (menu->isCloseRequested_433_ != 0)
        {
            if (menu->pCursorTextId_44_ != 0)
                *menu->pCursorTextId_44_ = -1;
            menu->pCursorTextId_44_ = 0;
            menu->state_38f_ = 0xc;
            menu->step_390_ = 0;
            menu->isCloseRequested_433_ = 0;
        }
    }

    unsigned int state = menu->state_38f_;
    if (((state <= 4) ? 1 : 0) > state)
    {
    }
    else
    {
        menu->blinkTimer_42c_ = (signed char)(((signed char*)((char*)menu + 0x400))[0x2c] + tickCount);
        menu->blinkTimer_42c_ = (signed char)(((signed char*)((char*)menu + 0x400))[0x2c] & 0x3f);
    }

    if (IsJinglePlaying_0209ca2c(gMusicManager_02109bf4) == 0)
        menu->isJinglePlaying_42f_ = 0;

    func_ov006_021549ac(menu->pKrakPotMainScreen_10_, tickCount);

    MenuLayout_0207fc6c* menuLayout = (MenuLayout_0207fc6c*)menu->pMenuLayout_14_;
    if (menuLayout != 0)
        UpdateMenuLayoutWindows_0207fc6c(menuLayout, tickCount);

    if (*(short*)((char*)menu + 0x300 + 0x7e) >= 0)
    {
        menu->blinkTimer_42c_ = 0;
        TypeKrakPotMessage_ov006_0215a00c(menu, 0);
        return 0;
    }

    if (*(unsigned short*)((char*)menu + 0x300 + 0x94) & 0x100)
    {
        if (((Type_ov006_02157d7c)IsKrakPotAnyInputPressed_ov006_02158c70)(menu) != 0)
        {
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menuLayout, 0);
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menuLayout, 1);
            *(unsigned short*)((char*)menu + 0x300 + 0x94) &= ~0x100;
        }
        return 0;
    }

    if (*(unsigned short*)((char*)menu->pKrakPotMainScreen_10_ + Enum_ov006_02157d7c_2786) & 0x380)
    {
        menu->blinkTimer_42c_ = 0;
        return 0;
    }

    if (menu->pCursorTextId_44_ != 0)
    {
        UpdateKeyRepeat_02081f20(menu->keyRepeat_9c_, tickCount);
        *(short*)((char*)menu + 0x300 + 0x5e) = *menu->pCursorTextId_44_;
        menu->cursorFlags_350_ = UpdateMenuLayoutCursor_020800fc(menuLayout, menu->pCursorTextId_44_, *(short*)((char*)menu + 0x300 + 0x5e),
                                   *(unsigned short*)((char*)menu + Enum_ov006_02157d7c_168),
                                   *(unsigned char*)((char*)menu + Enum_ov006_02157d7c_168 + 2),
                                   (*(unsigned short*)((char*)menu + 0x300 + 0x94) & 4) != 0);
        *(short*)((char*)menuLayout + Enum_ov006_02157d7c_54) = *menu->pCursorTextId_44_;
        if (menu->cursorFlags_350_ != 0)
            ClearMenuLayoutWindowHighlights_020804fc(menuLayout, *(short*)((char*)menu + 0x300 + 0x6e));
        if (*(short*)((char*)menu + 0x300 + 0x5e) != *menu->pCursorTextId_44_)
            OpenMenuLayoutWindow_020813ec(menuLayout, *(short*)((char*)menu + 0x300 + 0x6e));
    }

    if (menu->pYesNoWindow_18_ != 0)
    {
        if (IsYesNoWindowOpen_020e28dc((struct YesNoWindow_020e28dc*)menu->pYesNoWindow_18_) != 0)
            UpdateYesNoWindow_020e263c((struct YesNoWindow_020e263c_2*)menu->pYesNoWindow_18_, menu->tickCount_34c_);
    }

    if ((data_ov006_02160398 & 1) == 0)
    {
        data_ov006_021601fc.stateMethods_0_[13] = gNullMemberFunctionPointer_020e6d5c;
        data_ov006_02160398 |= 1;
    }

    if (data_ov006_021601fc.stateMethods_0_[menu->state_38f_] == 0)
        return 1;

    (menu->*data_ov006_021601fc.stateMethods_0_[menu->state_38f_])();
    return 0;
}
