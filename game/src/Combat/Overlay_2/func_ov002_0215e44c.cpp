#include "GameState/GameState.h"
#include <globaldefs.h>

struct Struct_ov002_0216c9fb {
    signed char unknown_0_[4];
};

extern "C" void *memset(void *arg0, int arg1, unsigned int arg2);
extern "C" void *GetParty_02010828(GameState *gameState);
extern "C" void GetExistingPartyOrder_020dc4d0(signed char *outPartyOrder, signed char *outCount);
extern "C" void SetNextTextWindow_ov002_0215be00(void *menu, int windowId, int x, int y);
extern "C" void BuildPartyMemberCardWindowText_ov002_0215e644(unsigned char *menu, void *buffer, int arg2);
#if defined(jpn)
#define RG(u, j) (j)
extern "C" void OpenTextWindow_0205d304(void *, void *, int, int, int, int, int);
#else
#define RG(u, j) (u)
extern "C" void OpenTextWindow_0205d304(void *, void *, int, int, bool, bool, void *, bool);
#endif
struct TextWindowManager_0205d5d0;
extern "C" void SetTextWindowText_0205d5d0(TextWindowManager_0205d5d0*, int, int, int, unsigned char);
struct TextWindowManager_0205d81c;
extern "C" unsigned char * FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);
extern "C" void SetTextWindowCharacterDataOffsetAndId_0204f160(unsigned char* textWindow, int characterDataOffset, int windowId);
extern "C" void DrawTextWindowFrame_0204ecb4(unsigned char *textWindow, int tileX, int tileY, int width, int height, signed char *margins);
struct TextWindow_0204fbf8_2;
extern "C" void LoadTextWindowCharacterData_0204fbf8(TextWindow_0204fbf8_2*);
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);

extern Struct_ov002_0216c9fb gInitialPartyOrder_ov002_0216c9fb;

// USA: OpenPartyMemberCardWindows_ov002_0215e44c
extern "C" ARM void OpenPartyMemberCardWindows_ov002_0215e44c(unsigned char *menu) {
    GetParty_02010828(GameState::GetInstance());
    signed char memberCount    = 0;
    Struct_ov002_0216c9fb partyOrder = gInitialPartyOrder_ov002_0216c9fb;
    GetExistingPartyOrder_020dc4d0(partyOrder.unknown_0_, &memberCount);
    int x = 0x10;
    x -= memberCount * 4;
    for (signed char i = 0; i < memberCount; i++) {
        *(signed char *) (menu + RG(0x1c20, 0x1ae8)) = partyOrder.unknown_0_[i];
        SetNextTextWindow_ov002_0215be00(menu, (unsigned char) (*(signed char *) (menu + RG(0x1c20, 0x1ae8)) + RG(0x2c, 0x2f)), (short) x, 3);
        memset(*(void **) (menu + RG(0x1bd0, 0x1a98)), 0, RG(0x960, 0x800));
        BuildPartyMemberCardWindowText_ov002_0215e644(menu, *(void **) (menu + RG(0x1bd0, 0x1a98)), 0);
#if defined(jpn)
        OpenTextWindow_0205d304(menu + 0xe20, *(void **) (menu + 0x1a98), 0, 0, 0, 1, 0);
#else
        OpenTextWindow_0205d304(menu + 0x2c8 + 0xc00, *(void **) (menu + 0x1bd0), 0, 0, false, false, 0, false);
#endif
        unsigned char var4 = (unsigned char) (*(signed char *) (menu + RG(0x1c20, 0x1ae8)) + RG(0x2c, 0x2f));
        if ((unsigned char) (var4 + RG(0xd4, 0xd1)) <= 3) {
#if !defined(jpn)
            SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)(menu + 0x2c8 + 0xc00), var4, (int)(*(void **) (menu + 0x1bd0)), 1, 0);
#endif
            unsigned char *window = FindTextWindow_0205d81c((TextWindowManager_0205d81c*)(menu + RG(0x2c8 + 0xc00, 0xe20)), var4);
            if (window != 0) {
                short windowX = *(short *) (window + 0xac);
                short windowY = *(short *) (window + 0xae);
                short windowWidth = *(short *) (window + 0xa8);
                short windowHeight = *(short *) (window + 0xaa);
                SetTextWindowCharacterDataOffsetAndId_0204f160(window, *(int *) (window + 0xa0), var4);
                DrawTextWindowFrame_0204ecb4(window, windowX, windowY, windowWidth, windowHeight, 0);
                LoadTextWindowCharacterData_0204fbf8((TextWindow_0204fbf8_2*)window);
            }
        }
        x += 8;
    }
    for (int i = 0; i < memberCount; i++) {
        *(signed char *) (menu + RG(0x1c20, 0x1ae8)) = partyOrder.unknown_0_[i];
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)(menu + RG(0x2c8 + 0xc00, 0xe20)), (unsigned char) (*(signed char *) (menu + RG(0x1c20, 0x1ae8)) + RG(0x2c, 0x2f)), (unsigned short) (*(signed char *) (menu + RG(0x1c20, 0x1ae8)) + 6));
    }
    *(signed char *) (menu + RG(0x1c20, 0x1ae8)) = -1;
}
