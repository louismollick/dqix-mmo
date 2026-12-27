#include <globaldefs.h>
#include "GameState/GameState.h"


extern "C" int IsPanelMemberIncapacitated_ov000_021719f8(int* panel);
extern "C" void* func_02053c6c(unsigned char* gameObject);
extern "C" ARM void* FindPartyMemberPanel_ov000_02161318(void* battleUI, int memberIndex);

struct Struct_ov000_0217f990 {
    char unknown_0_[0x18];
    signed char unknown_18_;
    char unknown_19_[0x24 - 0x19];
    unsigned char unknown_24_;
    char unknown_25_[0x4c - 0x25];
    int unknown_4c_;
    char unknown1_50_[0x87 - 0x50];
    unsigned char unknown_87_;
    char unknown_88_[0x445 - 0x88];
    unsigned char unknown_445_;
    char unknown_446_[0x448 - 0x446];
};

extern "C" bool PanelNeedsCommand(Struct_ov000_0217f990* panel) {
    if (!panel || panel->unknown_4c_ < 0 || !panel->unknown_87_ || !panel->unknown_445_) return false;
    if (*((signed char*)panel + panel->unknown_18_ + 0x10) == 100) return false;
    if (IsPanelMemberIncapacitated_ov000_021719f8((int*)panel)) return false;
    GameObject* member = GameState::GetInstance()->GetPartyMemberByIndex(panel->unknown_4c_);
    return !member || *(signed char*)((char*)func_02053c6c((unsigned char*)member) + 0x94c) == 5;
}

// USA: func_ov000_0217f990
extern "C" ARM int func_ov000_0217f990(char* arg0) {
    GameState* var0 = GameState::GetInstance();
    unsigned char* var1 = (unsigned char*)GetParty_02010828(var0);
    unsigned char var2 = var1[0xf7c];
    int var3 = 0;
    unsigned char var4;
    for (var4 = 0; var4 < var2; var4++) {
        signed char var5 = *(signed char*)(arg0 + var4 + 0x70);
        struct Struct_ov000_0217f990* var6 = (struct Struct_ov000_0217f990*)FindPartyMemberPanel_ov000_02161318(arg0, var5);
        if (!PanelNeedsCommand(var6)) continue;
        *(int*)(arg0 + 0x17c) = var5;
        var3 = 1;
        break;
    }
    return var3;
}
