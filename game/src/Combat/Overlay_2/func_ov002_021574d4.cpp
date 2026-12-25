#include <globaldefs.h>

extern "C" void GetMemberList_ov002_02157480(void* menu, int* memberList);

// USA: GetMemberListEntry_ov002_021574d4
extern "C" ARM int GetMemberListEntry_ov002_021574d4(void* menu, int listIndex) {
    int memberList[4];
    if (listIndex < 0) {
        return -1;
    }
    GetMemberList_ov002_02157480(menu, memberList);
    return memberList[listIndex];
}
