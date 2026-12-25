#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetScriptValueAsInt_ov017_021d60f4(void* value);
extern "C" void* GetScriptPartyMember_ov023_021e8f28(int memberRef);
extern "C" void SetScriptRefInt_ov017_021d6134(void* value, int number);

// USA: SetScriptRefsToMemberVocation_ov023_021e9370
extern "C" ARM int SetScriptRefsToMemberVocation_ov023_021e9370(void* arg0) {
#if defined(jpn)
 enum {Enum_ov023_021e9370_336=0x144, Enum_ov023_021e9370_2384=0x8b8};
#else
 enum {Enum_ov023_021e9370_336=0x150, Enum_ov023_021e9370_2384=0x950};
#endif
    GameState::GetInstance();
    void* member = GetScriptPartyMember_ov023_021e8f28(GetScriptValueAsInt_ov017_021d60f4(arg0));
    if (member == NULL) {
        return 0;
    }
    char* memberData = *(char**)((char*)member + Enum_ov023_021e9370_336);
    SetScriptRefInt_ov017_021d6134((char*)arg0 + 8, *(int*)(memberData + Enum_ov023_021e9370_2384));

    memberData = *(char**)((char*)member + Enum_ov023_021e9370_336);
    int levelVocation = *(int*)(memberData + Enum_ov023_021e9370_2384);
    unsigned short level = *(unsigned short*)(memberData + levelVocation * 2 + 0x100 + 0x6c);
    SetScriptRefInt_ov017_021d6134((char*)arg0 + 0x10, level);

    memberData = *(char**)((char*)member + Enum_ov023_021e9370_336);
    int experienceVocation = *(int*)(memberData + Enum_ov023_021e9370_2384);
    int experience = *(int*)(memberData + experienceVocation * 4 + 0x138);
    SetScriptRefInt_ov017_021d6134((char*)arg0 + 0x18, experience);

    return 1;
}
