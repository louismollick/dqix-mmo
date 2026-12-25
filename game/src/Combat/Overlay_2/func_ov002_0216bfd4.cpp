#include <globaldefs.h>

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct TextWindowManager_0205d6a0;
struct YesNoWindow_020e28dc;
struct YesNoWindow_020e25e8;
extern "C" char *GetMessageWindow_020421a0();
extern "C" void ResetMessageWindow_02043204(char *window);
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0 *windowManager, int isAll);
extern "C" void CloseYesNoWindow_020e25e8(struct YesNoWindow_020e25e8 *yesNoWindow);
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc *yesNoWindow);
extern "C" void RebuildMenuWindowText_ov002_0215b9a4(char *menu, unsigned char windowId, int hasCursorMark);

// USA: SetItemTransferRequestState_ov002_0216bfd4
extern "C" ARM void SetItemTransferRequestState_ov002_0216bfd4(char *menu, unsigned char requestState) {
    char *messageWindow = GetMessageWindow_020421a0();
    if (*(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) != 0) {
        *(unsigned int *) (menu + 0x2000 + RG(0x47c, 0x2ac)) &= ~4;
        *(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) = 0;
        RebuildMenuWindowText_ov002_0215b9a4(menu, *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80)), 1);
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0 *) (menu + RG(0x2c8 + 0xc00, 0xe20)), 0);
    }
    *(unsigned char *) (menu + 0x1000 + RG(0xc79, 0xb3d)) = requestState;
    *(unsigned char *) (menu + 0x1000 + RG(0xc30, 0xaf8)) = 1;
    *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80))           = RG(0x26, 0x29);
    *(int *) (menu + 0x1000 + RG(0xbbc, 0xa84))           = RG(0x26, 0x29);
    int isClosingYesNoWindow                                  = 0;
    int hasMessage                                   = 0;
    int isRequestEnded                                 = 0;
    int isResettingMessageWindow                                  = 0;
    switch (*(unsigned char *) (menu + 0x1000 + RG(0xc79, 0xb3d))) {
        case 0:
            *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0))          = 0x236f;
            *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2))          = -1;
            *(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) = 1;
            hasMessage                                       = 1;
            *(short *) (menu + RG(0x1c00 + 0x12, 0x1a00 + 0xda))          = 0;
            break;
        case 1: break;
        case 2:
            *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0)) = 0x2371;
            *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2)) = -1;
            hasMessage                              = 1;
            break;
        case 3:
            *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0))          = 0x2372;
            *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2))          = -1;
            *(unsigned char *) (menu + 0x1000 + RG(0xc2e, 0xaf6)) = 1;
            hasMessage                                       = 1;
            *(short *) (menu + RG(0x1c00 + 0x12, 0x1a00 + 0xda))          = 0;
            break;
        case 4:
            *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0)) = 0x2373;
            *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2)) = -1;
            isRequestEnded                            = 1;
            hasMessage                              = 1;
            break;
        case 5:
            *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0))          = 0x2377;
            *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2))          = -1;
            isClosingYesNoWindow                                      = 1;
            isRequestEnded                                     = 1;
            hasMessage                                       = 1;
            isResettingMessageWindow                                      = 1;
            *(unsigned char *) (menu + 0x1000 + RG(0xcc5, 0xb89)) = 1;
            break;
        case 6:
            *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0)) = 0x2370;
            *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2)) = -1;
            isClosingYesNoWindow                             = 1;
            isRequestEnded                            = 1;
            hasMessage                              = 1;
            break;
        case 7:
            *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0))          = 0x2375;
            *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2))          = -1;
            isClosingYesNoWindow                                      = 1;
            isRequestEnded                                     = 1;
            hasMessage                                       = 1;
            isResettingMessageWindow                                      = 1;
            *(unsigned char *) (menu + 0x1000 + RG(0xcc5, 0xb89)) = 1;
            break;
        case 8: isClosingYesNoWindow = 1; break;
        case 9:
            *(short *) (menu + RG(0x1c00 + 0x28, 0x1a00 + 0xf0)) = 0x2374;
            *(short *) (menu + RG(0x1c00 + 0x2a, 0x1a00 + 0xf2)) = -1;
            isRequestEnded                            = 1;
            hasMessage                              = 1;
            isResettingMessageWindow                             = 1;
            break;
    }
    if (isClosingYesNoWindow && *(void **) (menu + 4) != NULL &&
        IsYesNoWindowOpen_020e28dc(*(struct YesNoWindow_020e28dc **) (menu + 4)))
    {
        CloseYesNoWindow_020e25e8(*(struct YesNoWindow_020e25e8 **) (menu + 4));
    }
    if (isRequestEnded) {
        if (!hasMessage) {
            ResetMessageWindow_02043204(messageWindow);
        } else if (isResettingMessageWindow) {
            ResetMessageWindow_02043204(messageWindow);
        }
        *(int *) (menu + 0x1000 + RG(0xbbc, 0xa84))           = RG(9, 10);
        *(unsigned char *) (menu + 0x1000 + RG(0xc30, 0xaf8)) = 0;
        if (*(unsigned char *) (menu + 0x1000 + RG(0xc79, 0xb3d)) == 9) {
            *(int *) (menu + 0x1000 + RG(0xbbc, 0xa84)) = 5;
        }
        if (*(unsigned char *) (menu + 0x1000 + RG(0xc78, 0xb3c)) != 0) {
            *(signed char *) (menu + 0x1000 + RG(0xc20, 0xae8))   = 4;
            *(unsigned char *) (menu + 0x1000 + RG(0xc78, 0xb3c)) = 0;
        }
    }
    if (hasMessage) {
        *(int *) (menu + 0x1000 + RG(0xbb8, 0xa80)) = RG(0x26, 0x29);
        *(int *) (menu + 0x1000 + RG(0xbc0, 0xa88)) = 0;
    }
}
