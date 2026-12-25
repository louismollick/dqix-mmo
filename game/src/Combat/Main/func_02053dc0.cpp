#include <globaldefs.h>

struct Struct_02053dc0 {
    char unknown_0_[0x19c];
    void* pBattleCommand_19c_;
};

// USA: GetBattleCommand_02053dc0
extern "C" ARM void* GetBattleCommand_02053dc0(struct Struct_02053dc0* partyMember) {
    void* command = partyMember->pBattleCommand_19c_;
    return command != NULL ? command : NULL;
}
