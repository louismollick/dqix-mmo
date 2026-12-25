#include <globaldefs.h>

struct EventSyncEntry_020e3814 {
    int eventId_0_;
    unsigned char type_4_, playerMask_5_, unknown_6_;
};
extern "C" void ResetEventSyncEntry_020e3840(struct EventSyncEntry_020e3814* entry);

// USA: FindFreeEventSyncEntry_020e38a0
extern "C" ARM struct EventSyncEntry_020e3814* FindFreeEventSyncEntry_020e38a0(struct EventSyncEntry_020e3814 *entry) {
    int i;
    for (i = 0; i < 4; ) {
        if (entry->type_4_ == 0) {
            ResetEventSyncEntry_020e3840(entry);
            return entry;
        }
        i++;
        entry++;
    }
    return NULL;
}
