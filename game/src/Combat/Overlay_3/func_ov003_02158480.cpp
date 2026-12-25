#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov003_02158334_2;

struct Struct_ov003_02158334_3 {
    char unknown_0_[0x18];
    Struct_ov003_02158334_2* pMenuLayout_18_;
    char unknown_1c_[0x20 - 0x1c];
    int* pVocations_20_;
#if defined(jpn)
    char unknown_24_[0x1ee - 0x24];
#else
    char unknown1_24_[0x1f2 - 0x24];
#endif
    unsigned char unknown_1f2_[4];
    unsigned char unknown_1f6_;
    signed char memberIndex_1f7_;
};

extern "C" void HideMenuLayoutWindowTexts_02080b54(void*, int);
extern "C" void SetMenuLayoutWindowTextsUnselectable_02080608(void*, int);
extern "C" void ShowMenuLayoutText_02080b40(void*, int);
extern "C" void CenterMenuLayoutText_0208108c(void*, int);
struct Struct_ov003_0215570c;
extern "C" int CountAbbeyVocations_ov003_0215570c(Struct_ov003_0215570c*);
extern "C" unsigned char* func_02053c6c(unsigned char*);
extern "C" void SetMenuLayoutTextSelectable_020806c4(void*, int);
extern "C" void SetMenuLayoutTextStringId_0208103c(void*, int, int);
struct MenuLayout_02080fa8;
extern "C" void SetMenuLayoutTextValue_02080fa8(MenuLayout_02080fa8*, int, int);
extern "C" void GetMenuLayoutTextOffset_02080828(void*, int, short*, short*);
extern "C" void GetMenuLayoutTextSize_020808c8(void*, int, short*, short*);
extern "C" void SetMenuLayoutTextOffset_02080854(void*, int, int, int);
extern "C" void SetMenuLayoutTextStringById_02080fe0(void*, int, int);
struct MenuLayout_02080cc0;
extern "C" void SetMenuLayoutTextColor_02080cc0(MenuLayout_02080cc0*, int, int);
extern "C" void func_020807c4(void*, int, short*, short*);
extern "C" void GetMenuLayoutWindowSize_02080878(void*, int, short*, short*);
extern "C" void SetMenuLayoutWindowPosition_020807fc(void*, int, int, int);
extern "C" void SetMenuLayoutWindowSize_020808a4(void*, int, int, int);
extern "C" void OpenMenuLayoutWindow_020813ec(void*, int);

// USA: ShowAbbeyVocationList_ov003_02158480
extern "C" ARM void ShowAbbeyVocationList_ov003_02158480(Struct_ov003_02158334_3* abbey) {
    Struct_ov003_02158334_2* menuLayout = abbey->pMenuLayout_18_;
    short vocationNameTextId = 0x13;
    short levelLabelTextId = 0x1f;
    short levelTextId = 0x2b;
    short revocationTextId = 0x37;

    HideMenuLayoutWindowTexts_02080b54(menuLayout, 6);
    SetMenuLayoutWindowTextsUnselectable_02080608(menuLayout, 6);
    ShowMenuLayoutText_02080b40(menuLayout, 0x43);
#if !defined(jpn)
    CenterMenuLayoutText_0208108c(menuLayout, 0x43);
#endif

    int vocationCount = CountAbbeyVocations_ov003_0215570c((Struct_ov003_0215570c*)abbey);
    int sizeWindowId = -1;
    if (vocationCount <= 6) {
        sizeWindowId = 7;
    } else if (vocationCount >= 7 && vocationCount <= 8) {
        sizeWindowId = 8;
    } else if (vocationCount >= 9 && vocationCount <= 10) {
        sizeWindowId = 9;
    }

    GameState* gameState = GameState::GetInstance();
    unsigned char* partyMember = (unsigned char*)gameState->GetPartyMemberByIndex(abbey->memberIndex_1f7_);
    if (partyMember != NULL) {
        unsigned char* partyMemberData = func_02053c6c(partyMember);
        for (unsigned char i = 0; i < 12; i++) {
            int vocation = abbey->pVocations_20_[i];
            if (vocation != 0) {
                SetMenuLayoutTextSelectable_020806c4(menuLayout, vocationNameTextId);
                ShowMenuLayoutText_02080b40(menuLayout, vocationNameTextId);
                ShowMenuLayoutText_02080b40(menuLayout, levelLabelTextId);
                ShowMenuLayoutText_02080b40(menuLayout, levelTextId);
                SetMenuLayoutTextStringId_0208103c(menuLayout, vocationNameTextId, (short)(vocation - 1));
                SetMenuLayoutTextValue_02080fa8((MenuLayout_02080fa8*)menuLayout, levelTextId, *(unsigned short*)(partyMemberData + 0x16c + vocation * 2));

                unsigned char* vocationBytes = partyMemberData + vocation;
                unsigned char revocationCount = vocationBytes[0x186];
                if (revocationCount != 0) {
                    short revocationStringId = (short)(revocationCount + 0x12);
                    int color = 5;
                    if (revocationCount == 10) {
                        color = 0xd;
                    }

                    short nameTextX, nameTextY, nameTextWidth, nameTextHeight;
                    GetMenuLayoutTextOffset_02080828(menuLayout, vocationNameTextId, &nameTextX, &nameTextY);
                    GetMenuLayoutTextSize_020808c8(menuLayout, vocationNameTextId, &nameTextWidth, &nameTextHeight);
#if defined(jpn)
                    SetMenuLayoutTextOffset_02080854(menuLayout, revocationTextId, (short)(nameTextX + nameTextWidth + 1), (short)(nameTextY + 2));
#else
                    SetMenuLayoutTextOffset_02080854(menuLayout, revocationTextId, (short)(nameTextX + nameTextWidth + 1), nameTextY);
#endif
                    ShowMenuLayoutText_02080b40(menuLayout, revocationTextId);
                    SetMenuLayoutTextStringById_02080fe0(menuLayout, revocationTextId, revocationStringId);
                    SetMenuLayoutTextColor_02080cc0((MenuLayout_02080cc0*)menuLayout, revocationTextId, color);
                }
            }
            vocationNameTextId = (short)(vocationNameTextId + 1);
            levelLabelTextId = (short)(levelLabelTextId + 1);
            levelTextId = (short)(levelTextId + 1);
            revocationTextId = (short)(revocationTextId + 1);
        }
    }

    if (sizeWindowId > 0) {
        short windowX, windowY, windowWidth, windowHeight;
        func_020807c4(menuLayout, sizeWindowId, &windowX, &windowY);
        GetMenuLayoutWindowSize_02080878(menuLayout, sizeWindowId, &windowWidth, &windowHeight);
        SetMenuLayoutWindowPosition_020807fc(menuLayout, 6, windowX, windowY);
        SetMenuLayoutWindowSize_020808a4(menuLayout, 6, windowWidth, windowHeight);
        func_020807c4(menuLayout, 6, &windowX, &windowY);
        GetMenuLayoutWindowSize_02080878(menuLayout, 6, &windowWidth, &windowHeight);
    }
    OpenMenuLayoutWindow_020813ec(menuLayout, 6);
}
