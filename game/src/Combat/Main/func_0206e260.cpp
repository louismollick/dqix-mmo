#include <globaldefs.h>

struct Struct_0205faf4_4 {
    unsigned char unknown_0_[0x2CC];
    unsigned char questStates_2cc_[1];
};

// USA: IsQuestMarkedCancelled_0206e260
extern "C" ARM int IsQuestMarkedCancelled_0206e260(struct Struct_0205faf4_4* flagManager, int questId) {
    int mask;
    if (questId >= 0xCC || questId < 0) {
        return 0;
    }
    mask = (questId % 2) ? 0x40 : 0x4;
    return mask & flagManager->questStates_2cc_[questId / 2];
}
