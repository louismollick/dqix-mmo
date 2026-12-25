#include <globaldefs.h>

extern "C" void* func_0209fd00(void*);
extern "C" void SetScriptRefInt_ov017_021d6134(void*, void*);
extern "C" void* GetQuestBattleScript_0209dccc();

// USA: func_0209d658
extern "C" ARM int func_0209d658(void* arg0) {
    void* battleScript = GetQuestBattleScript_0209dccc();
    if (battleScript == NULL) return 0;
    SetScriptRefInt_ov017_021d6134(arg0, func_0209fd00(battleScript));
    return 1;
}
