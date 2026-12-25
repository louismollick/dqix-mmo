#include <globaldefs.h>

struct NPCManager_0203dce4_2;
struct NPC_0203dce4;
extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" NPC_0203dce4* GetNPCByIndex_0203dce4(NPCManager_0203dce4_2* npcManager, int index);

struct Struct_02065758 {
    unsigned char unknown1_0_[0x1838];
    int unknown_1838_;
    unsigned char unknown_183c_[0x1959 - 0x1838 - 4];
    unsigned char unknown_1959_;
    unsigned char unknown_195a_[0x19b7 - 0x1959 - 1];
    unsigned char unknown_19b7_;
};

// USA: func_02065758
extern "C" ARM int func_02065758(Struct_02065758* arg0, int arg1) {
    NPC_0203dce4* var0;
    int var1;
    unsigned char var2;

    var0 = GetNPCByIndex_0203dce4((NPCManager_0203dce4_2*)GetNPCManager_0203cf4c(), arg0->unknown_1838_);
    if (var0 == NULL) {
        return 0;
    }
    if (arg0->unknown_19b7_ == 0) {
        return 0;
    }
    var2 = (unsigned char)arg1;
    var1 = 1;
    if (arg0->unknown_1959_ < var2) {
        arg0->unknown_1959_ = 0;
    } else {
        arg0->unknown_1959_ = arg0->unknown_1959_ - var2;
    }
    if (arg0->unknown_1959_ == 0) {
        var1 = 0;
        arg0->unknown_19b7_ = 0;
    }
    return var1;
}
