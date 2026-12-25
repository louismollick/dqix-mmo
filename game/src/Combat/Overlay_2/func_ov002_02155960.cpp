#include <globaldefs.h>
#include <GameState/GameState.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct Struct_ov002_02155960_2;
struct Struct_ov002_02155960_3;
struct Struct_0201079c;
struct Struct_0201079c_2;

struct Struct_ov002_02155960_4 {
    unsigned char unknown_0_[0xc5];
    unsigned char flags_c5_;
};

struct Struct_ov002_02155960_5 {
    unsigned char unknown_0_[RG(0x998, 0x868)];
    int isOpen_998_;
    int unknown_99c_;
    int messageState_9a0_;
};

struct Struct_ov002_02155960_6 {
    unsigned int unknown_0_;
    unsigned char touchCursor_4_[0xba4];
    unsigned char partyStatsCache_ba8_[RG(0x130, 0xa0)];
};

class Struct_ov002_02155960_7 {
public:
    unsigned int unknown_0_;
    union {
        Struct_0201079c* unknown_0_;
        Struct_0201079c_2* unknown1_0_;
    } pYesNoWindow_4_;
    unsigned char unknown_8_[RG(0x48, 0x30)];
    unsigned char itemInfoPanel_50_[RG(0x864, 0x7e0)];
    unsigned char wholePartyView_8b4_[RG(0x614, 0x608)];
    Struct_ov002_02155960_6 windowManager_ec8_;
    int ticks_1ba0_;
    unsigned char unknown_1ba4_[0x14];
    int activeWindowId_1bb8_;
    int nextWindowId_1bbc_;
    int step_1bc0_;
    int unknown_1bc4_;
    int cursorChange_1bc8_;
    int isLinkedRedrawPending_1bcc_;
    unsigned char unknown_1bd0_[0x44];
    unsigned short handoverCursorIndex_1c14_;
    unsigned char unknown_1c16_[0x1a];
    unsigned char isItemRequestPending_1c30_;
    unsigned char unknown_1c31_[RG(0x92, 0x8e)];
    unsigned char isWholePartyViewActive_1cc3_;
    unsigned char hasPartyStatsChanged_1cc4_;
    unsigned char unknown_1cc5_[RG(0x7a3, 0x70f)];
    void* pAccoladeDisplay_2468_;
    unsigned char unknown_246c_[0x10];
    unsigned int flags_247c_;
    unsigned char unknown_2480_[5];
    unsigned char isItemHandover_2485_;
    unsigned char unknown_2486_;
    unsigned char handoverEndStep_2487_;
};

typedef void (Struct_ov002_02155960_7::*Type_ov002_02155960)();
struct Struct_ov002_02155960 {
    unsigned char unknown_0_[0x34];
};

extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4();
extern "C" void func_ov002_02155024(unsigned char*);
extern "C" int GetMessageWindow_020421a0();
extern "C" void UpdatePlayerInfoPanel_ov023_021e7404(void*, int);
extern "C" void UpdateMenuItemInfoPanel_ov002_02156178(unsigned char*);
extern "C" void UpdateAccoladeDisplay_ov023_021eb43c(void*);
extern "C" int func_ov002_02154c30(void*);
extern "C" void RebuildWindowsOnPartyStatsChange_ov002_0215b648(unsigned char*);
extern "C" void QueueMenuTableLoads_ov002_02156bc8(Struct_ov002_02155960_7*);
extern "C" void BuildLoadedMenuTables_ov002_02156c7c(Struct_ov002_02155960_7*);
extern "C" void UpdateMenuFontReload_ov002_021561b0(Struct_ov002_02155960_7*);
extern "C" Struct_ov002_02155960_4* GetCursorTextWindow_0205d8c4(Struct_ov002_02155960_2*);
extern "C" int IsTextWindowReady_0204c7cc(unsigned char*);
extern "C" void SetMenuCursorTouchedIndex_0205bc24(void*, int);
extern "C" int IsYesNoWindowOpen_020e28dc(Struct_0201079c*);
extern "C" void UpdateYesNoWindow_020e263c(Struct_0201079c_2*, int);
extern "C" int UpdateTextWindowManager_0205d0e0(Struct_ov002_02155960_2*, int);
extern "C" int IsCancelPressed_ov002_02161b48(char*, int);
extern "C" void* func_0205ec34();
extern "C" int RunTrigger_020649b0(void*, int, void*);
extern "C" void RunDeferredTriggerActions_0206f81c(void*);
extern "C" void CloseItemInfoPanel_ov023_021dca88(void*);
extern "C" void SavePartyTrickSlots_ov002_0215aa14(char*);
extern "C" int GetStoryChapter_0201079c(char*);
extern "C" void SetTextWindowVisible_0205def8(Struct_ov002_02155960_3*, int, int);
extern "C" void SetTextWindowPalette_0205deb4(Struct_ov002_02155960_2*, int, int);
extern "C" void func_ov002_0215bba8(Struct_ov002_02155960_7*);
extern unsigned int data_ov002_0216d3a8;
extern Type_ov002_02155960 gNullMemberFunctionPointer_020e6d5c;
extern Type_ov002_02155960 gFieldMenuWindowUpdateMethods_ov002_0216cd74[RG(44, 47)];

static inline Struct_ov002_02155960_6* inline_ov002_02155960(Struct_ov002_02155960_7* arg0) { SDK_NULL_ASSERT(arg0); return &arg0->windowManager_ec8_; }

// USA: UpdateFieldMenu_ov002_02155960
extern "C" ARM int UpdateFieldMenu_ov002_02155960(Struct_ov002_02155960_7* menu, int ticks) {
    if (IsLocalWirelessHostDisconnected_ov017_021959b4() != 0)
        func_ov002_02155024((unsigned char*)menu);
    Struct_ov002_02155960_5* messageWindow = (Struct_ov002_02155960_5*)GetMessageWindow_020421a0();
    menu->ticks_1ba0_ = ticks;
    if (menu->isWholePartyViewActive_1cc3_ != 0)
        UpdatePlayerInfoPanel_ov023_021e7404(menu->wholePartyView_8b4_, menu->ticks_1ba0_);
    UpdateMenuItemInfoPanel_ov002_02156178((unsigned char*)menu);
    if (menu->pAccoladeDisplay_2468_ != 0)
        UpdateAccoladeDisplay_ov023_021eb43c(menu->pAccoladeDisplay_2468_);
    if (menu->activeWindowId_1bb8_ != 0) {
        menu->hasPartyStatsChanged_1cc4_ = 0;
        menu->hasPartyStatsChanged_1cc4_ = func_ov002_02154c30(menu->windowManager_ec8_.partyStatsCache_ba8_);
        RebuildWindowsOnPartyStatsChange_ov002_0215b648((unsigned char*)menu);
        if ((menu->flags_247c_ & 0x20) == 0) {
            QueueMenuTableLoads_ov002_02156bc8(menu);
            BuildLoadedMenuTables_ov002_02156c7c(menu);
        }
        UpdateMenuFontReload_ov002_021561b0(menu);
        Struct_ov002_02155960_4* textWindow = GetCursorTextWindow_0205d8c4((Struct_ov002_02155960_2*)&menu->windowManager_ec8_);
        if (textWindow != 0 && IsTextWindowReady_0204c7cc((unsigned char*)textWindow) != 0 && (textWindow->flags_c5_ & 2) == 0)
            SetMenuCursorTouchedIndex_0205bc24(inline_ov002_02155960(menu)->touchCursor_4_, -1);
        if (menu->pYesNoWindow_4_.unknown_0_ != 0 && IsYesNoWindowOpen_020e28dc(menu->pYesNoWindow_4_.unknown_0_) != 0) {
            UpdateYesNoWindow_020e263c(menu->pYesNoWindow_4_.unknown1_0_, menu->ticks_1ba0_);
        } else {
            menu->cursorChange_1bc8_ = UpdateTextWindowManager_0205d0e0((Struct_ov002_02155960_2*)&menu->windowManager_ec8_, menu->ticks_1ba0_);
        }
    }
    if (menu->isItemHandover_2485_ != 0) {
        if ((menu->activeWindowId_1bb8_ == 4 && menu->step_1bc0_ == 1 && IsCancelPressed_ov002_02161b48((char*)menu, 1) != 0) ||
                g_keyManager.TestKeysPressed(0x800) != 0) {
            if (messageWindow->isOpen_998_ == 0)
                menu->handoverEndStep_2487_ = 1;
        }
        if (menu->handoverEndStep_2487_ == 1) {
            Struct_ov002_02155960 triggerResult;
            if (RunTrigger_020649b0(func_0205ec34(), 0x16, &triggerResult) != 0)
                RunDeferredTriggerActions_0206f81c(&triggerResult);
            if (menu->flags_247c_ & 1)
                CloseItemInfoPanel_ov023_021dca88(menu->itemInfoPanel_50_);
            menu->activeWindowId_1bb8_ = RG(0x2b, 0x2e);
            menu->nextWindowId_1bbc_ = RG(0x2b, 0x2e);
            menu->handoverEndStep_2487_ = 2;
        }
    }
    menu->isLinkedRedrawPending_1bcc_ = 0;
    if (menu->activeWindowId_1bb8_ == RG(0x26, 0x29) && messageWindow->isOpen_998_ != 0 && messageWindow->messageState_9a0_ == 5)
        return 0;
    if ((data_ov002_0216d3a8 & 1) == 0) {
        Type_ov002_02155960 nullHandler = gNullMemberFunctionPointer_020e6d5c;
#if defined(jpn)
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[6] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[9] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[19] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[20] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[23] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[27] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[28] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[30] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[33] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[34] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[35] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[43] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[44] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[46] = nullHandler;
#else
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[8] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[18] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[19] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[22] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[26] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[27] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[29] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[32] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[40] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[41] = nullHandler;
        gFieldMenuWindowUpdateMethods_ov002_0216cd74[43] = nullHandler;
#endif
        data_ov002_0216d3a8 |= 1;
    }
    if (gFieldMenuWindowUpdateMethods_ov002_0216cd74[menu->activeWindowId_1bb8_] == 0)
        return (menu->flags_247c_ & 1) == 0;
    (menu->*gFieldMenuWindowUpdateMethods_ov002_0216cd74[menu->activeWindowId_1bb8_])();
    if (menu->activeWindowId_1bb8_ != 0 && menu->activeWindowId_1bb8_ != RG(0x1e, 0x1f) && menu->activeWindowId_1bb8_ != RG(0x2a, 0x2d) && menu->isItemRequestPending_1c30_ == 0 && menu->step_1bc0_ == 1) {
        messageWindow = (Struct_ov002_02155960_5*)GetMessageWindow_020421a0();
        if (g_keyManager.TestKeysPressed(0x800) != 0 && messageWindow->isOpen_998_ == 0) {
            if (menu->activeWindowId_1bb8_ == RG(0x21, 0x24))
                SavePartyTrickSlots_ov002_0215aa14((char*)menu);
            if (menu->activeWindowId_1bb8_ == RG(0xf, 0x10)) {
                func_ov002_02155024((unsigned char*)menu);
            } else {
                if (menu->flags_247c_ & 1)
                    CloseItemInfoPanel_ov023_021dca88(menu->itemInfoPanel_50_);
                menu->activeWindowId_1bb8_ = RG(0x2b, 0x2e);
                menu->handoverCursorIndex_1c14_ = 0;
            }
        }
    }
    if (GetStoryChapter_0201079c((char*)GameState::GetInstance()) == 1 || menu->isItemHandover_2485_ != 0) {
        SetTextWindowVisible_0205def8((Struct_ov002_02155960_3*)&menu->windowManager_ec8_, 0, RG(0x29, 0x2c));
    }
    SetTextWindowPalette_0205deb4((Struct_ov002_02155960_2*)&menu->windowManager_ec8_, RG(0x29, 0x2c), 0);
    SetTextWindowPalette_0205deb4((Struct_ov002_02155960_2*)&menu->windowManager_ec8_, RG(0x28, 0x2b), 0);
    func_ov002_0215bba8(menu);
    return 0;
}
