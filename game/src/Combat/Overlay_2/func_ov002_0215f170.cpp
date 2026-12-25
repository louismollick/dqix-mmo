#include <globaldefs.h>

struct Struct_ov002_0215624c_11;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
#if defined(jpn)
enum { Enum_ov002_0215f170_3784 = 0xe20, Enum_ov002_0215f170_7096 = 0x1a80, Enum_ov002_0215f170_7120 = 0x1a98, Enum_ov002_0215f170_2400 = 0x800 };
#define FINAL_ARG_0215f170
#else
enum { Enum_ov002_0215f170_3784 = 0x2c8 + 0xc00, Enum_ov002_0215f170_7096 = 0x1bb8, Enum_ov002_0215f170_7120 = 0x1bd0, Enum_ov002_0215f170_2400 = 0x960 };
#define FINAL_ARG_0215f170 , 0
#endif
extern "C" void BuildTeleportDestinationListWindowText_ov002_0215f224(char *menu, char *buffer, int hasFrame);
extern "C" void SetNextTextWindow_ov002_0215be00(char *menu, int windowId, int x, int y);
extern "C" void *memset(void *arg0, int arg1, unsigned int arg2);
#if defined(jpn)
extern "C" int OpenTextWindow_0205d304(char *windowManager, char *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" int OpenTextWindow_0205d304(char *windowManager, char *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov002_0215f170 {
    char unknown_0_[0x58];
    int pageCount_58_;
};

// USA: OpenTeleportDestinationListWindow_ov002_0215f170
extern "C" ARM int OpenTeleportDestinationListWindow_ov002_0215f170(char *menu) {
    struct Struct_ov002_0215f170 *windowManager = (struct Struct_ov002_0215f170 *) (menu + Enum_ov002_0215f170_3784) + 1;
    windowManager--;
    int hasPageArrows = 0;
    if (windowManager->pageCount_58_ > 1) {
        hasPageArrows = 1;
    }
    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + Enum_ov002_0215f170_3784), 0, 3);
    SetNextTextWindow_ov002_0215be00(menu, *(int *) (menu + Enum_ov002_0215f170_7096) & 0xff, 0x11, 1);
    memset(*(char **) (menu + Enum_ov002_0215f170_7120), 0, Enum_ov002_0215f170_2400);
    BuildTeleportDestinationListWindowText_ov002_0215f224(menu, *(char **) (menu + Enum_ov002_0215f170_7120), 0);
    return OpenTextWindow_0205d304(menu + Enum_ov002_0215f170_3784, *(char **) (menu + Enum_ov002_0215f170_7120), 0, 0, hasPageArrows, 1, 0 FINAL_ARG_0215f170);
}
