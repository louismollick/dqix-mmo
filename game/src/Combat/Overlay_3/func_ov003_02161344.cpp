#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov003_02161344_1136 = 0x298 };
enum { Enum_ov003_02161344_1180 = 0x2c4 };
enum { Enum_ov003_02161344_804 = 0x20c };
enum { Enum_ov003_02161344_1160 = 0x2b0 };
enum { Enum_ov003_02161344_776 = 0x1f0 };
enum { Enum_ov003_02161344_912 = 0x278 };
#else
enum { Enum_ov003_02161344_1136 = 0x470 };
enum { Enum_ov003_02161344_1180 = 0x49c };
enum { Enum_ov003_02161344_804 = 0x324 };
enum { Enum_ov003_02161344_1160 = 0x488 };
enum { Enum_ov003_02161344_776 = 0x308 };
enum { Enum_ov003_02161344_912 = 0x390 };
#endif

struct Struct_020676e0;
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" int IsCameraTurningEnabled_020a27c4(struct Struct_020676e0* camera);
extern "C" int func_ov003_02160854(void* arg0);

struct Struct_ov003_02160a68;
extern "C" int IsPattyPavoMenuCancelPressed_ov003_02160a68(struct Struct_ov003_02160a68* pattyMenu);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

struct MenuLayout_0207fdcc_2;
extern "C" void CloseMenuLayoutWindow_0207fdcc(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);

struct KeyRepeat_02081f20_2;
extern "C" void ResetKeyRepeat_0208203c(struct KeyRepeat_02081f20_2* keyRepeat);

struct YesNoWindow_020e25e8;
extern "C" void CloseYesNoWindow_020e25e8(struct YesNoWindow_020e25e8* yesNoWindow);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: UpdatePattyMenuYesNoChoice_ov003_02161344
extern "C" ARM int UpdatePattyMenuYesNoChoice_ov003_02161344(char* pattyMenu) {
    *(void**)(pattyMenu + Enum_ov003_02161344_1136) = pattyMenu + Enum_ov003_02161344_1180;
    int answer = 0;
    int isLPressed = answer;

    GameState* gameState = GameState::GetInstance();
    struct Struct_020676e0* camera = (struct Struct_020676e0*)GetFollowCamera_020100f8((char*)gameState);
    if (camera != 0 && ((*((unsigned char*)camera + 0x244) & 2) != 0 || IsCameraTurningEnabled_020a27c4(camera) == 0)) {
        isLPressed = (g_keyManager.TestKeysPressed(0x200) != 0) ? 1 : 0;
    }

    if (func_ov003_02160854(pattyMenu) != 0 || isLPressed != 0) {
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        answer = -1;
        if (*(short*)(pattyMenu + Enum_ov003_02161344_1180) == 0x2c) {
            answer = 1;
        }
    } else {
        if (IsPattyPavoMenuCancelPressed_ov003_02160a68((struct Struct_ov003_02160a68*)pattyMenu) != 0) {
            answer = -1;
        }
    }

    if (answer != 0) {
        CloseMenuLayoutWindow_0207fdcc(*(struct MenuLayout_0207fdcc_2**)(pattyMenu + Enum_ov003_02161344_804), *(short*)(pattyMenu + Enum_ov003_02161344_1160));
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(pattyMenu + Enum_ov003_02161344_776));
        *(void**)(pattyMenu + Enum_ov003_02161344_1136) = 0;
    }

    if (*(void**)(pattyMenu + Enum_ov003_02161344_912) != 0 && answer != 0) {
        CloseYesNoWindow_020e25e8(*(struct YesNoWindow_020e25e8**)(pattyMenu + Enum_ov003_02161344_912));
    }

    return answer;
}
