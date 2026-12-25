#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_0209cf44 {
    int unknown_0_;
    union {
        int unknown_0_;
        float unknown1_0_;
        Struct_0209cf44* unknown2_0_;
    } unknown_4_;
};

struct Struct_ov023_021e93e0 {
    char unknown_0_[0x464];
    unsigned char skillPoints_464_[32];
    char unknown_484_[4];
    short unknown_488_[10];
    unsigned char gender_49c_0_ : 1;
};

struct Struct_ov023_021e93e0_2 {
#if defined(jpn)
    char unknown_0_[0x144];
#else
    char unknown1_0_[0x150];
#endif
    Struct_ov023_021e93e0* pPartyMemberData_150_;
};

extern "C" int GetScriptValueAsInt_ov017_021d60f4(Struct_0209cf44* value);
extern "C" void SetScriptRefInt_ov017_021d6134(Struct_0209cf44* value, int number);
extern "C" GameObject* GetScriptPartyMember_ov023_021e8f28(int memberRef);

extern "C" ARM int SetScriptRefToMemberSkillPoints_ov023_021e9818(void* arg0) {
    Struct_0209cf44* values = (Struct_0209cf44*)arg0;
    GameState::GetInstance();
    int memberRef = GetScriptValueAsInt_ov017_021d60f4(&values[0]);
    GameObject* member = GetScriptPartyMember_ov023_021e8f28(memberRef);
    if (member == NULL) return 0;
    int skill = GetScriptValueAsInt_ov017_021d60f4(&values[1]);
    Struct_ov023_021e93e0* memberData = ((Struct_ov023_021e93e0_2*)member)->pPartyMemberData_150_;
    unsigned char skillPoints = memberData->skillPoints_464_[(unsigned char)skill];
    SetScriptRefInt_ov017_021d6134(&values[2], skillPoints);
    return 1;
}
