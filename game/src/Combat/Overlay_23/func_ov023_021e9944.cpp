#include <globaldefs.h>

extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" void SetScriptRefInt_ov017_021d6134(void*, unsigned int);

// USA: SetScriptRefToCompletedQuestCount_ov023_021e9944
extern "C" ARM int SetScriptRefToCompletedQuestCount_ov023_021e9944(void* scriptRef) {
    unsigned char records[0xb0];
    GetBattleRecords_020ac4c0(records);
    unsigned int packedCounts = *(unsigned int*)(records + 0x8);
    SetScriptRefInt_ov017_021d6134(scriptRef, packedCounts >> 0x18);
    return 1;
}
