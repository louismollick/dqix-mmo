#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int GetMessageWindow_020421a0(void);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern bool SuspendedBattleRecap();

// USA: IsMessageDismissed_ov023_021f4fc8
extern "C" ARM int IsMessageDismissed_ov023_021f4fc8(void) {
 enum {Enum_ov023_021f4fc8_2464=0x9a0, Enum_ov023_021f4fc8_2456=0x998};
    void* messageWindow = (void*)GetMessageWindow_020421a0();
    int messageState = *(int*)((char*)messageWindow + Enum_ov023_021f4fc8_2464);
    int isInputPressed = 0;
    if (messageState == 3 || messageState == 0) {
        // Let the game apply rewards without sending input or dismissing a choice.
        if (SuspendedBattleRecap() && !*((unsigned char*)messageWindow + 0x19ba)) return 1;
        if (g_keyManager.TestKeysPressed(0x1)
            || g_keyManager.TestKeysPressed(0x2)
            || g_keyManager.TestKeysPressed(0x200)
            || g_keyManager.TestKeysPressed(0x100)
            || g_keyManager.TestKeysPressed(0x400)
            || g_keyManager.TestKeysPressed(0x40)
            || g_keyManager.TestKeysPressed(0x80)
            || g_keyManager.TestKeysPressed(0x20)
            || g_keyManager.TestKeysPressed(0x10)) {
            isInputPressed = 1;
        }
        if (g_touchInput.released_) isInputPressed = 1;
    }
    if (isInputPressed) {
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        return 1;
    }
    int isMessageHidden = *(int*)((char*)messageWindow + Enum_ov023_021f4fc8_2456) == 0;
    return isMessageHidden != 0;
}
