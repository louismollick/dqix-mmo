#include <globaldefs.h>

// USA: ClearQuestBit_020960cc
extern "C" ARM void ClearQuestBit_020960cc(int questManager, unsigned char* questBits, int questId) {
    if (questId > 0xcc) return;
    if (questId < 0) return;
    questBits[questId >> 3] &= ~(unsigned char)(1 << (questId & 7));
}
