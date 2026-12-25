#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct EventSyncEntry_020e385c {
    unsigned int eventId_0_;
    unsigned char type_4_;
};
struct EventSyncEntry_020e3814 {
    int eventId_0_;
    unsigned char type_4_;
    unsigned char playerMask_5_;
    unsigned char unknown_6_;
};

extern "C" struct EventSyncEntry_020e385c* FindEventSyncEntry_020e385c(struct EventSyncEntry_020e385c* entry, int type, int eventId);
extern "C" void ResetEventSyncEntry_020e3840(struct EventSyncEntry_020e3814* entry);
extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void*);
extern "C" void func_ov017_021cebcc(int, int, int);

// USA: RemoveEventSyncEntry_020e3994
extern "C" ARM void RemoveEventSyncEntry_020e3994(struct EventSyncEntry_020e385c* entry, int type, int eventId) {
    struct EventSyncEntry_020e385c* foundEntry = FindEventSyncEntry_020e385c(entry, type, eventId);
    if (foundEntry == NULL) return;
    ResetEventSyncEntry_020e3840((struct EventSyncEntry_020e3814*)foundEntry);
    if (!IsNotLocalWirelessGuest_0202c508(func_0202ae18())) return;
    func_ov017_021cebcc(3, type & 0xff, eventId);
}
