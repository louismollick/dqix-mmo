#include <globaldefs.h>

struct Struct_ov001_02153884 { int messageId_0_; int pText_4_; };
struct Struct_ov001_021658d8 { struct Struct_ov001_02153884* pEntries_0_; int entryCount_4_; };

// USA: FindEventMessage_ov001_02153884
extern "C" ARM void* FindEventMessage_ov001_02153884(struct Struct_ov001_021658d8* messageTable, int messageId) {
    for (int i = 0; i < messageTable->entryCount_4_; i++) {
        if (messageTable->pEntries_0_[i].messageId_0_ == messageId) {
            struct Struct_ov001_02153884* messageEntry = &messageTable->pEntries_0_[i];
            if (messageEntry->pText_4_ == 0) return NULL;
            return messageEntry;
        }
    }
    return NULL;
}
