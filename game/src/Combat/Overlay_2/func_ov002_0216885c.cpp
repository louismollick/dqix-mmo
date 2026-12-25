#include <globaldefs.h>
#include "Input/Input.h"

extern "C" int GetMessageWindow_020421a0();

#if defined(jpn)
#define RG(usa, jpn) (jpn)
#else
#define RG(usa, jpn) (usa)
#endif

// USA: UpdateLearnedSkillMessage_ov002_0216885c
extern "C" ARM void UpdateLearnedSkillMessage_ov002_0216885c(char* menu) {
    char* messageWindow = (char*)GetMessageWindow_020421a0();
    int isMessageShown = *(int*)(messageWindow + RG(0x998, 0x868));
    if (isMessageShown != 0) {
        unsigned char learnedIndex = *(unsigned char*)(menu + 0x2000 + RG(0x454, 0x288));
        unsigned char learnedCount = *(unsigned char*)(menu + 0x2000 + RG(0x455, 0x289));
        if (learnedIndex >= learnedCount) {
            (*(int*)(menu + 0x1000 + RG(0xbc0, 0xa88)))++;
        }
        int messageState = *(int*)(messageWindow + RG(0x9a0, 0x870));
        if (messageState != 3) {
            return;
        }
        if (!g_keyManager.TestKeysPressed(0x603)) {
            if (!g_touchInput.IsPressed()) {
                return;
            }
        }
        (*(int*)(menu + 0x1000 + RG(0xbc0, 0xa88)))--;
    } else {
        (*(int*)(menu + 0x1000 + RG(0xbc0, 0xa88)))++;
    }
}
