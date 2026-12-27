#include "host.h"
#include "GameState/GameState.h"

extern "C" {
    unsigned char GetGameMode_0200fb9c(char*);
    int GetTitleState_0201201c(void*);
    unsigned char* func_0205ec34();
    int func_0206dfb0(int, unsigned char*, int);
    int func_ov002_02161920();
}
bool CanOpenFieldMenu(GameResources*);
void SetFieldTactic(unsigned char*, int);
void ToggleFieldPosition(unsigned char*);

// UpdateGameFrame suppresses the button handler on the title screen and during
// transitions. CanOpenFieldMenu also checks that the task queue is empty.
extern "C" int field_menu()
{
    if (gHost.overlays[2] != 17) return 0;
    auto* state = GameState::GetInstance();
    auto* resources = GetGameResources();
    if (!resources || !resources->unknown_ptr_array_36fc[0] || resources->unknown_3658_[0]
        || GetGameMode_0200fb9c((char*)state) == 6 || GetTitleState_0201201c(state) == 5
        || !CanOpenFieldMenu(resources)) return 0;
    auto* flags = func_0205ec34();
    int access = 1;
    if (func_0206dfb0((int)flags, flags + 0x8c, 0x119a)) access |= 2;
    if (func_0206dfb0((int)flags, flags + 0x8c, 0x119c)) access |= 4;
    if (func_ov002_02161920() == 2) access |= 8;
    return access;
}

// The server validates the selection against the current seat's own menu.
extern "C" void field_tactics(int index, int tactic)
{
    auto* member = (unsigned char*)GameState::GetInstance()->GetPartyMemberByIndex(index);
    if (tactic == -1) ToggleFieldPosition(member);
    else SetFieldTactic(member, tactic);
}
