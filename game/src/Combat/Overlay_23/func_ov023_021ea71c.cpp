#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);
extern "C" int GetScriptPartyMember_ov023_021e8f28(int);
extern "C" void SetScriptRefInt_ov017_021d6134(void*, int);

// USA: func_ov023_021ea71c
extern "C" ARM int func_ov023_021ea71c(void *arg0) {
	GameState::GetInstance();
	void *var0 = (void*)GetScriptPartyMember_ov023_021e8f28(GetScriptValueAsInt_ov017_021d60f4(arg0));
	if (!var0) return 0;
	void *var1 = *(void**)((char*)var0 + 0x130);
	int var2 = 0;
	if (*(int*)var1 & 0x2) var2 = 1;
	if (var2) {
		SetScriptRefInt_ov017_021d6134((char*)arg0 + 8, 1);
	} else {
		SetScriptRefInt_ov017_021d6134((char*)arg0 + 8, 0);
	}
	return 1;
}
