#include <globaldefs.h>
#if defined(jpn)
#define LIST_OFFSET 0x34
#else
#define LIST_OFFSET 0x38
#endif

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0;
extern "C" TextWindow_0205d0e0* FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);
extern "C" void RefreshSkillPointAllocationWindowText_ov013_02186bd4(void*);

// USA: SetSkillPointAllocationWindowCursorMark_ov013_02186c64
extern "C" ARM void SetSkillPointAllocationWindowCursorMark_ov013_02186c64(void* allocationWindows, int windowId, int hasCursorMark) {
    TextWindow_0205d0e0* window = FindTextWindow_0205d81c((TextWindowManager_0205d81c*)((char*)allocationWindows + LIST_OFFSET), windowId);
    if (window == 0) return;

    unsigned char* flags = (unsigned char*)window + 0xc5;
    unsigned char previousFlags = *flags;
    *flags = hasCursorMark ? (previousFlags | 0x40) : (previousFlags & ~0x40);

    if (windowId != 0) return;
    RefreshSkillPointAllocationWindowText_ov013_02186bd4(allocationWindows);
}
