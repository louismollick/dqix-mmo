#include <globaldefs.h>

extern "C" int EndBattle_ov017_021c9954(int battleId, int arg1, int isFieldMonsterKept, int memberIndex);

// USA: func_ov017_021c9b58
extern "C" ARM int func_ov017_021c9b58(void* arg0, char* arg1) {
    return EndBattle_ov017_021c9954(*(unsigned short*)(arg1 + 6), 0, *(unsigned char*)(arg1 + 0xa), (int)arg0);
}
