#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
enum { Enum_ov003_02155618_490 = 0x1e6 };
enum { Enum_ov003_02155618_486 = 0x1e2 };
#else
enum { Enum_ov003_02155618_490 = 0x1ea };
enum { Enum_ov003_02155618_486 = 0x1e6 };
#endif

struct Struct_020676e0;
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" int IsCameraTurningEnabled_020a27c4(struct Struct_020676e0* camera);
extern "C" int IsAbbeyConfirmPressed_ov003_021550dc(void* abbey);
extern "C" int IsAbbeyCancelPressed_ov003_02155208(void* abbey);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

struct MenuLayout_0207fdcc_2;
extern "C" void CloseMenuLayoutWindow_0207fdcc(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);

struct KeyRepeat_02081f20_2;
extern "C" void ResetKeyRepeat_0208203c(struct KeyRepeat_02081f20_2* keyRepeat);

struct YesNoWindow_020e25e8;
extern "C" void CloseYesNoWindow_020e25e8(struct YesNoWindow_020e25e8* yesNoWindow);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

// USA: UpdateAbbeyYesNoChoice_ov003_02155618
extern "C" ARM int UpdateAbbeyYesNoChoice_ov003_02155618(char* abbey) {
    *(void**)(abbey + 8) = abbey + Enum_ov003_02155618_490;
    int answer = 0;
    int isLPressed = answer;

    GameState* gameState = GameState::GetInstance();
    struct Struct_020676e0* camera = (struct Struct_020676e0*)GetFollowCamera_020100f8((char*)gameState);
    if (camera != 0 && ((*((unsigned char*)camera + 0x244) & 2) != 0 || IsCameraTurningEnabled_020a27c4(camera) == 0)) {
        isLPressed = (g_keyManager.TestKeysPressed(0x200) != 0) ? 1 : 0;
    }

    if (IsAbbeyConfirmPressed_ov003_021550dc(abbey) != 0 || isLPressed != 0) {
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        answer = -1;
        if (*(short*)(abbey + Enum_ov003_02155618_490) == 6) {
            answer = 1;
        }
    } else {
        if (IsAbbeyCancelPressed_ov003_02155208(abbey) != 0) {
            answer = -1;
        }
    }

    if (answer != 0) {
        CloseMenuLayoutWindow_0207fdcc(*(struct MenuLayout_0207fdcc_2**)(abbey + 0x18), *(short*)(abbey + Enum_ov003_02155618_486));
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)(abbey + 0x80));
        *(void**)(abbey + 8) = 0;
    }

    if (*(void**)(abbey + 0x1c) != 0 && answer != 0) {
        CloseYesNoWindow_020e25e8(*(struct YesNoWindow_020e25e8**)(abbey + 0x1c));
    }

    return answer;
}
