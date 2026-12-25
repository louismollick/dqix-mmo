#include <globaldefs.h>
enum { Enum_ov003_0215ddc0_152 = 0x98 };
enum { Enum_ov003_0215ddc0_56 = 0x38 };
enum { Enum_ov003_0215ddc0_58 = 0x3a };
enum { Enum_ov003_0215ddc0_60 = 0x3c };
enum { Enum_ov003_0215ddc0_62 = 0x3e };
enum { Enum_ov003_0215ddc0_64 = 0x40 };
enum { Enum_ov003_0215ddc0_66 = 0x42 };
enum { Enum_ov003_0215ddc0_68 = 0x44 };
enum { Enum_ov003_0215ddc0_70 = 0x46 };
enum { Enum_ov003_0215ddc0_335 = 0x14f };
enum { Enum_ov003_0215ddc0_329 = 0x149 };
enum { Enum_ov003_0215ddc0_333 = 0x14d };
enum { Enum_ov003_0215ddc0_124 = 0x7c };
enum { Enum_ov003_0215ddc0_2400 = 0x960 };

enum { Enum_ov003_0215ddc0_2 = 2 };
#include "std_library_functions.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void BuildInnGoldText_ov003_0215de6c(char* inn, void* buffer);
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);

// USA: OpenInnGoldWindow_ov003_0215ddc0
extern "C" ARM void OpenInnGoldWindow_ov003_0215ddc0(char* inn) {
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(inn + Enum_ov003_0215ddc0_152), 0, 2);

    *(unsigned short*)(inn + 0x100 + Enum_ov003_0215ddc0_56) = 0xb;
    *(unsigned short*)(inn + 0x100 + Enum_ov003_0215ddc0_58) = 2;
    *(unsigned short*)(inn + 0x100 + Enum_ov003_0215ddc0_60) = 0x14;
    *(unsigned short*)(inn + 0x100 + Enum_ov003_0215ddc0_62) = 0;
    *(unsigned short*)(inn + 0x100 + Enum_ov003_0215ddc0_64) = 0x10;
    *(unsigned short*)(inn + 0x100 + Enum_ov003_0215ddc0_66) = Enum_ov003_0215ddc0_2;
    *(unsigned short*)(inn + 0x100 + Enum_ov003_0215ddc0_68) = 8;
    *(unsigned short*)(inn + 0x100 + Enum_ov003_0215ddc0_70) = 8;

    *(unsigned char*)(inn + Enum_ov003_0215ddc0_335) = 8;
    *(unsigned char*)(inn + Enum_ov003_0215ddc0_329) = 0;
    *(unsigned char*)(inn + Enum_ov003_0215ddc0_333) = 1;

    memset(*(void**)(inn + Enum_ov003_0215ddc0_124), 0, Enum_ov003_0215ddc0_2400);
    BuildInnGoldText_ov003_0215de6c(inn, *(void**)(inn + Enum_ov003_0215ddc0_124));

    OpenTextWindow_0205d304(inn + Enum_ov003_0215ddc0_152, *(void**)(inn + Enum_ov003_0215ddc0_124), 0, 0, 0, 1, 0, 0);
}
