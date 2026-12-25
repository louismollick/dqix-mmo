#if defined(jpn)
#define REGION(j,u) (j)
#define data_ov020_0218d974 data_ov020_0218e1c4
#define data_ov020_0218d990 data_ov020_0218e1e0
#else
#define REGION(j,u) (u)
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Graphics/OBJSpriteSet.h"

extern "C" int GetMessageWindow_020421a0();
struct Struct_0205c77c;
extern "C" void func_0205c77c(struct Struct_0205c77c* arg0, int arg1);
extern "C" void OpenChoiceList_0205cd28(unsigned char* choiceList);
extern "C" void UpdateChoiceList_0205c904(unsigned char* choiceList, int ticks);
struct SpriteAnimationList_0205a330;
extern "C" int IsChoiceListFrameExpanded_0205cde8(unsigned char* choiceList);
extern "C" int GetChoiceListEntryTouchedAgain_0205cecc(void* choiceList);
extern "C" int GetChoiceListCursorIndex_0205cb64(void* choiceList);
extern "C" unsigned char GetGameMode_0200fb9c(char* gameState);
extern "C" void SetGameMode_0200fb94(char* gameState, unsigned char mode);
extern "C" int GetSaveHeaderStatus_020ab9c0(int isSecondCopy);
extern "C" int DrawChoiceList_0205c96c(unsigned char* choiceList, int arg1);
extern int data_ov020_0218d990[8];
extern int data_ov020_0218d974[7];

struct Struct_ov020_0218c840 {
    int state_0_;
    int frameCount_4_;
    char unknown_8_[REGION(0x1cf, 0x23f) - 0x8];
    unsigned char isChoiceListVisible_23f_;
    unsigned char isChoiceListEnabled_240_;
};

// USA: UpdateDebugMenu_ov020_0218c840
extern "C" ARM void UpdateDebugMenu_ov020_0218c840(struct Struct_ov020_0218c840* scene) {
    GameState* gameState = GameState::GetInstance();
    unsigned char* messageWindow = (unsigned char*)GetMessageWindow_020421a0();

    if (scene->frameCount_4_ == 0) {
        scene->isChoiceListVisible_23f_ = 1;
        scene->isChoiceListEnabled_240_ = 1;
        func_0205c77c((struct Struct_0205c77c*)((char*)scene + 0x10), 1);
        OpenChoiceList_0205cd28((unsigned char*)scene + 0xc);
    }

    UpdateChoiceList_0205c904((unsigned char*)scene + 0xc, 1);

    struct SpriteAnimationList_0205a330* spriteList = *(struct SpriteAnimationList_0205a330**)(messageWindow + REGION(0x230, 0x2e0));
    if (spriteList != 0) {
        ((OBJSpriteSet::List*)(spriteList))->UpdateAll(1);
    }

    if (IsChoiceListFrameExpanded_0205cde8((unsigned char*)scene + 0xc) != 0) {
        if (scene->frameCount_4_ > 5) {
            volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
            *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | 0x1300;
        }

        int isConfirmPressed = g_keyManager.TestKeysPressed(0x401);
        int isEntryTouchedAgain = GetChoiceListEntryTouchedAgain_0205cecc((unsigned char*)scene + 0xc) >= 0;
        if ((isConfirmPressed | isEntryTouchedAgain) != 0) {
            int cursorIndex = GetChoiceListCursorIndex_0205cb64((unsigned char*)scene + 0xc);
            if (GetGameMode_0200fb9c((char*)gameState) == 6) return;

            if (GetSaveHeaderStatus_020ab9c0(1) == 4) {
                SetGameMode_0200fb94((char*)gameState, (unsigned char)data_ov020_0218d990[cursorIndex]);
                scene->state_0_ = -1;
                scene->frameCount_4_ = -1;
                return;
            } else {
                SetGameMode_0200fb94((char*)gameState, (unsigned char)data_ov020_0218d974[cursorIndex]);
                scene->state_0_ = -1;
                scene->frameCount_4_ = -1;
                return;
            }
        }
    }

    DrawChoiceList_0205c96c((unsigned char*)scene + 0xc, 0);
}
