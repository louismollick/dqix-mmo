#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);
extern "C" void SetScriptRefInt_ov017_021d6134(void*, int);
extern "C" void* GetScriptPartyMember_ov023_021e8f28(int);

// USA: SetScriptRefToMemberMP_ov023_021e98a0
extern "C" ARM int SetScriptRefToMemberMP_ov023_021e98a0(void* arg0) {
    GameState::GetInstance();
    void* member = GetScriptPartyMember_ov023_021e8f28(GetScriptValueAsInt_ov017_021d60f4(arg0));
    if (member == NULL) return 0;
    void* status = *(void**)((char*)member + 0x130);
    unsigned short currMP = *(unsigned short*)((char*)status + 0x6);
    SetScriptRefInt_ov017_021d6134((char*)arg0 + 0x8, currMP);
    return 1;
}
