#include <globaldefs.h>

extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" void SetScriptRefInt_ov017_021d6134(void*, unsigned int);

// USA: SetScriptRefToDefeatedMonsterCount_ov023_021e9f64
extern "C" ARM int SetScriptRefToDefeatedMonsterCount_ov023_021e9f64(void* scriptRef) {
    unsigned char records[0xb0];
    GetBattleRecords_020ac4c0(records);
    unsigned int defeatedMonsterCount = *(unsigned int*)(records + 0x44);
    if (defeatedMonsterCount > 0x7fffffff) defeatedMonsterCount = 0x7fffffff;
    SetScriptRefInt_ov017_021d6134(scriptRef, defeatedMonsterCount);
    return 1;
}
