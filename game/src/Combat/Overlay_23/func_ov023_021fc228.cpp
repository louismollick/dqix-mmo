#include <globaldefs.h>

extern "C" int ClearItemSortList_ov023_021e1330(void *sortList, int arg1, int arg2, int arg3);

// USA: func_ov023_021fc228
extern "C" ARM int func_ov023_021fc228(void *arg0, int arg1, int arg2, int arg3) {
    return ClearItemSortList_ov023_021e1330((char*)arg0 + 0x20, arg1, arg2, arg3);
}
