#if defined(jpn)
#define R(j,u) (j)
#define func_ov013_021864f0 func_ov013_02187820
#define func_ov013_0218678c func_ov013_02187ab8
#define func_ov013_0218683c func_ov013_02187b68
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

// USA: SetSkillEntriesPanelSkill_ov013_0218782c
extern "C" ARM void SetSkillEntriesPanelSkill_ov013_0218782c(void* panel, int memberIndex, int skillRow) {
    char* panelBytes = (char*)panel;
    if (panelBytes[R(0x53,0x67)] == memberIndex && (unsigned char)panelBytes[R(0x54,0x68)] == (unsigned int)skillRow) return;

    int isMemberIndexValid = (memberIndex >= 0 && memberIndex <= 3);
    if (!isMemberIndexValid) return;
    if ((unsigned int)skillRow >= 5) return;

    panelBytes[R(0x53,0x67)] = (char)memberIndex;
    panelBytes[R(0x54,0x68)] = (char)skillRow;

    if (*(int*)(panelBytes + R(0x48,0x5c)) >= 0) {
        int loader = (int)BackgroundLoader::GetInstance();
        ((BackgroundLoader*)(loader))->RemoveTask((int)(*(int*)(panelBytes + R(0x48,0x5c))));
        *(int*)(panelBytes + R(0x48,0x5c)) = -1;
    }

    ((unsigned char*)panelBytes)[R(0x55,0x69)] |= 1;
    panelBytes[R(0x52,0x66)] = 0;
}
