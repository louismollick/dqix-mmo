#include <globaldefs.h>
#include "Resource/MessageSystem.h"
#include "Input/Input.h"

// USA: func_02045740
ARM void MessageWindow_02021b84::func_02045740() {
    int var0 = scrollAndChoiceState_94c_[3];
    scrollAndChoiceState_94c_[3] = (var0 + 1) & 0x1f;
    if (g_keyManager.TestKeysPressed(0x40)) {
        int var1 = scrollAndChoiceState_94c_[2] - 1;
        scrollAndChoiceState_94c_[2] = var1;
        if (var1 < 0) {
            scrollAndChoiceState_94c_[2] = unknown_9a4_ - 1;
        }
        unknown_994_ = scrollAndChoiceState_94c_[2];
        scrollAndChoiceState_94c_[3] = 0;
        return;
    }
    if (!g_keyManager.TestKeysPressed(0x80)) {
        return;
    }
    scrollAndChoiceState_94c_[2] = scrollAndChoiceState_94c_[2] + 1;
    if (scrollAndChoiceState_94c_[2] >= unknown_9a4_) {
        scrollAndChoiceState_94c_[2] = 0;
    }
    unknown_994_ = scrollAndChoiceState_94c_[2];
    scrollAndChoiceState_94c_[3] = 0;
}
