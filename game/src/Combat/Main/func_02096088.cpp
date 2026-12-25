#include <globaldefs.h>

extern "C" int IsQuestBitSet_02096100(int questManager, unsigned char* questBits, int questId);

// USA: IsQuestCompleted_02096088
extern "C" ARM int IsQuestCompleted_02096088(void* questManager, int questId) {
    return IsQuestBitSet_02096100((int)questManager, (unsigned char*)questManager + 0x84, questId);
}
