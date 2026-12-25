#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);

// USA: IsQuestAvailableToPlayer_0206e31c
extern "C" ARM int IsQuestAvailableToPlayer_0206e31c(int flagManager, int questId) {
    if (IsLocalWirelessGuest_0202c540(func_0202ae18())) {
        if (questId < 0xae) return 0;
    }
    return 1;
}
