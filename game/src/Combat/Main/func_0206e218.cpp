#include <globaldefs.h>

extern "C" void SetQuestState_0206e164(void* flagManager, int questId, int state);

// USA: MarkQuestCancelled_0206e218
extern "C" ARM void MarkQuestCancelled_0206e218(unsigned char* flagManager, int questId) {
    unsigned char* questStates;
    int byteIndex;
    if (questId >= 0xcc) return;
    if (questId < 0) return;
    byteIndex = questId / 2;
    questStates = flagManager + 0x2cc;
    questStates[byteIndex] |= (questId % 2) ? 0x40 : 0x4;
    SetQuestState_0206e164(flagManager, questId, 1);
}
