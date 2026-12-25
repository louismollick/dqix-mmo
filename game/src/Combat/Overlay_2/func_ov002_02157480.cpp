#include <globaldefs.h>
#if defined(jpn)
#define LIST_BASE 0x1b00
#define LIST_COUNT 0x37
#define LIST_DATA 0x32
#else
#define LIST_BASE 0x1c00
#define LIST_COUNT 0x73
#define LIST_DATA 0x6e
#endif

// USA: GetMemberList_ov002_02157480
extern "C" ARM void GetMemberList_ov002_02157480(void* menu, int* memberList) {
    if (memberList == NULL) return;
    for (int i = 0; i < 4; i++) memberList[i] = -1;
    int i = 0;
    while (i < *((signed char*)menu + LIST_BASE + LIST_COUNT)) {
        memberList[i] = *((signed char*)menu + i + LIST_BASE + LIST_DATA);
        i++;
    }
}
