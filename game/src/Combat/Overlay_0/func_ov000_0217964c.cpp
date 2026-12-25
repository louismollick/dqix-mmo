#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
enum { Enum_ov000_0217964c_92=0x28, Enum_ov000_0217964c_2400=0x800, Enum_ov000_0217964c_16=12, Enum_ov000_0217964c_8=7, Enum_ov000_0217964c_16_2=0x17, Enum_ov000_0217964c_5=8 };
#else
enum { Enum_ov000_0217964c_92=0x5c, Enum_ov000_0217964c_2400=0x960, Enum_ov000_0217964c_16=16, Enum_ov000_0217964c_8=8, Enum_ov000_0217964c_16_2=0x10, Enum_ov000_0217964c_5=5 };
#endif
extern "C" void func_020dcfc8(int arg0, char* arg1);
struct Struct_ov000_0217964c {
    char unknown_0_[Enum_ov000_0217964c_92];
    char* pTextBuffer_5c_;
};

struct Struct_ov000_02171ffc_5 {
    char unknown_0_[0x18];
    short itemId_18_;
};

struct Struct_ov000_0217964c_2 {
    char unknown_0_[0x22];
    signed char itemIndex_22_;
    char unknown_23_[0x44 - 0x23];
    int x_44_;
    int y_48_;
    int memberIndex_4c_;
};

struct TextWindowManager_0205d81c;
struct TextWindowManager_0205d5d0;

struct Struct_ov000_0217964c_3 {
    char unknown_0_[0xa0];
    short nextWidth_a0_;
    short nextHeight_a2_;
    short nextX_a4_;
    short nextY_a6_;
    short nextTextX_a8_;
    short nextTextY_aa_;
    short nextCharacterAdvance_ac_;
    short nextLineHeight_ae_;
    char unknown_b0_;
    unsigned char nextWindowId_b1_;
};

struct Struct_ov000_02176e3c {
    char unknown_0_[0x188];
    struct Struct_ov000_0217964c_3 unknown_188_;
};

extern "C" Struct_ov000_0217964c* GetMessageWindow_020421a0();
extern "C" void* func_02053c6c(unsigned char* arg0);
extern "C" Struct_ov000_02171ffc_5* GetPanelItem_ov000_02171b9c(void* panel, int itemIndex);
extern "C" void func_02046608(Struct_ov000_0217964c* arg0, int arg1, char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void*, void*, int, int, int, int, int);
#define APPLY_TEXT(s,k,t) SetTextWindowText_0205d5d0(s,k,(int)t,1)
#define DRAW_TEXT(s,t) OpenTextWindow_0205d304(s,t,0,0,0,1,0)
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#define APPLY_TEXT(s,k,t) SetTextWindowText_0205d5d0(s,k,(int)t,1,0)
#define DRAW_TEXT(s,t) OpenTextWindow_0205d304(s,t,0,0,0,1,0,0)
#endif

// USA: ShowPanelItemDescription_ov000_0217964c
extern "C" ARM void ShowPanelItemDescription_ov000_0217964c(Struct_ov000_02176e3c* battleUI, Struct_ov000_0217964c_2* panel) {
    char* windowText;
    Struct_ov000_0217964c_3* windowManager;
#if !defined(jpn)
    char expandedText[0x800];
#endif
    if (panel == NULL) {
        return;
    }
    char* textBuffer = GetMessageWindow_020421a0()->pTextBuffer_5c_;
    memset(textBuffer, 0, Enum_ov000_0217964c_2400);
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), panel->memberIndex_4c_);
    if (partyMember == NULL) {
        return;
    }
    func_02053c6c((unsigned char*)partyMember);
    Struct_ov000_02171ffc_5* item = GetPanelItem_ov000_02171b9c(panel, panel->itemIndex_22_);
    if (item == NULL) {
        return;
    }
    if (item->itemId_18_ <= 0) {
        return;
    }
    func_020dcfc8(item->itemId_18_, textBuffer);
#if !defined(jpn)
    func_02046608(GetMessageWindow_020421a0(), 0xa, textBuffer, expandedText, 0x72, 0, 0);
#endif
    windowManager = &battleUI->unknown_188_;
#if defined(jpn)
    windowText = textBuffer;
#else
    windowText = expandedText;
#endif
    if (FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)windowManager, 0x24) != NULL) {
        APPLY_TEXT((struct TextWindowManager_0205d5d0*)windowManager, 0x24, windowText);
    } else {
        int panelX = panel->x_44_;
        int panelY = panel->y_48_;
        windowManager->nextWidth_a0_ = Enum_ov000_0217964c_16;
        windowManager->nextHeight_a2_ = Enum_ov000_0217964c_8;
        windowManager->nextX_a4_ = (panelX >> 3) + Enum_ov000_0217964c_16_2;
        windowManager->nextY_a6_ = panelY >> 3;
        windowManager->nextTextX_a8_ = 7;
        windowManager->nextTextY_aa_ = Enum_ov000_0217964c_5;
        windowManager->nextCharacterAdvance_ac_ = 0xa;
        windowManager->nextLineHeight_ae_ = 0xe;
        windowManager->nextWindowId_b1_ = 0x24;
        DRAW_TEXT(windowManager, windowText);
    }
}
