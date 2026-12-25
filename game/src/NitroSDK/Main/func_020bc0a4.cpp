#include <globaldefs.h>
#include "NitroSDK/Memory/SignedAllocator.h"

extern SignedAllocatorList gActiveSoundList_0210f3d8;

struct Struct_020bc0a4 {
    unsigned char unknown_0_[0x34];
    unsigned short soundKind_34_;
    unsigned short unknown_36_;
    unsigned short archiveEntryIndex_38_;
};

// USA: CountPlayingSequences_020bc0a4
extern "C" ARM int CountPlayingSequences_020bc0a4(int sequenceIndex) {
    int count = 0;
    SignedAllocatorHeader* node = gActiveSoundList_0210f3d8.ElementAfter(NULL);
    if (node != NULL) {
        do {
            Struct_020bc0a4* slot = (Struct_020bc0a4*)node;
            if (slot->soundKind_34_ == 1 && slot->archiveEntryIndex_38_ == sequenceIndex) count++;
            node = gActiveSoundList_0210f3d8.ElementAfter(node);
        } while (node != NULL);
    }
    return count;
}
