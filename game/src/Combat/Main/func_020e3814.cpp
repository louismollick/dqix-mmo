#include <globaldefs.h>

struct EventSyncEntry_020e3814 {
    int eventId_0_;
    unsigned char type_4_, playerMask_5_, unknown_6_;
};
extern "C" void ResetEventSyncEntry_020e3840(struct EventSyncEntry_020e3814* entry);

// USA: ResetEventSyncTable_020e3814
extern "C" ARM void ResetEventSyncTable_020e3814(struct EventSyncEntry_020e3814 *entry) {
    int i;
    for (i = 0; i < 4; ) {
        ResetEventSyncEntry_020e3840(entry);
        i++;
        entry++;
    }
}
